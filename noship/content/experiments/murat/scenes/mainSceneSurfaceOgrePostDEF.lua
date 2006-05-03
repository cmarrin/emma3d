
return ProtoNode {
	children = {
		-- the ogre head
		Shape {
			DEF = "OGRE",
			translation = { -3, 0, 0 },
			scale = { 0.07, 0.07, 0.07 },
			material = MaterialInline {
				name = "Examples/EnvMappedRustySteel",
				assetURLs = { "../assets/EnvMapTest.material" }
			},			
			geometry = MeshInline {
				url = "../assets/ogrehead.mesh",
				assetURLs = { "../assets/Ogre.material" }
			}
		} ,
		-- the surface with the ogre head reflection texture
		Shape {
			DEF = "SHAPE",
			material = Material {
				ambient = { 1,1,1,1 },
				texture = {
					Texture {
						surface = SceneSurface {
							width = 512,
							height = 512,
							children = {
								self.OGRE,
								Viewpoint {
									position = { 0, 0, -10 },
									orientation = { 0, 1, 0, Math.PI },
									visibilityLimit = 1000,
									fieldOfView = 0.785,
									aspectRatio = 1.333,
									projectionType = "PERSPECTIVE",
									description = "InSS"
								}
							}
						}
					}
				}
			},			
			geometry = Mesh {
				DEF = "MESH",
				vertex = {   -2, 2, 0,  0.0, 0.0,
							  2, 2, 0,  1.0, 0.0,
							 -2,-2, 0,  0.0, 1.0,
							  2,-2, 0,  1.0, 1.0  
							  },
				index = { 
					0, 3, 1,
					0, 2, 3
				},
				meshType = "TRIANGLE_INDEXED",
				vertexDefinition = { "VEC3F", "POSITION", "VEC2F", "TEXTURE_COORDINATES" },
				vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
				indexType = "HBU_STATIC_WRITE_ONLY",
			},
			scale = { 1.5, 1.5, 1 },
			translation = { 3, 0, 0 },
			rotation = { 0, 1, 0, -0.8 }
		},
		Timer {
			interval = 10,
			loop = true,
			fraction = DO {
				function(self)
					--self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					--self.OGRE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					--self.OGRESURFACE.rotation = { 0,1,0,-self.fraction*Math.PI*2 }
				end
			}
		}
	}		
}