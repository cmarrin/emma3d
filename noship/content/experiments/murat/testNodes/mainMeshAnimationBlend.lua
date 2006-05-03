#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   MeshAnimation blended weight test
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Mesh Animation blended weight test");
print();
print("You should see a Robot mesh blending its \"Walk\" and \"Shoot\" animation");
print();

return ProtoNode {
	children = {
		Shape {
			translation = { 0, -40, 0 },
			rotation = { 0, 1, 0, -1 },
			geometry = MeshInline {
				url = "../assets/robot.mesh",
				assetURLs = { "../assets/Examples.program", "../assets/Example_Basic.cg", "../assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" },
					MeshAnimation {
						DEF = "MyShooter",
						name = "Shoot",
						weight = 0.5,
					},
				},
				timer = Timer { loop = true }
			},
		},
		Timer {
			interval = 15,
			fraction = DO {
				function(self)
					self.MyShooter.weight = 1 + Math:sin( self.fraction * Math.PI * 2 );
				end
			},
		},
		Viewpoint{
			position = { 0, 0, 200 },
			orientation = { 0, 0, -1, 0 },
			nearLimit = 1,
			visibilityLimit = 1000,
			fieldOfView = 0.785,
			aspectRatio = 1.333,
			projectionType = "PERSPECTIVE",
			description = "First"				
		},
		PointLight{
			location = { 100, 0, 0 },
			color = { 1, 1, 1 },
			specularColor = { 1, 1, 1 },
			attenuation = { 1, 0, 0 },
			radius = 1000
		}
	}		
}