#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with Ninja mesh
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with Ninja mesh");
print();
print("You should see the Ninja mesh animating");
print();

return ProtoNode {
	children = {
		Shape {
			translation = { -2, -4, -6 },
			rotation = { 0,1, 0, 3.5 },
			scale = { 0.05, 0.05, 0.05 },
			geometry = MeshInline {
				url = "../assets/ninja.mesh",
				assetURLs = "../assets/ninja.material",
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
		},
		PointLight{
			location = { 1, 5, -4 },
			color = { 0, 0.5, 0 },
			specularColor = { 0, 0, 1 },
			attenuation = { 1, 0, 0 },
			radius = 4
		},
		Environment {
			headlight = false,
		},
	}
}
