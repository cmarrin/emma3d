#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   ParticleInline test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("ParticleInline test");
print();
print("You should see the \"PurpleFountain\" particle system animating");
print();

return ProtoNode {
	children = Shape {
		translation = { 0, -100, -200 },
		geometry = ParticleInline {
			url = "../assets/fountain.particle",
			name = "Examples/PurpleFountain",
			assetURLs = { "../assets/Flare.material" },
		},
	}
}