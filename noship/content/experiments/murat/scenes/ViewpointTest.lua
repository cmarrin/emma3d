
return ProtoNode {
	children = {
	Group {
		children = { 
			Shape{
				geometry = MeshInline {
					url = "assets/robot.mesh",
					assetURLs = { "assets/Examples.program", "assets/robot.material"},
				},
				translation = { 0, 0, -100 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { -100, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/ogrehead.mesh",
					assetURLs = { "EnvMapTest.material", "Ogre.material" }
				},
				translation = { 100, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/ninja.mesh",
					assetURLs = "assets/ninja.material",
				},
				translation = { 0, 0, 100 }
			},
			DirectionalLight{
				direction = { 1,1,0 },
				color = { 1, 1, 1 },
				specularColor = { 1, 1, 1 }
			}
		}
	},
	Group {
		children =
			Viewpoint{
				position = { 0, 0, 0 },
				orientation = { 0, 1, 0, Math.PI },
				visibilityLimit = 1000,
				fieldOfView = 0.785,
				aspectRatio = 1.333,
				projectionType = "PERSPECTIVE",
				description = "First"				
			}
		}
	}
}