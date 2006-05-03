
print();
print();
print();
print("Mesh morphing test");
print();
print("You should see a morphing mesh");
print();

local red = -1.5783735500888599e+29
local blue = -1.7014635547491816e+38
local white = -1.5845632e+29
local green = -1.714652191593956e+38

local num = 2

--local _mesh = Node()

local _mesh = Mesh 
{
	initialize = function(self)
		print "in _mesh :initialize!!!!!!!!!!!!!!!"
	end,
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
--[[
function _mesh:initialize()
	print "in _mesh :initialize!!!!!!!!!!!!!!!"
end]]

--[[
function _mesh:__initialize(o)
	print "in _mesh : __initialize!!!!!!!!!!!!!!!"
	self.vertex = { -100, -10, -100,
			100, -10, -100,
			-100, -20, 100,
			100, -20, 100 }
	self.index = { 
		0, 3, 1,
		0, 2, 3
	}
	self.meshType = "TRIANGLE_INDEXED"
	self.vertexDefinition = { "VEC3F", "POSITION" }
	self.vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE"
	self.indexType = "HBU_STATIC_WRITE_ONLY"
	__initProps(self, o);
end	
]]

--[[
function _mesh:initialize()
	print("in mesh initialize!!!!!!!!!!!!!!!!!!!!!")
	--log("INFO", "mesh  ", "in mesh initialize!!!!!!!!!!!!!!!!!!!!!");
	for i = 1, num do
		for j = 1, num do
			self.vertex[ (i-1)*num + j   ] = i
			self.vertex[ (i-1)*num + j+1 ] = 0
			self.vertex[ (i-1)*num + j+2 ] = j
			j = j+3;
		end
	end
end	
]]
		
return ProtoNode {
	children = {
		Shape {
			DEF = "SHAPE",
			translation = { 0, 0, 0 },
			--rotation = { 0,1,0, Math.PI },
			geometry = _mesh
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
		},
		--[[BackgroundInline{
			url = { "../siggraphOne/assets/Skybox.material" },
			name = "Examples/CloudyNoonSkyBox",
			type = "SKYBOX"
		}]]
  }		
}