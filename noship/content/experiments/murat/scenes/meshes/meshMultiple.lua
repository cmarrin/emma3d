
return ProtoNode {
	__initialize = function(self,o)
		children = {
			Shape {
				self = self,
				DEF = "SHAPE",
				geometry = Mesh {
					self = self,
					DEF = "MESH",
					
					vertex = {   -2, 2, 0,  Color.white, 0.0, 1.0,
								2, 2, 0,  Color.red, 1.0, 1.0,
								-2,-2, 0,  Color.white, 0.0, 0.0,
								2,-2, 0,  Color.green, 1.0, 0.0,   
								0,-4, 0,  Color.blue, 1.0, 0.0   
								},
					index = { 
						0, 3, 1,
						0, 2, 3,
						2, 4, 3
					},
					meshType = "TRIANGLE_INDEXED",
					vertexDefinition = { "VEC3F", "POSITION", "COLOR", "DIFFUSE", "VEC2F", "TEXTURE_COORDINATES" },
					vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
					indexType = "HBU_STATIC_WRITE_ONLY",
				},
				translation = { 0, 0, 0 }
			},
			Shape {
				self = self,
				DEF = "SHAPE",
				geometry = Mesh {
					self = self,
					DEF = "MESH",
					
					vertex = {   -2, 2, 0,  Color.white, 0.0, 1.0,
								2, 2, 0,  Color.red, 1.0, 1.0,
								-2,-2, 0,  Color.white, 0.0, 0.0,
								2,-2, 0,  Color.green, 1.0, 0.0,   
								0,-4, 0,  Color.blue, 1.0, 0.0   
								},
					index = { 
						0, 3, 1,
						0, 2, 3,
						2, 4, 3
					},
					meshType = "TRIANGLE_INDEXED",
					vertexDefinition = { "VEC3F", "POSITION", "COLOR", "DIFFUSE", "VEC2F", "TEXTURE_COORDINATES" },
					vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
					indexType = "HBU_STATIC_WRITE_ONLY",
				},
				translation = { 3, 0, 0 }
			},
			Timer {
				self = self,
				interval = 30,
				loop = true,
				fraction = DO {
					function(self)
						--self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
						--[[if ( self.fraction < 0.2 ) then
							local a = self.MESH.vertex
							a[1] = -6.0
							self.MESH.vertex = a
						end]]
					end
				}
			},			
			PointLight{
				self = self,
				location = { 0,0,10 },
				color = { 1, 1, 1 },
				specularColor = { 1, 1, 1 },
				attenuation = { 1, 0, 0 },
				radius = 1000
			}
		}
		__initProps(self,o)
	end
}