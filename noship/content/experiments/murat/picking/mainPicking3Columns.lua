
return ProtoNode {
	children = {
		Shape {
			pickable = true,
			pickEvent = DO { function(self) 
					--if ( self.pickEvent == "OVERMOVED" ) then
						print("pick event 1 "..self.pickEvent)
					--end
					end
					},
			geometry = MeshInline {
				url = "../assets/column.mesh"
			},
			translation = { -100, -40, 0 }
		},
		Shape {
			pickable = true,
			pickEvent = DO { function(self) print "pick event 2" end },
			geometry = MeshInline {
				url = "../assets/column.mesh"
			},
			translation = { 0, -40, 0 }
		},
		Shape {
			pickable = true,
			pickEvent = DO { function(self) print "pick event 3" end },
			geometry = MeshInline {
				url = "../assets/column.mesh"
			},
			translation = { 100, -40, 0 }
		},
	Viewpoint{
		position = { 0, 0, 300 }
	}
  }		
}