#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Simple Node loading test
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Simple Node loading test");
print();
print("Loads LoadNode.lua and sends it an event");
print("You should see the following printed to the console:");
print();
print("    LoadNode.lua loaded (before firing intial events)!!!");
print("    LoadNode.value fired, value='Message 1'");
print("    In LoadNode.lua after firing initial events");
print("    LoadNode.value fired, value='Message 2'");
print();
local n = Node("LoadNode.lua", { value = "Message 1" });
n.value = "Message 2";
