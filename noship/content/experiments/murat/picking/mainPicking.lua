
return ProtoNode {
	__initialize = function(self,o)
		self.children = {
			Shape {
				self = self,
				DEF = "PLANE",
				translation = { 0, 0, 0 },
				pickable = true,
				pickEvent = DO { function(self) print "mouse event" end },
				geometry = Mesh {
					self = self,
					vertex = {   -2, 2, 0,  Color.red, 0.0, 1.0,
								2, 2, 0,  Color.red, 1.0, 1.0,
								-2,-2, 0,  Color.white, 0.0, 0.0,
								2,-2, 0,  Color.white, 1.0, 0.0   
								},
					index = { 
						0, 3, 1,
						0, 2, 3
					},
					meshType = "TRIANGLE_INDEXED",
					vertexDefinition = { "VEC3F", "POSITION", "COLOR", "DIFFUSE", "VEC2F", "TEXTURE_COORDINATES" },
					vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
					indexType = "HBU_STATIC_WRITE_ONLY",
				},
			},
			PointLight{
				self = self,
				location = { 0,0,2 },
				color = { 1, 1, 1 },
				specularColor = { 1, 1, 1 },
				attenuation = { 1, 0, 0 },
				radius = 1000
			}
		}
		__initProps(self,o)
	end
}