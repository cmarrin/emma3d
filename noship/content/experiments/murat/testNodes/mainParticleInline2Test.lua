#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Multiple ParticleInline test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Multiple ParticleInline test");
print();
print("You should see the \"PurpleFountain\" particle system animating");
print("You should also see the \"Smoke\" particle system animating");
print();

return ProtoNode {
	children = {
		Shape {
			translation = { -50, -100, -200 },
			geometry = ParticleInline {
				url = "../assets/fountain.particle",
				name = "Examples/PurpleFountain",
				assetURLs = { "../assets/Flare.material" },
			},
		},
		Shape {
			translation = { 50, -150, -400 },
			geometry = ParticleInline {
				url = "../assets/smoke.particle", 
				name = "Examples/Smoke",
				assetURLs = { "../assets/smoke.material" }
			}
		}
	}
}