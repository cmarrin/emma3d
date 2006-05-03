
return class(Group, function(self)
	function __initialize(self,o)
        children = {
			Shape {
				geometry = Text2D {
					string = "Emma_Auto_Size",
					color = Color.yellow,
					font = "verdana18_bold"
				}
			}
		}
		initPropsFromTable(self,o)
    end
end)