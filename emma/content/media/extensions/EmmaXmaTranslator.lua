--[[
######################################################################
#
#   Description:
#   
#   Parse the passed file as a .xma file and emit the equivalent
#   Lua program. This is stored in a string and evaluated by
#   the Lua interpreter. The return value from that evaluation
#   is saved and returned when the renderObject() function is
#   called.
#
#   The XML hierarchy implemented is described in:
#
#	    http://emma3d.org/wiki/index.php/XMA_Format_Proposal
#
#   Author(s) : Chris Marrin
#
######################################################################
]]

require "emma"
require "lxp"

-- module("EmmaXmaTranslator")

local self = Object();

self.set_loadStatus = function (self, status)
	--print("$$$$$$$$$$$$ XmaTranslator:set_loadStatus called: ", status)
end

self.finalizeClass = function(self)
	emma.unregisterStreamHandler("xma", "application/x-emma-xma")
end

emma.registerStreamHandler("xma", "application/x-emma-xma", self)

self.__object = nil
self.renderObject = function(self)
	return __object
end

self.initialize = function(self, f)
	setStreamStatus(self, "REQUESTED")
	
	-- read lines and parse into the lom
	local lxp = lxp
	
	local function starttag (p, tag, attr)
		local stack = p:getcallbacks().stack
		local translator = p:getcallbacks().translator
		
		local entry = { }
		entry.tag = tag
		entry.text = ""
		
		if #stack > 0 and stack[#stack].tag == "proto" and stack[#stack].isExtern then
			-- tags not allowed inside an extern proto
			local line, col = p:pos()
			log("ERROR", "proto ", "XML error in '",p:getcallbacks().filename,"':")
			log("ERROR", "proto ", "    <", tag, "> element not allowed inside extern <proto> on line ", line, ", col ", col);
			table.insert(stack, entry)
			return
		end
			
		if tag == "meta" then
			-- make a table with only the string attrs
			local m = { }
			for p,v in pairs(attr) do
				if type(p) == "string" then
					m[p] = v
				end
			end
			translator:addMeta(m)
		elseif tag == "emma" or tag == "proto" then
			if tag == "emma" then
				translator.version = attr.version
				translator.compact = false
				if attr.compact == "true" then
					translator.compact = true
				end
				
				assert(translator:isProtoStackEmpty())
				translator:enterProto("")
			else
				assert(not translator:isProtoStackEmpty())
				
				-- if this proto has a 'src' attr, then it is an external proto
				-- and cannot have any other content
				entry.isExtern = attr.src ~= nil
			
				if entry.isExtern then
					translator:createProto(attr.class, attr.src)
				else
					translator:enterProto(attr.class)
				end
			end
		elseif tag == "field" or tag == "f" then
			if attr.name == nil or attr.name == "" then
				-- need a field name
				local line, col = p:pos()
				log("ERROR", "proto ", "XML error in '",p:getcallbacks().filename,"':")
				log("ERROR", "proto ", "    <", tag, "> element must have a 'name' attribute on line ", line, ", col ", col);
				attr.name = "__unnamed__"
			end
			
			translator:enterField(attr.name, attr.class)
			if attr.value ~= nil then
				translator:appendFieldValue(attr.value)
			end
			
			entry.text = ""
			
			if attr.from ~= nil then
				translator:addFROM(attr.from)
			end
		
			if attr.to ~= nil then
				translator:addTO(attr.to)
			end
		
			if attr["do"] ~= nil then
				translator:addDO(attr["do"])
			end
		elseif tag == "n" then
			translator:enterNode(attr.id, attr.class, attr.src)
			if attr.implements ~= nil then
				translator:addImplement(attr.implements)
			end
			
			attr.id = nil
			attr.implements = nil
			attr.class = nil
			attr.src = nil
			
			-- go through all other attrs and add as field values
			for p,v in pairs(attr) do
				if type(p) == "string" then
					translator:enterField(p, "")
					translator:appendFieldValue(v)
					translator:leaveField()
				end
			end
		elseif tag == "expose" then
			translator:enterNode("", attr.class)
		elseif tag == "do" then
			entry.text = attr.script or ""
		elseif tag == "route" then
			entry.fromexpr = attr.from or ""
			entry.toexpr = attr.to or ""
			entry.text = attr["do"] or ""
		elseif tag == "from" then
			entry.fromexpr = attr.from or ""
		elseif tag == "to" then
			entry.toexpr = attr.to or ""
		elseif tag == "script" then
			entry.text = ""
		elseif tag == "interface" then
			-- for now we ignore this
		elseif tag == "function" then
			-- for now we ignore this
		elseif tag == "property" then
			-- for now we ignore this
		elseif tag == "implement" then
			if stack[#stack].tag ~= "proto" and stack[#stack].tag ~= "emma" then
				log("ERROR", "proto ", "<implement> element not allowed inside <", stack[#stack].tag, ">")
			else
				translator:addImplement(attr.class)
			end
		else
			-- this is an unknown tag, it is a n or an f
			if not translator.compact and stack[#stack].tag == "n" then
				translator:enterField(tag, "")
			
				-- add all the appropriate attrs
				if attr.value ~= nil then
					translator:appendFieldValue(attr.value)
				end
				
				entry.text = ""
				
				if attr.from ~= nil then
					translator:addFROM(attr.from)
				end
			
				if attr.to ~= nil then
					translator:addTO(attr.to)
				end
			
				if attr["do"] ~= nil then
					translator:addDO(attr["do"])
				end
				
				entry.tag = "f"
			elseif translator.compact or stack[#stack].tag == "f" or stack[#stack].tag == "emma" or stack[#stack].tag == "proto" then
				translator:enterNode(attr.id, tag)
				if attr.implements ~= nil then
					translator:addImplement(attr.implements)
				end
				
				attr.id = nil
				attr.implements = nil

				-- go through all other attrs and add as field values
				for p,v in pairs(attr) do
					if type(p) == "string" then
						translator:enterField(p, "")
						translator:appendFieldValue(v)
						translator:leaveField()
					end
				end
				
				entry.tag = "n"
			else
				-- error
				log("ERROR", "proto ", "<", tag, "> element not allowed inside <", stack[#stack].tag, ">");
			end
		end
		
		table.insert(stack, entry)
	end

	local function endtag (p, tag)
		local stack = p:getcallbacks().stack
		local translator = p:getcallbacks().translator
		local entry = table.remove(stack)

		if tag == "emma" or tag == "proto" then
			if tag == "emma" then
				translator:leaveProto()
				assert(translator:isProtoStackEmpty())
			else
				if not entry.isExtern then
					translator:leaveProto()
					assert(not translator:isProtoStackEmpty())
				end
			end
		elseif tag == "field" or tag == "f" then
			translator:appendFieldText(entry.text)
			translator:leaveField()
		elseif tag == "n" then
			translator:leaveNode(false)
		elseif tag == "expose" then
			translator:leaveNode(true)
		elseif tag == "do" then
			translator:addDO(entry.text)
		elseif tag == "route" then
			if entry.toexpr ~= "" then
				translator:addRoute(entry.fromexpr, false, entry.toexpr, true)
			else
				translator:addRoute(entry.fromexpr, true, entry.text, true)
			end
		elseif tag == "from" then
			translator:addFROM(entry.fromexpr)
		elseif tag == "to" then
			translator:addTO(entry.toexpr)
		elseif tag == "script" then
			translator:addScriptText(entry.text)
		else
			if entry.tag == "f" then
				translator:appendFieldText(entry.text)
				translator:leaveField()
			elseif entry.tag == "n" then
				translator:leaveNode(false)
			end
		end
	end

	local function text (p, txt)
		local stack = p:getcallbacks().stack
		stack[#stack].text = stack[#stack].text..txt
	end	

	local c = { StartElement = starttag,
				EndElement = endtag,
				CharacterData = text,
				_nonstrict = true,
				stack = {},
				filename = f.filename,
				translator = Translator()
				}
	local p = lxp.new(c)
	local success = true
	
	for line in f:lines() do
		if f.error ~= 0 then
			log("ERROR", "proto ", "Error reading file '",f.filename,"':");
			log("ERROR", "proto ", "    ",File:getErrorString(f.error));
			success = false
			break
		end
		
		local status, msg, line, col = p:parse(line.."\n")
		
		if not status then
			log("ERROR", "proto ", "XML error in '",f.filename,"':");
			log("ERROR", "proto ", "    ",msg, ", on line ", line, ", col ", col);
			success = false
			break
		end
	end
	
	p:parse()
	
	p:close()
	
	if success then
		local outfile = File.tmpfile()
		c.translator:emit(outfile)
		outfile:seek("set", 0)
		print("============ XMA file output ================")
		local i = 1
		for line in outfile:lines() do
			print(string.format("--[[%6d]] %s", i, line))
			i = i+1
		end
		print("=============================================")
		outfile:seek("set", 0)

		-- compile the file
		local func,err = load(function()
			local l = outfile:read("*l")
			if l == nil then
				return nil
			else
				return l.."\n"
			end
		end, "@"..f.filename)

		if func == nil then
			log("ERROR", "proto ", err)
			success = false
		else
			-- set the fenv
			setfenv(func, Object.getautofenv())
			self.__object = func()
			if self.__object ~= nil then
				-- add internal properties
				local url = SFURL(f.filename)
				self.__object.__filebase = url:getFileBase()
				self.__object.__mimetype = "application/x-emma-xma"
				self.__object.__version = c.translator.version
				self.__object.__meta = c.translator:getMeta();
			end
		end
		
		outfile:close()
	end

	if success then
		setStreamStatus(self, "LOADED")
	else
		setStreamStatus(self, "FAILED")
	end
end
	
return self
