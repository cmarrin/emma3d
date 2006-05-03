
return ProtoNode {
	__initialize = function(self,o)
		self.children = {
			Shape {
				self = self,
				DEF = "PLANE1",
				translation = { -5, 0, 0 },
				pickable = true,
				pickEvent = DO { 
					function(self) 
						if ( self.pickEvent == "ENTERED" ) then
							print "entered"
							self.PLANE1.scale = { 1.2, 1.2, 1.2 }
						elseif ( self.pickEvent == "OVERMOVED" ) then
							print "moved "
						elseif ( self.pickEvent == "EXITED" ) then
							print "exited "
							self.PLANE1.scale = { 1, 1, 1 }
						else
							print "other" --self.pickEvent --:valueOf()
						end
					end 
				},
				geometry = Mesh {
					self = self,
					vertex = {   -2, 2, 0,  Color.blue, 0.0, 1.0,
								2, 2, 0,  Color.blue, 1.0, 1.0,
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
			Shape {
				self = self,
				DEF = "PLANE2",
				translation = { 0, 0, 0 },
				pickable = true,
				pickEvent = DO { function(self) print "pick event 2" end },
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
			Shape {
				self = self,
				DEF = "PLANE3",
				translation = { 5, 0, 0 },
				pickable = true,
				pickEvent = DO { function(self) print "pick event 3" end },
				geometry = Mesh {
					self = self,
					vertex = {   -2, 2, 0,  Color.green, 0.0, 1.0,
								2, 2, 0,  Color.green, 1.0, 1.0,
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
		}
		__initProps(self,o)
	end
}