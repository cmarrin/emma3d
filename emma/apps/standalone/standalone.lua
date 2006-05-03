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

require "emma"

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

	filename = SFURL(filename, File:getcwd()):resolve()
	oldfilename = filename
	os.setenv("$CONTAINER_NAME", "standalone")
	emma:load(filename)
	emma:createWindow("Emma", 1024, 768, "<<$SYS_DIR>>emmalogo.bmp")
	local rc = emma:run()
	
	if (rc == "QUIT") then
		break
	elseif (rc == "OPEN") then
		filename = nil
	elseif (rc ~= "RELOAD") then
		log("ERROR", "sa    ", "Unexpected return code '", rc, "'")
		break
	end
end


		