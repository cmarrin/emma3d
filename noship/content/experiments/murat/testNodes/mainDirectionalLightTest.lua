#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   DirectionalLight test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("DirectionalLight test");
print();
print("You should see a red and a green DirectionalLight shining on 4 columns");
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
		DirectionalLight{
			direction = { 1, 0, 0 },
			color = { 1, 0, 0 },
			specularColor = { 0, 0, 1 }
		},
		DirectionalLight{
			direction = { -1, 0, 0 },
			color = { 0, 0.3, 0.1 },
			specularColor = { 0, 0, 1 }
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