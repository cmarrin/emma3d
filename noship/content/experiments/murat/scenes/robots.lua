-- Position the camera
--Viewpoint {
--	position	0 0 200
--	lookAt		0 0 -200
--	nearClip	5	
--}

-- Give it a little ambience with lights
--DEF BlueLight PointLight {
--	location	-200 -80 -100
--	color		0.5 0.5 1.0
--}

--DEF GreenLight PointLight {
--	location	0 0 100
--	color		0.5 1.0 0.5
--}

local _proto = Node();

function _proto:initialize()
	local p = -5
	for i = 1,10 do
		local s = Shape();
		s.geometry = self.robot;
		s.translation = { p*40, 0, 0 };
		s.scale = { 0.07, 0.07, 0.07 }
		self.G.children[i] = s;
		p = p + 1;
	end
end

_proto.robot = SFNode(
	MeshInline {
		url = "assets/robot.mesh",
		assetURLs = { "assets/Examples.program", "assets/robot.material"},
		currentAnimations = {
			MeshAnimation { name = "Walk" },
			MeshAnimation { name = "Shoot" }
		},
		timer = Timer { loop = true }
	}
)

function _proto:__initialize(o)
	self.G = Group { }
	self.children = self.G
	__initProps(self, o);
end

return _proto