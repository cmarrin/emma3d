
return ProtoNode {
	children = {
		Shape {
			DEF = "SHAPE",
			material = Material {
				texture = Texture {
					surface = SceneSurface {
						--[[environment = Environment {
							detailLevel = "SOLID",
							backgroundColor = { 0, 0, 1 } -- blue background for the scene surface
						},]]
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
							}
							--[[,
							Viewpoint{
								position = { 0, 0, 300 },
								orientation = { 0, 0, 1, 0 },
								visibilityLimit = 1000,
								fieldOfView = 0.785,
								aspectRatio = 1.333,
								projectionType = "PERSPECTIVE",
								description = "First"				
							}]]
						}
					}
				}
			},			
			geometry = Mesh {
				DEF = "MESH",
				vertex = {   -2, 2, 0,  1.0, 0.0,
							  2, 2, 0,  0.0, 0.0,
							 -2,-2, 0,  1.0, 1.0,
							  2,-2, 0,  0.0, 1.0  
							  },
				index = { 
					0, 1, 3,
					0, 3, 2
				},
				meshType = "TRIANGLE_INDEXED",
				vertexDefinition = { "VEC3F", "POSITION", "VEC2F", "TEXTURE_COORDINATES" },
				vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
				indexType = "HBU_STATIC_WRITE_ONLY",
			},
			scale = { 2, 2, 1 },
			translation = { 0, 0, 0 },
			rotation = { 0,1,0, Math.PI }
		},
		Timer {
			interval = 10,
			loop = true,
			fraction = DO {
				function(self)
					self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
				end
			}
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