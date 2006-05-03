#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with animating Robot and background
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with animating Robot and background");
print();
print("You should see the robot under a bright gray sky");
print();


return ProtoNode {
	children = {
		Shape {
			geometry = MeshInline {
				url = "../assets/robot.mesh",
				assetURLs = { "../assets/Examples.program", "../assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" }
				},
				timer = Timer { loop = true }
			},
			translation = { 0, -40, 0 },
			rotation = { 0,1,0, -1 }
		},
	Viewpoint{
		position = { 0, 0, 200 },
		orientation = { 0, 0, -1, 0 },
		visibilityLimit = 5000,
		fieldOfView = 0.785,
		aspectRatio = 1.333,
		projectionType = "PERSPECTIVE",
		description = "First"				
	},
	PointLight{
		location = { 100,0,0 },
		color = { 1, 1, 1 },
		specularColor = { 1, 1, 1 },
		attenuation = { 1, 0, 0 },
		radius = 1000
	},
	BackgroundInline{
		url = { "../assets/Skybox.material" },
		name = "Examples/CloudyNoonSkyBox",
		type = "SKYBOX"
	}
  }		
}