#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with Ninja, Robot, and two particle systems
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with Ninja, Robot, and two particle systems");
print();
print("You should see 4 animating objects in the scene");
print();

return ProtoNode {
	children = {
		Shape{
			translation = { -100, -20, 50 },
			rotation = { 0, 1, 0, -1.0 },
			geometry = MeshInline {
				url = "../assets/robot.mesh",
				currentAnimations = {
					MeshAnimation { name = "Walk" },
					MeshAnimation { name = "Shoot" }
				},
				assetURLs = { "../assets/Examples.program", "../assets/robot.material" },
				timer = Timer { loop = true }
			},
		},
		Shape{
			translation = { 100, -80, 50 },
			geometry = MeshInline {
				url = "../assets/ninja.mesh",
				assetURLs = "../assets/ninja.material",
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
		},
		Shape {
			translation = { -125, 20, -50 },
			geometry = ParticleInline {
				url = "../assets/Example.particle", 
				name="Examples/PurpleFountain",
				assetURLs = { "../assets/Flare.material" }
			},
		},
		Shape {
			translation = { 130, -40, -50 },
			geometry = ParticleInline {
				url = "../assets/smoke.particle", 
				name = "Examples/Smoke",
				assetURLs = { "../assets/smoke.material" }
			}
		},
		Shape {
			translation = { 0, 200, 0 },
			geometry = ParticleInline {
				url = "../assets/Example.particle", 
				name = "Examples/Rain",
				assetURLs = { "../assets/Droplet.material" }
			}
		},
		Viewpoint{
			position = { 0, 0, 400 },
			orientation = { 0, 0, -1,  },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
	}
}

