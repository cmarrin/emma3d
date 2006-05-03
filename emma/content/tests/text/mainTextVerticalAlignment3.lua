
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				translation = { -3.3, 0 , 0 },
				geometry = Text2D {
					string = "one line",
					color = Color.yellow,
					font = "verdana13",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { -1.1, 0 , 0 },
				geometry = Text2D {
					string = "two lines, two lines, and then no more",
					color = Color.yellow,
					font = "verdana13",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 1.1, 0 , 0 },
				geometry = Text2D {
					string = "three lines, three lines, three lines, whatever will happen here",
					color = Color.yellow,
					font = "verdana13",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 3.3, 0 , 0 },
				geometry = Text2D {
					string = "four lines, four lines, four lines, four lines, four calling birds and a partridge in a pear tree",
					color = Color.yellow,
					font = "verdana13",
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