
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				self = self,
				geometry = Text2D {
					DEF = "TEXT",
					self = self,
					string = "Emma_Verdana18_bold",
					color = Color.white,
					font = "verdana18_bold",
				}
			},
			Timer {
				DEF = "TIMER",
				self = self,
				interval = 2,
				loop = true,
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 1 text item"
		print "it should change after awhile"
		print ""
		TIMER.cycleTime:addEvent(false,
					function(self)
						TEXT.string = "New Emma Text"
					end
		)
		initPropsFromTable(self,o)
    end
end)