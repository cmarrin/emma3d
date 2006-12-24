--[[########################################################################
#
#   Description:
#   Simple Node test
#
#   Author(s) : Chris Marrin
#
##########################################################################]]

fusion = require "fusion"

print();
print();
print();
print("Simple Object sanity test");
print();
print("You should see the following printed to the console:");
print("    obj.a=5, obj.b=hello, obj.c=[ Fusion object:Object (0x?????? )]");
print();

print("*** fusion.Object=", fusion.Object)

_G.obj = Object();
_G.obj.a = 5;
_G.obj.b = "hello"
_G.obj.c = Object();
print("    obj.a=".._G.obj.a..", obj.b=".._G.obj.b..", obj.c=".._G.obj.c);

local f = fusion.XML:toLua(File():open("../../content/tests/fusion/simpleTest.xml"))
print("    f=", f)

