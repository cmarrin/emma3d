print();
print();
print();
print("Mesh morphing test");
print();
print("You should see a morphing mesh");
print();

local numx = 50
local numz = 50

function morph(fraction)

	local a = self.MESH.vertex
	
	for i = 1, numz do
		for j = 1, numx do
			
			a[ 3*((i-1)*numx + (j-1)) +1 ]	= Math:sin( (j-1)*Math.PI*2/numx) * -30 * fraction
			
		end
	end
	
	self.MESH.vertex = a

end	
		
return ProtoNode {
	children = {
		Shape {
			DEF = "SHAPE",
			translation = { -numx/2*10, 0, 0 },
			rotation = { 1,0,0, 0.3 },
			geometry = Mesh {
				DEF = "MESH",
				--[[vertex = { 0, 0, 0,
						   10, 0, 0,
						   0, 0, 10,
						   10, 0, 10
						   },
				index = { 0, 2, 1,
						  1, 2, 3
						 },
				]]
				meshType = "TRIANGLE_INDEXED",
				vertexDefinition = { "VEC3F", "POSITION" },
				vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
				indexType = "HBU_STATIC_WRITE_ONLY",
				initialize = function(o)

						--print "#########################In _mesh:initialize, creating vertex buffer !"
						
						local a = 0
						local vertex = o.vertex
						
						for i = 1, numz do
							for j = 1, numx do
							
								vertex[ a     ] = (j-1) * 10
								vertex[ a + 1 ] = 0
								vertex[ a + 2 ] = (i-1) * 10
								
								--print(vertex[a].." "..vertex[a+1].." "..vertex[a+2])
								
								a = a + 3
							end
						end			
								
						o.vertex = vertex
							
						--print "#########################In _mesh:initialize, creating index buffer !"

						a = 0
						local b = {	0, numx, 1,
									1, numx, numx+1
								}
								  
						local index = o.index
								  
						for i = 1, numz-1 do
							for j = 1, numx-1 do
								
								index[ a   ] = b[1]
								index[ a+1 ] = b[2]
								index[ a+2 ] = b[3]
								
								index[ a+3 ] = b[4]
								index[ a+4 ] = b[5]
								index[ a+5 ] = b[6]
								
								b[1] = b[1]+1
								b[2] = b[2]+1
								b[3] = b[3]+1
								b[4] = b[4]+1
								b[5] = b[5]+1
								b[6] = b[6]+1
							
								--print(index[a].." "..index[a+1].." "..index[a+2])
								--print(index[a+3].." "..index[a+4].." "..index[a+5])
								
								a = a+6

							end

							b[1] = b[1]+1
							b[2] = b[2]+1
							b[3] = b[3]+1
							b[4] = b[4]+1
							b[5] = b[5]+1
							b[6] = b[6]+1
														
						end		
						
						o.index = index
						
						--print "#########################In _mesh: created the buffers !!!!!"
						
					end
				
			},
			material = Material {
				ambient = { 1,1,1,1 }
			}
		},
		Timer {
			interval = 1,
			loop = true,
			fraction = DO {
				function(self)
					--self.SHAPE.rotation = { 1, 0, 0, self.fraction*Math.PI*2 }
					morph(self.fraction)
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
			position = { 0, 0, (numz+20)*10 },
			orientation = { 0, 0, 1, 0 },
			visibilityLimit = 100000,
			nearLimit = 1,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"
		},
		--[[BackgroundInline{
			url = { "../assets/Skybox.material" },
			name = "Examples/CloudyNoonSkyBox",
			type = "SKYBOX"
		}]]
  }		
}