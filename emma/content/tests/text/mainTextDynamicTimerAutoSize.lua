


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
			Shape {
				translation = { 0, -2, 0 },
				self = self,
				geometry = Text2D {
					DEF = "TEXT2",
					self = self,
					string = "Emma_Verdana18_bold",
					color = Color.yellow,
					font = "verdana18_bold",
				}
			},
			Shape {
				translation = { 0, 2, 0 },
				self = self,
				geometry = Text2D {
					DEF = "TEXT3",
					self = self,
					string = "Emma_Verdana18_bold",
					color = Color.red,
					font = "verdana18_bold",
				}
			},
			Timer {
				self = self,
				DEF = "TIMER",
				interval = 10,
				loop = true
			}
		}
		TIMER.fraction:addEvent(false,
							function(self)
								TEXT.string = "cycleTime = "..self.cycleTime
								TEXT2.string = "fraction = "..self.fraction
								TEXT3.string = "time = "..self.time
							end
		   )
		print ""
		print "Emma Text test"
		print ""
		print "You should see 3 text items"
		print "they should be changing rapidly reflecting timer values"
		print ""
		initPropsFromTable(self,o)
    end
end)