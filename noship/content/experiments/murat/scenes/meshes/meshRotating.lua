
return ProtoNode {
	children = {
		Shape {
			DEF = "PLANE",
			geometry = Mesh {
				vertex = {   -2, 2, 0,  -3.0316374410865876e-13, 0.0, 1.0,
							  2, 2, 0,  -3.0316374410865876e-13, 1.0, 1.0,
							 -2,-2, 0,  -3.0316374410865876e-13, 0.0, 0.0,
							  2,-2, 0,  -3.0316374410865876e-13, 1.0, 0.0   
							  },
				index = { 
					0, 1, 3,
					0, 3, 2
				},
				meshType = "TRIANGLE_INDEXED",
				vertexDefinition = { "VEC3F", "POSITION", "COLOR", "DIFFUSE", "VEC2F", "TEXTURE_COORDINATES" },
				vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
				indexType = "HBU_STATIC_WRITE_ONLY"
			},
			translation = { 0, 0, 0 },
			rotation = { 0,1,0, 2 }
		},
		Timer {
			interval = 30,
			loop = true,
			fraction = DO {
				function(self)
					self.PLANE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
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