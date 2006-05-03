
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				translation = { -6, 0, 0 },
				geometry = Text2D {
					string = "ZPosition0",
					color = Color.white,
					font = "verdana18_bold",
				}
			},
			Shape {
				translation = { 0, 0, -5 },
				geometry = Text2D {
					string = "ZPosition-5",
					color = Color.yellow,
					font = "verdana18_bold",
				}
			},
			Shape {
				translation = { 6, 0, -10 },
				geometry = Text2D {
					string = "ZPosition-10",
					color = Color.red,
					font = "verdana18_bold",
				}
			},
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 3 text items"
		print "Each should be screen aligned"
		print "at different depths"
		print ""
		initPropsFromTable(self,o)
    end
end)