#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Rob Myers
##########################################################################
#
#   Description:
#   Spinning robot test
#
#   Author(s) : Rob Myers
#
########################################################################]]

print();
print();
print();
print("Circling robot test");
print();
print("You should see a robot circling in the display");
print();

local _proto = ProtoNode();
function _proto:__initialize(o)
	self.children = {
		Group {
			DEF = "Rotor",
			rotation = { 0, 1, 0, 0 }, 
			children = {
				Shape {
					translation = { 0, -2, 1 },
					scale = { 0.05, 0.05, 0.05 },
					geometry = MeshInline {
						url = "robot.mesh",
						currentAnimations = {
							MeshAnimation { name = "Walk" },
						},
						timer = Timer { loop = true }
					}
				},
				Timer {
					interval = 30,
					loop = true,
					fraction = DO {
						function(self)
							self.Rotor.rotation = { 0, 1, 0, self.fraction*Math.PI*2 }
						end
					}
				}
			}
		}
	}
end

return _proto;
