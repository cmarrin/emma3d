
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
				interval = 10,
				loop = true,
			}
		}
		print ""
		print "Emma Text test"
		print ""
		print "You should see 1 white text item"
		print "it should become blue after awhile"
		print ""
		TIMER.fraction:addEvent(false,
					function(self)
						if ( self.fraction >= 0.8 ) then
							TEXT.color = Color.blue
						end
					end
		)
		initPropsFromTable(self,o)
    end
end)