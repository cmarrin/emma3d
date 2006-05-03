
return ProtoNode {
	__initialize = function(self,o)
        self.children = {
			Shape {
				geometry = Text2D {
					string = "Emma",
					color = Color.white,
					font = "verdana18_bold",
					width = 4,
					height = 1
				}
			}
		}
		 __initProps(self,o)
    end
}