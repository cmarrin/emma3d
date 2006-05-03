--[[########################################################################
#
#   Description:
#   Simple Node test
#
#   Author(s) : Chris Marrin
#
##########################################################################]]

require "emma"

print();
print();
print();
print("Simple Emma sanity test");
print();
print("You should see the following printed to the console:");
print("    set d to 7 8 9");
print("    set d to 10 11 12");
print("    node.a=10 11 12, node.b=hello, node.c=[ Emma node:Node (0x?????? )]");
print();

_G.node = Node();
_G.node:registerField("a", "SFVec3f", SFVec3f(1,2,3))
_G.node.b = "hello"
_G.node.c = Node();
_G.node:registerField("d", "SFVec3f", SFVec3f(4,5,6))
_G.node:addEvent(_G.node, "a", function(self) _G.node.d = _G.node.a; end);
_G.node:addEvent(_G.node, "d", function(self) print('    set d to '.._G.node.d); end);
_G.node.a = { 7,8,9 };
_G.node.a = SFVec3f(10,11,12);

print("    node.a=".._G.node.a..", node.b=".._G.node.b..", node.c=".._G.node.c);
