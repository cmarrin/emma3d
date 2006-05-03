
return ProtoNode {
	__initialize = function(self,o)
		self.children = {
			-- the ogre head instantiation
			Group {
				self = self,
				children = {
					"OGRE"
				},			
				translation = { 3, 0, 0 }
			},
			-- the ogre head
			Shape {
				self = self,
				DEF = "OGRE",
				translation = { -3, 0, 0 },
				scale = { 0.07, 0.07, 0.07 },
				material = MaterialInline {
					self = self,
					name = "Examples/EnvMappedRustySteel",
					assetURLs = { "../assets/EnvMapTest.material" }
				},			
				geometry = MeshInline {
					self = self,
					url = "../assets/ogrehead.mesh",
					assetURLs = { "../assets/Ogre.material" }
				}
			} ,
			Timer {
				self = self,
				interval = 10,
				loop = true,
				fraction = DO {
					function(self)
						--self.SHAPE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
						self.OGRE.rotation = { 0,1,0,self.fraction*Math.PI*2 }
						--self.OGRESURFACE.rotation = { 0,1,0,-self.fraction*Math.PI*2 }
					end
				}
			}
		}
		__initProps(self,o)
	end
}