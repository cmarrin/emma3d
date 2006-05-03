
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				geometry = Text2D {
					string = "maxWidth 100, maxHeight 0, center, One brown fox jumped over the restaurant at the end of the universe",
					color = Color.yellow,
					font = "verdana18_bold",
					maxWidth = "100",
					maxHeight = 0
				}
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "In this scene, there is one text item with maxHeight = 0, so you should not see it"
		print ""
		initPropsFromTable(self,o)
    end
end)