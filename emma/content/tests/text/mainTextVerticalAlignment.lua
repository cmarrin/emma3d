
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				translation = { -3.3, 0 , 0 },
				geometry = Text2D {
					string = "self, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "150",
					verticalAlignment = "self"
				}
			},
			Shape {
				translation = { -1.1, 0 , 0 },
				geometry = Text2D {
					string = "BOTTOM, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "150",
					verticalAlignment = "BOTTOM"
				}
			},
			Shape {
				translation = { 1.1, 0 , 0 },
				geometry = Text2D {
					string = "CENTER, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "150",
					verticalAlignment = "CENTER"
				}
			},
			Shape {
				translation = { 3.3, 0 , 0 },
				geometry = Text2D {
					string = "BASELINE, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 0, -1, 0 },
				scale = { 5, 1, 0 },
				material = Material {
					ambient = { 0.5, 0.5, 0.5 },
					diffuse = { 0.5, 0.5, 0.5 }
				},
				geometry = Mesh {
					vertexDefinition = {
						"VEC3F", "POSITION",
						"VEC3F", "NORMAL",
						"VEC2F", "TEXTURE_COORDINATES",
					},
					vertex = {
						-1, -1, 0,		0, 0, 1,		0.0, 1.0,
						  1, -1, 0,		0, 0, 1,		1.0, 1.0,
						  1,   1, 0,		0, 0, 1,		1.0, 0.0,
						-1,   1, 0,		0, 0, 1,		0.0, 0.0,
					},
					index = {
						0, 1, 2,
						0, 2, 3,
					}
				}
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 4 text items with different vertical alignments"
		print "as specified in the text"
		initPropsFromTable(self,o)
    end
end)