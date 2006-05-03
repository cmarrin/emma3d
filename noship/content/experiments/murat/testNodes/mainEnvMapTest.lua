#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   DirectionalLight test
#
#   Author(s) : Murat Aktihanoglu, Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Environment Mapping test");
print();
print("You should see a rotating Ogre head, environment mapped");
print();

return ProtoNode {
	children = {
		Shape {
			DEF = "Rotor",
			translation = { 0, 0, -50 },
			scale = { 0.5, 0.5, 0.5 },
			material = MaterialInline {
				name = "Examples/EnvMappedRustySteel",
				assetURLs = { "../assets/EnvMapTest.material" }
			},			
			geometry = MeshInline {
				url = "../assets/ogrehead.mesh",
				assetURLs = "../assets/Ogre.material",
			}
		} ,
		Timer {
			interval = 10,
			loop = true,
			fraction = DO {
				function(self)
					self.Rotor.rotation = { 0, 1, 0, self.fraction*Math.PI*2 }
				end
			}
		}
	}
}