
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				geometry = Text2D {
					string = "maxWidth 100, maxHeight 50, center, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "100",
					maxHeight = "50"
				}
			},
			Shape {
				translation = { -4, 0 , 0 },
				geometry = Text2D {
					string = "maxWidth 150, maxHeight 75, left, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.red,
					font = "verdana18_bold",
					maxWidth = "150",
					maxHeight = "75",
					alignment = "LEFT"
				}
			},
			Shape {
				translation = { 4, 0 , 0 },
				geometry = Text2D {
					string = "maxWidth 200, maxHeight 100, right, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.green,
					font = "verdana18_bold",
					maxWidth = "200",
					maxHeight = "100",
					alignment = "RIGHT"
				}
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 3 text items divided into multiple lines "
		print "with different maxHeight attributes as specified in the text"
		print ""
		initPropsFromTable(self,o)
    end
end)