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
print("Simple Object sanity test");
print();
print("You should see the following printed to the console:");
print("    obj.a=5, obj.b=hello, obj.c=[ Emma object:Object ]");
print();
local obj = Object();
obj.a = 5;
obj.b = "hello"
obj.c = Object();
print("    obj.a="..obj.a..", obj.b="..obj.b..", obj.c="..obj.c);
