
return ProtoNode {
	children = {
		Shape {
			DEF = "SHAPE",
			translation = { 0, 0, 0 },
			--rotation = { 0,1,0, Math.PI },
			geometry = Mesh {
				vertex = { -100, -10, -100,
						100, -10, -100,
						-100, -20, 100,
						100, -20, 100 },
				index = { 
					0, 3, 1,
					0, 2, 3
				},
				meshType = "TRIANGLE_INDEXED",
				vertexDefinition = { "VEC3F", "POSITION" },
				vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
				indexType = "HBU_STATIC_WRITE_ONLY"
			}		
		},
		Timer {
			interval = 10,
			loop = true,
			fraction = DO {
				function(self)
					--self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					--[[if ( self.fraction < 0.2 ) then
						local a = self.MESH.vertex
						a[0] = a[0]-1
						a[1] = a[1]+1
						self.MESH.vertex = a
					end]]
				end
			}
		},			
		PointLight{
			location = { 0,50,0 },
			color = { 1, 1, 1 },
			specularColor = { 1, 1, 1 },
			attenuation = { 1, 0, 0 },
			radius = 10000
		},
		Viewpoint{
			position = { 0, 0, 200 },
			orientation = { 0, 0, 1, 0 },
			visibilityLimit = 10000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"
		}
  }		
}