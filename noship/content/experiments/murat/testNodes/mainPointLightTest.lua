#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   PointLight test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("PointLight test");
print();
print("You should see a red and a green PointLight shining on 4 columns");
print();

return ProtoNode {
	children =  {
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
		PointLight{
			location = { 0, 0, 0 },
			color = { 1, 0, 0 },
			specularColor = { 0, 0, 1 },
			attenuation = { 1, 0, 0 },
			radius = 500
		},
		PointLight{
			location = { 150, 100, 100 },
			color = { 0, 0.3, 0.1 },
			specularColor = { 0, 0, 1 },
			attenuation = { 1, 0, 0 },
			radius = 500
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