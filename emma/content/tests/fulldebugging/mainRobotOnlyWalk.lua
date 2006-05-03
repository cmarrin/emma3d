--[[
##########################################################################
#
#   Description:
#	Test mesh animation
#
#   Author(s) : Murat Aktihanoglu
#
##########################################################################
]]

print();
print();
print();
print("Test mesh animation");
print();
print("You should see a robot walking");
print( );

return class(Group, function(self)
	self:registerField("environment", "SFNode")
	
	function __initialize(self,o)
		environment = Environment {
				viewpoints = Viewpoint{
					position = { 0, 0, 200 },
					orientation = { 0, 0, -1, 0 },
					visibilityLimit = 1000,
					fieldOfView = 0.785,
					projectionType = "PERSPECTIVE",
					description = "First"				
				}
		}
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
			PointLight{
				location = { 100,0,0 },
				color = { 1, 1, 1 },
				specularColor = { 1, 1, 1 },
				attenuation = { 1, 0, 0 },
				radius = 1000
			}
		}
		initPropsFromTable(self,o)
    end
end)