return ProtoNode {
	
	initialize = function(self)
		lastx=0
		lasty=0 		print();
		print();
		print();
		print("Navigation test with Ninja mesh");
		print();
		print("Use the mouse to look around and the keyboard A-D-W-S to move");
		print();
	end,
	
	__initialize = function(self,o)
		self.children = {
			Shape {
				translation = {
					0.000000,-4.000000,0.000000
				},
				rotation = {
					0.000000,1.000000,0.000000,3.500000
				},
				scale = {
					0.050000,0.050000,0.050000
				},
				geometry = MeshInline {
					url = "../assets/ninja.mesh",
					assetURLs = "../assets/ninja.material",
					currentAnimations = MeshAnimation {
						name = "Walk"
					},
					timer = Timer {
						loop = true
					}
				}
			},
			
			-- begin navigation code
			Group {
				translation = {
					0.000000,0.000000,20.000000
				},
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
			}
			-- end of navigation code
			
		}
	__initProps(self,o)
	end
}
