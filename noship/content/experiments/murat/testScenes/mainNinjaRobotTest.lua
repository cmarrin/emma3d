#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with animating Ninja and Robot
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with animating Ninja and Robot");
print();
print("You should see two animating meshes");
print();

return ProtoNode {
	children = {
		Shape{
			translation = { -3, -3.5, -4 },
			scale = { 0.1, 0.1, 0.1 },
			geometry = MeshInline {
				url = "../assets/robot.mesh",
				assetURLs = { "../assets/Examples.program", "../assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" },
					MeshAnimation { name = "Shoot" }
				},
				timer = Timer { loop = true }
			},
		},
		Shape{
			translation = { 3, -4, -4 },
			scale = { 0.05, 0.05, 0.05 },
			geometry = MeshInline {
				url = "../assets/ninja.mesh",
				assetURLs = "../assets/ninja.material",
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
		}
	}
}