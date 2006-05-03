
return ProtoNode {
	children = 
	Group {
		children = { 
			Viewpoint{
				position = { 0, 0, 300 },
				orientation = { 0, 0, 1, 0 },
				visibilityLimit = 1000,
				fieldOfView = 0.785,
				aspectRatio = 1.333,
				projectionType = "PERSPECTIVE",
				description = "First"				
			},
			Environment{
				shadowTechnique = "SHADOWTYPE_STENCIL_ADDITIVE",
				ambientColor = { 0.8, 0.8, 0.8 }
			},
			--[[Fog {
				fogMode = "FOG_LINEAR",
				fogColor = { 1,1,1 },
				linearStart = 100,
				linearEnd = 1000,
				expDensity = 0.001
			},]]
			Shape{
				translation = { -180, 60, 0 },
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
			},
			Shape{
				translation = { 180, 60, 0 },
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
			},
			Shape{
				translation = { -40, -20, 0 },
				rotation = { 0, 1, 0, -1.5708 },
				geometry = MeshInline {
					url = "assets/robot.mesh",
					assetURLs = { "assets/Examples.program", "assets/robot.material"},
					currentAnimations = {
						MeshAnimation { name = "Walk" },
						MeshAnimation { name = "Shoot" }
					},
					timer = Timer { loop = true }
				},
			},
			Shape{
				translation = { 40, -80, 0 },
				geometry = MeshInline {
					url = "assets/ninja.mesh",
					assetURLs = "assets/ninja.material",
					currentAnimations = {
						MeshAnimation { name = "Walk" }
					},
					timer = Timer { loop = true }
				},
			},			
			--[[
			Shape {
				translation = { 0, 0, 0 },
				geometry = ParticleInline {url = "Examples/PurpleFountain"},
				},
			Shape {
				translation = { -100, 0, 0 },
				geometry = ParticleInline {url = "Examples/Smoke"},
				},
			Shape {
				translation = { 100, 0, 0 },
				geometry = ParticleInline {url = "Examples/Smoke"},
				}
			]]	
		}
	}
}