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
print("You should see one red SpotLight shining on 4 columns");
print();

return ProtoNode {
	children = {
		Shape{
			translation = { -90, 0, -20 },
			geometry = MeshInline {
				url = "../assets/column.mesh",
			},
		},
		Shape{
			translation = { -30, 0, 0 },
			geometry = MeshInline {
				url = "../assets/column.mesh",
			},
		},
		Shape{
			translation = { 30, 0, 0 },
			geometry = MeshInline {
				url = "../assets/column.mesh",
			},
		},
		Shape{
			translation = { 90, 0, -20 },
			geometry = MeshInline {
				url = "../assets/column.mesh",
			},
		},
		SpotLight{
			location = { -150, 0, 50 },
			direction = { 1, 0, 0 },
			color = { 1, 0, 0 },
			attenuation = { 1, 0, 0 },
			radius = 500,
			beamWidth = 1.5708,	-- 0.261799395,
			cutOffAngle = 1.5708,	-- 0.34906584,
			fallOff = 1.0
		},
		Viewpoint{
			position = { 0, 0, 300 },
			orientation = { 0, 0, -1, 0 },
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
		Environment {
			headlight = false,
		},
	}
}