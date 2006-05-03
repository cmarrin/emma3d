
return ProtoNode {
	children = 
	Group {
		children = { 
			Environment{
				shadingModel = "FLAT",
				shadowTechnique = "SHADOWTYPE_STENCIL_ADDITIVE"
			},
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { -50, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/athene.mesh",
				},
				translation = { 0, 0, 0 }
			},
			Shape{
				geometry = MeshInline {
					url = "assets/column.mesh",
				},
				translation = { 50, 0, 0 }
			}
		}
	}
}