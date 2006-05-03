
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				geometry = Text2D {
					string = "maxWidth 100, center, pertaining to a very long word = HIPPOPOTOMONSTROSESQUIPEDALIAN",
					color = Color.yellow,
					font = "verdana13",	--"verdana18_bold",
					maxWidth = "100"
				}
			},
			Shape {
				translation = { -5, 0 , 0 },
				geometry = Text2D {
					string = "maxWidth 150, left, FLOCCINAUCINIHILIPILIFICATION = an estimation of something as worthless",
					color = Color.red,
					font = "verdana13",	--"verdana18_bold",
					maxWidth = "150",
					alignment = "LEFT"
				}
			},
			Shape {
				translation = { 5, 0 , 0 },
				geometry = Text2D {
					string = "maxWidth 200, right, ANTIDISESTABLISHMENTARIANISM does not mean HONORIFICABILITUDINITATIBUS",
					color = Color.blue,
					font = "verdana13",	--"verdana18_bold",
					maxWidth = "200",
					alignment = "RIGHT"
				}
			},
			Shape {
				translation = { 0, 0, 0 },
				scale = { 5, 2, 0 },
				material = Material {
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
		print "You should see 3 text items with long words, divided into multiple lines "
		print "with the maxWidth attribute"
		print ""
		initPropsFromTable(self,o)
    end
end)