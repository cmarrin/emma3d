
return ProtoNode {
	children = {
		Shape {
			geometry = MeshInline {
				url = "assets/ninja.mesh",
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				assetURLs = "assets/ninja.material",
				timer = Timer { loop = true }
			},
			translation = { 0, -80, 0 },
			rotation = { 0,1,0, 2.9 }
		},
	Viewpoint{
		position = { 0, 0, 300 },
		orientation = { 0, 0, 1, 0 },
		visibilityLimit = 1000,
		fieldOfView = 0.785,
		aspectRatio = 1.333,
		projectionType = "PERSPECTIVE",
		description = "First"				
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