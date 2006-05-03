#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with 6 Robot meshes, each with its own animation
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with 6 Robot meshes, each with its own animation");
print();
print("You should see a line of 6 Robots, each with its own animation");
print();

local _proto = Node();

function _proto:initialize()
	local behavior = {  "Shoot", "Slump", "Shoot", "Idle", "Slump", "Idle" }
	local p = 0;
	for i = 1,6 do
		local s = Shape();
		s.translation = { -5 + p*2, -2, 0 };
		s.rotation = { 0, 1, 0, -2 };
		s.scale = { 0.05, 0.05, 0.05 };
		s.geometry = 	MeshInline {
			url = "../assets/robot.mesh",
			assetURLs = { "../assets/Examples.program", "../assets/robot.material"},
			currentAnimations = {
				MeshAnimation { name = "Walk" },
				MeshAnimation { name = behavior[ i ] }
			},
			timer = Timer {
				loop = true,
				interval = 3,
				rate = 0.5 + p * 0.35,
			}
		};
		self.G.children[i] = s;
		p = p + 1;
	end
end

function _proto:__initialize(o)
	self.G = Group { }
	self.children = self.G
	__initProps(self, o);
end

return _proto