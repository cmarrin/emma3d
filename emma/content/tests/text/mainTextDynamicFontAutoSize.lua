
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
				interval = 10,
				loop = true,
			}
		}
		--TIMER.fraction = TIMER.fraction
		TIMER.fraction:addEvent(false,
					function(self)
						if ( self.fraction >= 0.2 ) then
							TEXT.font = "gse8x16_bold"
						end
					end
		)
		print ""
		print "Emma Text test"
		print ""
		print "You should see 1 text item"
		print "its font should change after awhile"
		print ""
		initPropsFromTable(self,o)
    end
end)