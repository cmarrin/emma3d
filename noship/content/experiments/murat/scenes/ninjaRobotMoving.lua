--[[######################################################################
# Copyright (C) 2005		Murat Aktihanoglu	
##########################################################################
#
#   Description:
#   Scene test with Ninja, Robot, Particle systems, and shadows
#
#   Author(s) : Murat Aktihanoglu	
#
########################################################################]]

print();
print();
print();
print("Scene test with Ninja, Robot, Particle systems, columns and shadows");
print();
print("You should see shadow casting on the columns");
print();

return ProtoNode {
	children = 
	Group {
		children = { 
			Environment{
				shadowTechnique = "SHADOWTYPE_STENCIL_ADDITIVE"
			},
			Shape{
				translation = { -180, 60, 0 },
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
			},
			Shape{
				translation = { 180, 60, 0 },
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
			},
			Shape{
				DEF = "ROBOT",
				translation = { -40, -20, 0 },
				rotation = { 0, 1, 0, -1.5708 },
				geometry = MeshInline {
					url = "assets/robot.mesh",
					currentAnimations = {
						MeshAnimation { name = "Walk" }
					},
					assetURLs = { "assets/Examples.program", "assets/robot.material" },
					timer = Timer { loop = true }
				}
			},			
			Timer {
				interval = 30,
				loop = true,
				fraction = DO {
					function(self)
						-- circle around 0,0,0
						--local a = self.ROBOT.translation
						--a.x, a.z = math.sin( self.fraction*Math.PI*2 ), math.cos( self.fraction*Math.PI*2 )
						--self.ROBOT.translation = a
						self.ROBOT.translation = { math.sin( self.fraction*Math.PI*2 ), self.ROBOT.translation.y, math.cos( self.fraction*Math.PI*2 ) }
						self.ROBOT.rotation = { 0,1,0,self.fraction*Math.PI*2 } 
					end
				}
			},
			Shape{
				translation = { 40, -80, 0 },
				geometry = MeshInline {
					url = "assets/ninja.mesh",
					assetURLs = "assets/ninja.material",
					currentAnimations = {
						MeshAnimation { name = "Walk" }
					},
					timer = Timer { loop = true }
				},
			},			
			Shape {
				translation = { 0, 0, 0 },
				geometry = ParticleInline {url = "Examples/PurpleFountain"},
				},
			Shape {
				translation = { -100, 0, 0 },
				geometry = ParticleInline {url = "Examples/Smoke"},
				},
			Shape {
				translation = { 100, 0, 0 },
				geometry = ParticleInline {url = "Examples/Smoke"},
				}
		}
	}
}