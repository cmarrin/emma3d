#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with Dragon mesh
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with Dragon mesh");
print();
print("You should see the Dragon mesh animating");
print();

return ProtoNode {
	children = {
		Shape {
			translation = { 0, 0, 0 },
			scale = { 0.02, 0.02, 0.02 },
			rotation = { 0,1,0, Math.PI },
			geometry = MeshInline {
				url = "../assets/dragon.mesh",
				assetURLs = { "../assets/Dragon.material" },
				timer = Timer { loop = true }
			},
		},
		Viewpoint{
			position = { 0, 0, 10 },
			orientation = { 0, 0, 1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
	}
}