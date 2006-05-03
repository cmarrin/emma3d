#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Simple test of Stream handling
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Simple stream handling test");
print();
print("You should see the following printed to the console:");
print("    stream = [ Emma object:Stream ]");
print();
print("Start test...");
print();

addStream("ema", "text/x-emma", Stream);
local stream = getStream("mainSimpleTest.ema");
print("    stream = "..stream);
