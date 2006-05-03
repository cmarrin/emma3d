#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Viewpoint test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Viewpoint test");
print();
print("You should see the Ninja mesh animating,");
print("viewed from an off-axis perspective viewpoint");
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
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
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