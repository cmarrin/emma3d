
return ProtoNode {
	children = {
	Group {
		children = { 
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { -75, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { -25, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { 25, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { 75, 0, 0 }
			},
			DirectionalLight{
				direction = { 1,0,0 },
				color = { 1, 0, 0 },
				specularColor = { 0, 0, 1 }
			}
		}
	},
	Group {
		children =
			Viewpoint{
				position = { 0, 0, 200 },
				orientation = { 0, 1, 0, 0 },
				visibilityLimit = 1000,
				fieldOfView = 0.785,
				aspectRatio = 1.333,
				projectionType = "PERSPECTIVE",
				description = "First"				
			}
		}
	}
}