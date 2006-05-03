
return ProtoNode {
	__initialize = function(self,o)
        self.children = {
			Shape {
				geometry = Text2D {
					string = "Emma",
					color = Color.white,
					font = "verdana18_bold",
					width = 4,
					height = 2
				}
			},
			Shape {
				translation = { -6, -1, 0 },
				geometry = Text2D {
					string = "Murat",
					color = Color.black,
					font = "verdana18_bold",
					--font = "verdana12",
					--font = "verdana18",
					width = 5,
					height = 2
				}
			},
			--[[Shape {
				geometry = Mesh {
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
				translation = { -6, 0, 0 }
			},]]
			BackgroundInline{
				self = self,
				url = { "../assets/Skybox.material" },
				name = "Examples/CloudyNoonSkyBox",
				type = "SKYBOX"
			}			
		}
		 __initProps(self,o)
    end
}