#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Simple event firing test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Simple event firing sanity test");
print();
print("You should see the following printed to the console:");
print("    set b to [ 7, 8, 9 ]");
print("    set b to [ 10, 11, 12 ]");
print();
v1 = Node();
v1.a = SFVec3f(1,2,3);
v1.b = SFVec3f(4,5,6);
v1.a:addEvent(function(self) v1.b = v1.a; end);
v1.b:addEvent(function(self) print('    set b to '..v1.b); end);
v1.a = { 7,8,9 };
v1.a = SFVec3f(10,11,12);
