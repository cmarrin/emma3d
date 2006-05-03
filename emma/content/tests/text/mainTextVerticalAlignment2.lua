
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				translation = { -3.3, 3.2, 0 },
				geometry = Text2D {
					string = "verdana12, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana12",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { -1.1, 3.2, 0 },
				geometry = Text2D {
					string = "verdana12_bold, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana12_bold",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 1.1, 3.2, 0 },
				geometry = Text2D {
					string = "verdana13, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana13",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 3.3, 3.2, 0 },
				geometry = Text2D {
					string = "verdana13_bold, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana13_bold",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { -3.3, 1 , 0 },
				geometry = Text2D {
					string = "verdana14, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana14",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { -1.1, 1 , 0 },
				geometry = Text2D {
					string = "verdana14_bold, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana14_bold",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 1.1, 1 , 0 },
				geometry = Text2D {
					string = "verdana18, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana18",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 3.3, 1 , 0 },
				geometry = Text2D {
					string = "verdana18_bold, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { -3.3, -2.2 , 0 },
				geometry = Text2D {
					string = "mcs11_prop_condensed, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "mcs11_prop_condensed",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { -1.1, -2.2 , 0 },
				geometry = Text2D {
					string = "mcs11_prop, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "mcs11_prop",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 1.1, -2.2 , 0 },
				geometry = Text2D {
					string = "mcs12_prop, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "mcs12_prop",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 3.3, -2.2 , 0 },
				geometry = Text2D {
					string = "mcs13_prop, One brown fox jumped over the restaurant at the end of the universe say",
					color = Color.yellow,
					font = "mcs13_prop",
					maxWidth = "150",
					verticalAlignment = "BASELINE"
				}
			},
			Shape {
				translation = { 0, 2.2, 0 },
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
			},
			Shape {
				translation = { 0, 0, 0 },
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
			},
			Shape {
				translation = { 0, -3.2, 0 },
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
		print "You should see 12 text items with different fonts"
		print "as specified in the text.  The baselines should all align."
		initPropsFromTable(self,o)
    end
end)