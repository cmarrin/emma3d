

return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				translation = { 0, 2, 0 },
				geometry = Text2D {
					string = "Emma",
					color = Color.white,
					font = "verdana18_bold",
				}
			},
			Shape {
				translation = { 0, 0, 0 },
				geometry = Text2D {
					string = "EmmaCentered",
					color = Color.yellow,
					font = "verdana18_bold",
				}
			},
			Shape {
				translation = { 0, -2, 0 },
				geometry = Text2D {
					string = "EmmaCenteredText",
					color = Color.red,
					font = "verdana18_bold",
				}
			},
			-- left aligned
			Shape {
				translation = { -6, 2, 0 },
				geometry = Text2D {
					string = "Emma",
					color = Color.white,
					font = "verdana18_bold",
					alignment = "LEFT"
				}
			},
			Shape {
				translation = { -6, 0, 0 },
				geometry = Text2D {
					string = "EmmaLeftAligned",
					color = Color.yellow,
					font = "verdana18_bold",
					alignment = "LEFT"
				}
			},
			Shape {
				translation = { -6, -2, 0 },
				geometry = Text2D {
					string = "EmmaLeftAlignedText",
					color = Color.red,
					font = "verdana18_bold",
					alignment = "LEFT"
				}
			},
			-- right aligned
			Shape {
				translation = { 6, 2, 0 },
				geometry = Text2D {
					string = "Emma",
					color = Color.white,
					font = "verdana18_bold",
					alignment = "RIGHT"
				}
			},
			Shape {
				translation = { 6, 0, 0 },
				geometry = Text2D {
					string = "EmmaRightAligned",
					color = Color.yellow,
					font = "verdana18_bold",
					alignment = "RIGHT"
				}
			},
			Shape {
				translation = { 6, -2, 0 },
				geometry = Text2D {
					string = "EmmaRightAlignedText",
					color = Color.red,
					font = "verdana18_bold",
					alignment = "RIGHT"
				}
			},
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 3 rows of text in 3 columns"
		print "They should be properly aligned as advertised"
		print ""
		initPropsFromTable(self,o)
    end
end)