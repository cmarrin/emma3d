
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				geometry = Text2D {
					string = "maxWidth 100, center, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "100"
				}
			},
			Shape {
				translation = { -5, 0 , 0 },
				geometry = Text2D {
					string = "maxWidth 150, left, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.red,
					font = "verdana18_bold",
					maxWidth = "150",
					alignment = "LEFT"
				}
			},
			Shape {
				translation = { 6, 0 , 0 },
				geometry = Text2D {
					string = "maxWidth 200, right, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.blue,
					font = "verdana18_bold",
					maxWidth = "200",
					alignment = "RIGHT"
				}
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 3 text items divided into multiple lines "
		print "with the maxWidth attribute"
		print ""
		initPropsFromTable(self,o)
    end
end)