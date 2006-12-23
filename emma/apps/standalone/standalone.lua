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
		if (filename == nil) then
			if (oldfilename ~= nil) then
				filename = oldfilename;
			else
				break
			end
		end
	end

	oldfilename = filename
	os.setenv("$CONTAINER_NAME", "standalone")
	local root = fusion:load(filename, File:getcwd())
	if root and root.run then
		local rc = root:run()
		if (rc == "QUIT") then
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


		