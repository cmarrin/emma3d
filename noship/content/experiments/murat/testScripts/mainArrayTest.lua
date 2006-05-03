#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Simple Array test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Simple Array sanity test");
print();
print("You should see the following printed to the console:");
print("    a.s=goodbye");
print("    a=hello:3:2:1");
print("    b=1...2...3...hello");
print();
local a = Array();
local b = Array(1,2,3,"hello");
a[0] = b[3];
a[1] = b[2];
a[2] = b[1];
a[3] = b[0];
a.s = "goodbye";
print("    a.s="..a.s);
print("    a="..a:join(":"));
print("    b="..b:join("..."));
