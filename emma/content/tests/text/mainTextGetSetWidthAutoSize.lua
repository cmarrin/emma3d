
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
				self = self,
				DEF = "TIMER",
				interval = 2,
				loop = true
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 1 text item"
		print "it should change to its set width after awhile"
		print ""
		TIMER.cycleTime:addEvent(false,
					function(self)
						local a = TEXT:getSetWidth("Emma")
						print "in event"
						TEXT.string = "set width of (Emma) = "..a
					end
		)
		initPropsFromTable(self,o)
    end
end)