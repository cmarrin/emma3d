#Emma V0.3 utf8 lua

--[[/*
##########################################################################
#
#   Description:
#   Scene surface test showing a mirror
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################
*/]]

local posx = 3
local inc = 0.04

local lastx = 0
local lasty = 0

return ProtoNode {
	children = {
		-- the ninja
		Group {
			DEF= "NINJAGROUP",
			translation = { -7, 0, 0 },
			children = {
				Shape {
					DEF = "NINJA",
					translation = { -3, -3, 0 },
					rotation = { 0,1, 0, 3.5 },
					scale = { 0.03, 0.03, 0.03 },
					geometry = MeshInline {
						url = "../../../../../mainline/content/demos/assets/ninja.mesh",
						assetURLs = "../../../../../mainline/content/demos/assets/ninja.material",
						currentAnimations = {
							MeshAnimation { name = "Walk" }
						},
						timer = Timer { loop = true }
					},
				},
			}
		},
		-- the ogre head
		Shape {
			DEF = "OGRE",
			translation = { -7, 0, 0 },
			scale = { 0.07, 0.07, 0.07 },
			material = MaterialInline {
				name = "Examples/EnvMappedRustySteel",
				assetURLs = { "../../../../../mainline/content/demos/assets/EnvMapTest.material" }
			},			
			geometry = MeshInline {
				url = "../../../../../mainline/content/demos/assets/ogrehead.mesh",
				assetURLs = { "../../../../../mainline/content/demos/assets/Ogre.material" }
			}
		} ,
		-- ground
		Shape {
			DEF = "GROUND",
			translation = { 0, 0, 0 },
			geometry = Mesh {
				DEF = "GROUNDMESH",
				vertex = {   -50, -10, -50,  Color.white, 0.0, 1.0,
							  50, -10, -50,  Color.white, 1.0, 1.0,
							 -50, -12, 50,   Color.white, 0.0, 0.0,
							  50, -12, 50,   Color.white, 1.0, 0.0  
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
			--[[material = Material {
				ambient = { 1, 1, 1, 1 },
				texture = Texture {
					surface = ImageSurface {
						url = "../../../../../mainline/content/demos/assets/grass_1024.jpg"
					}
				}
			}]]			
			
			material = MaterialInline {
				name = "Examples/Water1",
				assetURLs = "../../../../../mainline/content/demos/assets/Example-Water.material"
			}
			
		},
		DirectionalLight {
			DEF = "DLIGHT",
			direction = { 0, -1, 0 },
			color = { 1, 1, 1 },
			specularColor = { 1, 1, 1 }
		},
		Shape {
			DEF = "WALL_LEFT",
			translation = { 0, 0, 0 },
			geometry = Mesh {
				DEF = "GROUNDMESH",
				vertex = {   -50, 50, 50,  Color.white, 0.0, 1.0,
							 -50, 50, -50,  Color.white, 1.0, 1.0,
							 -50, -12, 50,   Color.white, 0.0, 0.0,
							 -50, -10, -50,   Color.white, 1.0, 0.0  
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
			material = Material {
				ambient = { 1, 1, 1, 1 },
				texture = Texture {
					surface = ImageSurface {
						url = "../../../../../mainline/content/demos/assets/rockwall.tga"
					}
				}
			}
		},
		BackgroundInline{
			url = { "../../../../../mainline/content/demos/assets/Skybox.material" },
			name = "Examples/CloudyNoonSkyBox",
			type = "SKYBOX"
		},
		-- the surface with the reflection texture
		Shape {
			DEF = "SHAPE",
			material = Material {
				ambient = { 1,1,1,1 },
				texture = {
					Texture {
						surface = SceneSurface {
							width = 512,
							height = 512,
							children = {
								self.OGRE,
								self.NINJAGROUP,
								self.GROUND,
								self.WALL_LEFT,
								Viewpoint {
									DEF = "VPSCENE",
									position = { posx+3, 0, 0 },
									orientation = { 0, 1, 0, Math.PI/2.0 }								
								}
							}
						}
					},
					Texture {
						surface = ImageSurface {
							url = "../../../../../mainline/content/demos/assets/wiped.mirror2.jpg"
						}
					}
				}
			},			
			geometry = Mesh {
				DEF = "MESH",
				-- reverse the texture coordinates to make it look like a reflection
				vertex = {   -2.2, 2.2, 0,  1.0, 0.0,
							  2.2, 2.2, 0,  0.0, 0.0,
							 -2.2,-2.2, 0,  1.0, 1.0,
							  2.2,-2.2, 0,  0.0, 1.0  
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
			scale = { 1.5, 1.5, 1 },
			translation = { posx, 0, 0 },
			rotation = { 0, 1, 0, -0.8 }
		},
		
		--[[
		-- begin navigation code
		Group {
			translation = { 0, 0, 13 },
			children = Group {
				DEF = "XFORM",
				rotation = {
					1.000000,0.000000,0.000000,0.000000
				},
				children = Viewpoint {
					DEF = "VP",
					position = {
						0.000000,0.000000,0.000000
					}
				}
			}
		},
		Environment {
			systemEventTime = DO {
				
				function(self)
				
					local obj = Object();
					
					
					if ( self:getSystemEvent(obj) ) then
					
						local dz = 0.1
						local dx = 0.1 	
						--print("Received event: ",obj.type) 							
						if (obj.type == "MOUSEBUTTONDOWN") then
							lastx = obj.x
							lasty = obj.y 							
						elseif (obj.type == "MOUSEMOTION") then
							--v = self.VP.orientation 								
							self.VP.orientation = { 0, 1, 0, self.VP.orientation.angle-(obj.x-lastx)/500*Math.PI }
							self.XFORM.rotation = { 1, 0, 0, self.XFORM.rotation.angle-(obj.y-lasty)/500*Math.PI }

						elseif (obj.type == "MOUSEBUTTONUP") then 							
						elseif (obj.type == "KEYUP") then 							
						elseif (obj.type == "KEYDOWN") then 								
							-- w 								
							if ( obj.symbol == 119 or obj.symbol == 273 ) then  									
								self.XFORM.translation = { self.XFORM.translation.x, self.XFORM.translation.y, self.XFORM.translation.z - dz }
 							-- s 								
							elseif ( obj.symbol == 115 or obj.symbol == 274 ) then
								self.XFORM.translation = { self.XFORM.translation.x, self.XFORM.translation.y, self.XFORM.translation.z + dz }
 							-- a
 							elseif ( obj.symbol == 97 or obj.symbol == 276 ) then
 								self.XFORM.translation = { self.XFORM.translation.x - dx, self.XFORM.translation.y, self.XFORM.translation.z }
 							-- d
 							elseif ( obj.symbol == 100 or obj.symbol == 275 ) then
 								self.XFORM.translation = { self.XFORM.translation.x + dx, self.XFORM.translation.y, self.XFORM.translation.z }
 							end
						end
					end
      				end
			}
		},
		-- end of navigation code
		]]
		
		
		Timer {
			interval = 10,
			loop = true,
			fraction = DO {
				function(self)
					self.OGRE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
					if ( posx > 8 ) then
						inc = -0.04
					elseif ( posx < 0 ) then
						inc = 0.04
					end
					posx = posx + inc
					self.VPSCENE.position = { posx+3, 0, 0 }
					self.SHAPE.translation = { posx, 0, 0 }
					
					self.NINJAGROUP.rotation = { 0, 1, 0, self.fraction*Math.PI*2 }
				end
			}
		}
	}		
}