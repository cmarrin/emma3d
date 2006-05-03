#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Spinning robot test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Spinning robot test");
print();
print("You should see a spinning robot in the display");
print();

return ProtoNode {
	children = {
		Shape {
			DEF = "Rotor",
			translation = { 0, -2, 0 },
			rotation = { 0, 1, 0, 0 }, 
			scale = { 0.05, 0.05, 0.05 },
			geometry = MeshInline {
				url = "../assets/robot.mesh",
				assetURLs = { "../assets/Examples.program", "../assets/Example_Basic.cg", "../assets/robot.material"},
				currentAnimations = {
					MeshAnimation { name = "Walk" },
				},
				timer = Timer { loop = true }
			}
		},
		Timer {
			interval = 30,
			loop = true,
			fraction = DO {
				function(self)
					self.Rotor.rotation = { 0, 1, 0, self.fraction*Math.PI*2 }
				end
			}
		}
	}
}
