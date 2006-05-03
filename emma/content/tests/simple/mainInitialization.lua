
--[[
##########################################################################
#
#   Description:
#	Test ordering of initialization, in case of regressions
#
#   Author(s) : Murat Aktihanoglu
#
##########################################################################
]]

print();
print();
print();
print("Simple Emma sanity test");
print();
print("You should see the following printed to the console:");
print( );
print("ProtoNode:preInitialize");
print("ProtoNode:__initialize");
print("Text2D:preInitialize");
print("Text2D:__initialize");
print("Text2D:initialize");
print("ProtoNode:initialize");
print("    ");
print("Output starts here:");
print("    ");


return class(Group, function(self)
    MyText2D = class(Text2D, function(self)
		function __initialize(self,o)
			print("Text2D:__initialize")
			initPropsFromTable(self,o)
		end
		function initialize(self)
			print("Text2D:initialize")
		end
		function preInitialize(self)
			print("Text2D:preInitialize")
		end
	end)
	function __initialize(self,o)
		print("ProtoNode:__initialize")
        self:setContent {
			Shape {
				geometry = self.MyText2D {
					string = "Emma_Initialization_Example",
					color = Color.yellow,
					font = "verdana18_bold"
				}
			}
		}
		 initPropsFromTable(self,o)
    end
	function preInitialize(self)
		print("ProtoNode:preInitialize")
	end
	function initialize(self)
		print("ProtoNode:initialize")
    end
end)
