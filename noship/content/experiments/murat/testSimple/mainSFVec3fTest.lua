#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Simple SFVec3f test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Simple SFVec3f sanity test");
print();
print("You should see the following printed to the console:");
print("    v1=[ 1, 2, 3 ], v2=[ 4, 5, 6 ], v3=[ 5, 7, 9 ], v1a=[ 12, 13, 14 ]");
print();
local v1 = SFVec3f(1,2,3);
local v1a = SFVec3f({ 12,13,14 });
local v2 = SFVec3f(4,5,6);
local v3 = v1:add(v2);
print("    v1="..v1..", v2="..v2..", v3="..v3..", v1a="..v1a);
