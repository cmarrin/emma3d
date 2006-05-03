#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   MeshAnimation test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Mesh Animation test");
print();
print("You should see one Robot mesh performing its \"Walk\" and \"Idle\" animations");
print();

return Node {
	children = {
		Shape {
			geometry = MeshInline {
				url = "robot.mesh",
				assetURLs = { "assets/Examples.program", "assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" },
					MeshAnimation {
						DEF = "MyIdleAnimation",
						name = "Idle",
						weight = DO {
							function(self)
								print("weight is now ", self.weight)
							end
						}
					},
				},
				timer = Timer { loop = true }
			},
			translation = { 0, -40, 0 },
			rotation = { 0,1,0, -1 }
		},
		Timer {
			loop = true,
			interval = 10,
			fraction = DO {
				function(self)
					self.MyIdleAnimation.weight = self.fraction
				end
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
		PointLight{
			location = { 100,0,0 },
			color = { 0.2, 0, 1 },
			specularColor = { 1, 1, 1 },
			attenuation = { 1, 0, 0 },
			radius = 1000
		}
	}		
}