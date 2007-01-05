--[[
##########################################################################
#
#   Description:
#   Emma standalone runtime
#
#   Author(s) : Chris Marrin
#
##########################################################################
]]

fusion = require "fusion"

-- check for command line args
-- TODO: CFM - handle options here (e.g., -c for filterMode)
local nextarg = 1

local filename = arg[nextarg];
local oldfilename

while true do
	if (filename == nil) then
		filename = File:openFileDialog {
					"Emma Files (.lua,.luc,.ema,.xma)",
					"*.lua;*.luc;*.ema;*.xma",
					"All Files (*.*)",
					";*.*" }
		if (filename == nil or filename == "") then
			if (oldfilename ~= nil) then
				filename = oldfilename;
			else
				break
			end
		end
	end

	oldfilename = filename
	local file,errmsg,errcode = File.open(filename, "r")
	if not file then
		log("ERROR", "sa    ", "Error opening '", filename, "': ", errmsg)
		break
	end
	
	os.setenv("$CONTAINER_NAME", "standalone")
	local f = fusion:load(file)
	if not f or type(f) ~= "function" then
		log("ERROR", "sa    ", "Error loading '", filename, "' (see above)")
		break
	else
		local root = f()
		if root and root.run then
			local rc = root:run()
			if (rc == "QUIT" or rc == nil) then
				break
			elseif (rc == "OPEN") then
				filename = nil
			elseif (rc ~= "RELOAD") then
				log("ERROR", "sa    ", "Unexpected return code '", rc, "'")
				break
			end
		else
			break
		end
	end
end


		