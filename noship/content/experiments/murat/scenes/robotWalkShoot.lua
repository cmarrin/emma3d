#Emma V0.1 utf8 lua

return ProtoNode {
	children = {
		Shape {
			translation = { -40, -40, 0 },
			rotation = { 0,1,0, -1 },
			geometry = MeshInline {
				url = "assets/robot.mesh",
				assetURLs = { "assets/Examples.program", "assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk", weight=1 },
					MeshAnimation { name = "Shoot", weight=0.2 }
				},
				timer = Timer { loop = true }
			},
		},
		Shape {
			translation = { 40, -40, 0 },
			rotation = { 0,1,0, -1 },
			geometry = MeshInline {
				url = "assets/robot.mesh",
				assetURLs = { "assets/Examples.program", "assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk", weight=1 },
					MeshAnimation { name = "Shoot", weight=1 }
				},
				timer = Timer { loop = true }
			},
		},
		Viewpoint{
			position = { 0, 0, 200 },
			orientation = { 0, 0, -1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
		PointLight{
			location = { 100, 0, 0 },
			color = { 1, 1, 1 },
			specularColor = { 1, 1, 1 },
			attenuation = { 1, 0, 0 },
			radius = 1000
		}
	}		
}