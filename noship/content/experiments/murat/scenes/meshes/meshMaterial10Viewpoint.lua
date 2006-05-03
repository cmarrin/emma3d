
return ProtoNode {
	children = {
		Shape {
			DEF = "SHAPE",
			material = Material {
				ambient = { 1, 1, 1, 1 },
				texture = Texture {
					surface = ImageSurface {
						url = "10points.png"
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
			translation = { 0, 0, 0 }
		},
		Timer {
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
		Viewpoint{
			position = { 0, 0, 10 },
			orientation = { 0, 0, 1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
		PointLight{
			location = { 0,0,10 },
			color = { 1, 1, 1 },
			specularColor = { 1, 1, 1 },
			attenuation = { 1, 0, 0 },
			radius = 1000
		}
	
	}		
}