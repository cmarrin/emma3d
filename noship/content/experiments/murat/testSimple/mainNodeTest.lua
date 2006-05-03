#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Simple Node test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Simple Node sanity test");
print();
print("You should see the following printed to the console:");
print("    v1.a = [ 7, 8, 9 ], v1.b = [ 4, 5, 6 ]");
print();
local v1 = Node();
v1.a = SFVec3f(1,2,3);
v1.b = SFVec3f(4,5,6);
v1.a = { 7,8,9 };
print("    v1.a = ",v1.a,", v1.b = ",v1.b);
