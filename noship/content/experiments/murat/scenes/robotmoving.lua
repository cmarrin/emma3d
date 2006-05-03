--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Spinning robot test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Moving robot test");
print();
print("You should see a moving robot in the display");
print();

local _proto = ProtoNode();
function _proto:__initialize(o)
	self.children = {
		DirectionalLight{
			direction = { 1,0,0 },
			color = { 1, 0, 0 },
			specularColor = { 0, 0, 1 }
		},
		Shape {
			DEF = "Rotor",
			rotation = { 0, 1, 0, 0 }, 
			translation = { -250, 0, 0 },
			geometry = MeshInline {
				url = "assets/robot.mesh",
				assetURLs = { "assets/Examples.program", "assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			}
		},
		Viewpoint{
			position = { 0, 0, 200 },
			orientation = { 0, 0, -1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
		Timer {
			interval = 30,
			loop = true,
			fraction = DO {
				function(self)
					local a = self.Rotor.translation
					if ( a.x > 350 ) then
						a.x = -250
					else
						a.x = a.x + 1
					end
					self.Rotor.translation = a
					--self.Rotor.translation = { self.Rotor.translation.x+1, self.Rotor.translation.y, self.Rotor.translation.z } 
				end
			}
		}
	}
end

return _proto;
