
return ProtoNode {
	children = {
		-- the surface with the ogre head reflection texture
		Shape {
			DEF = "SHAPE",
			material = Material {
				ambient = { 1,1,1,1 },
				texture = {
					Texture {
						surface = SceneSurface {
							children = {
								self.OGRE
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
		Timer {
			interval = 10,
			loop = true,
			fraction = DO {
				function(self)
					--self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					self.OGRE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					--self.OGRESURFACE.rotation = { 0,1,0,-self.fraction*Math.PI*2 }
				end
			}
		}
	}		
}