
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				geometry = Text2D {
					string = "Line One\nLine Two\nAnd ... Line Three!!!",
					color = Color.yellow,
					font = "verdana18_bold"
				}
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see two lines of text"
		print "It should be screen-aligned"
		print ""
		initPropsFromTable(self,o)
    end
end)