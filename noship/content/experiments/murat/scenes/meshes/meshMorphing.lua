
local red = -1.5783735500888599e+29
local blue = -1.7014635547491816e+38
local white = -1.5845632e+29
local green = -1.714652191593956e+38
return ProtoNode {
	children = {
		Shape {
			DEF = "SHAPE",
			geometry = Mesh {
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
			translation = { 0, 0, 0 },
		},
		Timer {
			interval = 30,
			loop = true,
			fraction = DO {
				function(self)
					--self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					if ( self.fraction < 0.2 ) then
						local a = self.MESH.vertex
						a[1] = 6.0
						self.MESH.vertex = a
					end
				end
			}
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