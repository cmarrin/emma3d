
return ProtoNode {
	children = {
		Shape {
			geometry = MeshInline {
				url = "assets/ninja.mesh",
				assetURLs = "assets/ninja.material",
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
			translation = { 0, -3, 0 },
			rotation = { 0,1,0, 2.9 },
			scale = { 0.03, 0.03, 0.03 }
		},
		Shape {
			geometry = MeshInline {
				url = "assets/robot.mesh",
				assetURLs = { "assets/Examples.program", "assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
			translation = { 0, -2, 5 },
			rotation = { 0,1,0, -1 },
			scale = { 0.03, 0.03, 0.03 }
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