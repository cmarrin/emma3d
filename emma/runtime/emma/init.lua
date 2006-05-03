-- return an iterator for traversing the children of the given object
-- return value is appropriate for the for...in construct.
function childrenPairs(object)
	object = object:queryInterface("IParent")
	if object == nil then
		return nil
	end

	local n = object:getNumChildren()
	return function (obj, key)
		key = key+1
		if key >= n then
			return nil,nil
		end

		return key, obj:getChild(key)
	end, object, -1
end

-- This function is generic and gets put into the global namespace
-- at the beginning of time.
--
-- Pumps initial values into the node
function initPropsFromTable(toObj,fromObj)
	if not toObj then
		return
	end
	
	if type(fromObj) ~= "table" then
		return
	end
	
	local isNode = Node:isPrototypeOf(toObj)
	
	-- handle the DEF setting
	if fromObj.DEF then
		if not addNodeName(fromObj.DEF, toObj) then
			log("ERROR", "base  ", "'",toObj.__name,"' already has a object with id '", fromObj.DEF, "'");
		end
	end
	
	-- next handle __name string
	if fromObj.__name then
		toObj.__name = fromObj.__name
	end
	
	--print("$$$$$ --- initPropsFromTable: toObj=",toObj)
	
	local content = nil
	
    for p,v in pairs(fromObj) do
		-- for some reason "__mode" is a property of the table, ignore it
		-- also ignore any non-string keys
		if type(p) == "string" then
			if p ~= "__mode" and p ~= "DEF" and p ~= "TOP" and p ~= "__name" then
				--print("$$$$$ setting property '",p,"'='",v,"'");
				toObj[p] = v;
			end
		elseif type(p) == "number" then
			if content == nil then
				content = { }
			end
			table.insert(content, v)
		end
	end
	
	-- add content if needed
	if content ~= nil and type(toObj.setContent) == "function" then
		toObj:setContent(content)
	end
end

-- Node name collector. As initPropsFromTable runs, it collects any DEF properties into a 
-- table. The key of this table is the name and the value is the object
-- reference. These are added to the self object after collection. The table is kept
-- in a stack so nested protos will work
_G.__NodeNames = { }

function initNodeNames()
	table.insert(_G.__NodeNames, { })
end

