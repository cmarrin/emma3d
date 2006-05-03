#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with Ninja, Robot, Particle systems, and shadows
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with Ninja, Robot, Fog, columns and shadows");
print();
print("You should see shadow casting on the columns");
print();

return ProtoNode {
	children =  {
		Environment {
			shadowTechnique = "SHADOWTYPE_STENCIL_ADDITIVE"
		},
		Shape {
			translation = { -180, 60, 0 },
			geometry = MeshInline {
				url = "assets/column.mesh",
			},
		},
		Shape {
			translation = { 180, 60, 0 },
			geometry = MeshInline {
				url = "assets/column.mesh",
			},
		},
		Shape {
			translation = { -40, -20, 0 },
			rotation = { 0, 1, 0, -1.6 },
			geometry = MeshInline {
				url = "assets/robot.mesh",
				assetURLs = { "assets/Examples.program", "assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Idle" },
					MeshAnimation { name = "Slump" },
				},
				timer = Timer {
					loop = true,
					interval = 10,
				},
			},
		},
		Shape {
			translation = { 40, -80, 100 },
			geometry = MeshInline {
				url = "assets/ninja.mesh",
				assetURLs = "assets/ninja.material",
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
		},			
		--[[Fog {
				fogMode = "FOG_LINEAR",
				fogColor = { 1,1,1 },
				linearStart = 100,
				linearEnd = 1000,
				expDensity = 0.001
		},]]
		DirectionalLight {
			on = 1,
			direction = { 1, 0, -0.5 },
			color = { 1, 1, 0.8 },
			specularColor = { 0, 1, 1 },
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
