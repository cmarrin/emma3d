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

function handleEvent(event)
	if not event.pressed then
		if (event.command and event.char == "r") or event.char == "\18" then
			return 1
		elseif (event.command and event.char == "o") or event.char == "\15" then
			return 2
		elseif (event.command and event.char == "q") or event.char == "\17" then
			return -1
		end
	end
	return 0
end

fusion = require "fusion"

-- check for command line args
-- TODO: CFM - handle options here (e.g., -c for filterMode)
local nextarg = 1

local filename
if arg ~= nil then
	filename = arg[nextarg]
else
	filename = nil
end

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
	file:close()
	if not f or type(f) ~= "function" then
		break
	else
		local root = f()
		if System then
			System:registerEventHandler("BUTTON", handleEvent)
			local rc = System:run(root)
			if (rc == -1 or rc == nil) then
				break
			elseif (rc == 2) then
				filename = nil
			elseif (rc ~= 1) then
				log("ERROR", "sa    ", "Unexpected return code '", rc, "'")
				break
			end
		else
			break
		end
	end
end


		