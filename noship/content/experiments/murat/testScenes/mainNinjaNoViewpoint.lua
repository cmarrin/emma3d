#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with animating Ninja, using no viewpoint
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with animating Ninja, using no viewpoint");
print();
print("You should see the Ninja from a frontal point of view");
print();


return ProtoNode {
	children = {
		Shape {
			translation = { 0, -2, 0 },
			rotation = { 0,1,0, 2.9 },
			scale = { 0.03, 0.03, 0.03 },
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
		location = { 100,0,0 },
		color = { 1, 1, 1 },
		specularColor = { 1, 1, 1 },
		attenuation = { 1, 0, 0 },
		radius = 1000
	}
  }		
}