#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Mesh Animation Cross-blending test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Mesh Animation Cross-blending test");
print();
print("You should see a Ninja blending between Walk and Idle animations,");
print();

return ProtoNode {
	children =  {
		Shape{
			translation = { 0, -80, 0 },
			rotation = { 0, 1, 0, 2.5 },
			geometry = MeshInline {
				url = "../assets/ninja.mesh",
				assetURLs = "../assets/ninja.material",
				currentAnimations = {
					MeshAnimation {
						DEF = "MyWalker",
						name = "Walk",
						weight = 0.0,
					},
					MeshAnimation {
						DEF = "MyWaver",
						name = "Idle2",
						weight = 1.0,
					},

				},
				timer = Timer { loop = true }
			},
		},
		Timer {
			interval = 15,
			fraction = DO {
				function(self)
					local modulator = (1 + Math:sin(self.fraction * Math.PI * 2))/2.0;
					self.MyWalker.weight = modulator;
					self.MyWaver.weight = 1 - modulator;
				end
			}
		},
		Viewpoint{
			position = { 0, 0, 300 },
			orientation = { 0, 0, -1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		}
	}
}