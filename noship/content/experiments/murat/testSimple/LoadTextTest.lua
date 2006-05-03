#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Load EmmaNode2D.emx to test extension loading functionality
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Load EmmaNode2D.emx");
print();
print("You should see the string 'A New String' in white in the window");
print();

local _proto = Node();
function _proto:__initialize(o)
	self.children = Node("<<$SYS_DIR>>/EmmaNode2D.emx", { string = "A New String" });
	__initProps(self, o);
end

return _proto;