#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   SpotLight test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("SpotLight test");
print();
print("You should see one red SpotLight shining on athene");
print();

return Node {
	children = {
		Shape {
			translation = { 0, 0, 0 },
			geometry = MeshInline { url = "athene.mesh"},
		},
		SpotLight{
			location = { 0, 0, 0 },
			color = { 1, 1, 1 },
			specularColor = { 1, 1, 1 },
			attenuation = { 1, 0, 0 },
			radius = 500,
			beamWidth = 0.5,
			cutOffAngle = 0.7,
			fallOff = 0.1
		},
		Viewpoint{
			position = { 0, 0, 200 },
			orientation = { 0, 0, -1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
	}
}