function addNodeName(name, obj)
	if _G.__NodeNames[#_G.__NodeNames][name] ~= nil then
		return false
	end
	
	_G.__NodeNames[#_G.__NodeNames][name] = obj
	return true
end

function setNodeNames(self)
	local names = table.remove(_G.__NodeNames)
	
	for k,v in pairs(names) do
		self[k] = v
	end
end

-- Stream management
function addStream(ext, mimetype, proto)	
	if mimetype == "" then
		return false;
	end
	if ext ~= "" then
		root.settings.streamExtMap[ext] = mimetype;
	end
	root.settings.streamMap[mimetype] = proto;
	return true;
end

function removeStream(ext, mimetype)
	if root.settings.streamExtMap[ext] then
		root.settings.streamExtMap[ext] = nil;
	end

	if  root.settings.streamMap[mimetype] then
		root.settings.streamMap[mimetype] = nil;
	end
end

function getStream(filename, filebase, obj)
	local url = SFURL(filename, filebase);
	
	local i = 0;
	local found = false
	local stream;
	
	while not found do
		local fn = url:resolve(i);
		i = i + 1
		
		if fn == "" then
			log("ERROR", "stream", "Error opening stream '",filename,"':");
			log("ERROR", "stream", "    ",File.getErrorString(2));
			return nil;
		end
		
		if root.settings.streams[fn] then
			stream = root.settings.streams[fn];
			found = true
		else
			-- stream not open yet, create it
			local f, errmsg, err = io.open(fn);
			if f == nil then
				if err ~= 2 and err ~= 1 then
					log("ERROR", "stream", "Error opening stream '",filename,"':");
					log("ERROR", "stream", "    ",errmsg);
					return nil;
				end
			else
				found = true
				
				-- get the mimetype
				local mimetype = f.mimetype;
				if mimetype == "" then
					-- get the mimetype from the extension
					if f.extension == "" or not root.settings.streamExtMap[f.extension] then
						print("Error opening stream '"..filename.."':unknown extension");
						return nil;
					end

					mimetype = root.settings.streamExtMap[f.extension];
					if mimetype == "" then
						return nil;
					end
				end

				-- create a stream
				if not root.settings.streamMap[mimetype] then
					return nil;
				end

				f.mimetype = mimetype;
				stream = root.settings.streamMap[mimetype](f);
				root.settings.streams[fn] = stream;
			end
		end
	end
	
	-- add clients if the loadStatus is not already LOADED.
	-- otherwise, just fire __loadStatus on the client
	if stream and obj then
		obj.__stream = stream;
		if stream.loadStatus == "LOADED" then
			if obj then
				obj.__loadStatus = "LOADED";
			end
		else
			if not stream.clients then
				stream.clients = { }
			end
			table.insert(stream.clients, obj);
		end
	end
		
	return stream;
end

function setStreamStatus(stream, status)
	-- set loadStatus on stream and loadStatus of all the clients to status. 
	-- If final status (LOADED or FAILED), remove all the clients from the clients list
	stream:set_loadStatus(status)
	if stream.clients ~= nil then
		local isFinal = status == "LOADED" or status == "FAILED"
		for i,v in ipairs(stream.clients) do
			if v ~= nil and v.set_loadStatus ~= nil then
				v.set_loadStatus(status);
			end
			if isFinal then
				stream.clients = nil
			end
		end
	end

	return true;
end

-- finalize all globals
function finalize()
   root = nil;
end

-- setup the root object
root = Object()

-- add dummy addEvent() and registerField() functions to Object
Object.addEvent = function()
	assert(false, "addEvent() is not supported for Object");
end

Object.registerField = function(self,name,type)
	assert(false, "registerField() is not supported for Object - "..self);
end

	-- add "settings" object
root.settings = Object()
		-- add extensions
root.settings.extensions = Array();
root.settings.extensions:push("extensions@emmaogrerendermanager.emx");
root.settings.extensions:push("extensions@EmmaNodeCore.emx");
root.settings.extensions:push("extensions@EmmaNode3D.emx");
root.settings.extensions:push("extensions@EmmaNode2D.emx");
root.settings.extensions:push("extensions@emmaaggrendermanager.emx");

		-- add some global values
root.settings.streamExtMap = { }
root.settings.streamMap = { }
root.settings.streams = { }
addStream("lua", "text/x-lua", Stream);
addStream("luc", "application/x-lua-compiled", Stream);
addStream("", "application/x-lua", Stream);
addStream("emx", "application/x-emma-native", Stream);

function setDefaultMediaPaths(apppath)
	-- add media paths
	root.settings.media = Object();

	root.settings.media.protos = Array()
	root.settings.media.protos[0] = apppath.."media/protos/"
	root.settings.media.protos[1] = os.getenv("$LIB_DIR").."protos/"

	root.settings.media.extensions = Array()
	root.settings.media.extensions[0] = apppath.."media/extensions/"
	root.settings.media.extensions[1] = os.getenv("$SYS_DIR")
	root.settings.media.extensions[2] = os.getenv("$SYS_DIR").."media/extensions/"
	root.settings.media.extensions[3] = os.getenv("$LIB_DIR").."extensions/"

	root.settings.media.fonts = Array()
	root.settings.media.fonts[0] = apppath.."media/fonts/"
	root.settings.media.fonts[1] = os.getenv("$LIB_DIR").."fonts/"

	root.settings.media.sysfonts = Array()
	root.settings.media.sysfonts[0] = os.getenv("$SYSFONTS_DIR")

	root.settings.media.user = Array()
	root.settings.media.user[0] = os.getenv("$USER_DIR")
	root.settings.media.user[1] = os.getenv("$PERSIST_DIR")

	root.settings.media.persist = Array()
	root.settings.media.persist[1] = os.getenv("$PERSIST_DIR")
	root.settings.media.persist[0] = os.getenv("$USER_DIR")
end

-- set the initial media paths. These will be changed when we know APP_PATH
setDefaultMediaPaths(os.getenv("$SYS_DIR"))

		-- add logger settings
root.settings.log = Object();
root.settings.log.level = "INFO";
root.settings.log.file = false;
root.settings.log.screen = true;
root.settings.log.screenX = 0;
root.settings.log.screenY = 0;
root.settings.log.screenWidth  = 550;
root.settings.log.screenHeight = 350;
root.settings.log.network = false;
root.settings.log.networkPort = 444;
root.settings.log.graphicsLogFile = false;
		-- Note: uncomment the following lines for full debug testing
--root.settings.log.level = "DEBUG";
--root.settings.log.file = true;
--root.settings.log.graphicsLogFile = true;

-- 'scene' root: holds a pointer to the top of the main scene graph
root.scene = NULL;

	-- Renderer object
root.renderer = Object() -- XXX What do I put here????
root.rendererType = "DIRECT3D9";
--root.rendererType = "OPENGL";

	-- Scene Manager type
	-- /// @param sceneManagerType specifies the type of scene manager that should be created for this scene.
	-- ///	Options:
	-- ///    "GENERIC" : Default scene manager
    -- ///    "EXTERIOR_CLOSE" : A terrain scene manager that can load world geometry .cfg files
    -- ///    "EXTERIOR_FAR" : TODO
    -- ///    "EXTERIOR_REAL_FAR" : TODO
    -- ///    "INTERIOR" : A BSP scene manager that can load interior geometry such as Quake levels, etc
	-- /// Default value: "GENERIC"
root.sceneManagerType = "GENERIC";

-- add a page object
root.page = Object()
root.page.call = emma.extCall

--specify the name of the default viewer proto
root.defaultViewer = "protos@ExamineViewer.ema"
