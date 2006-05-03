--[[########################################################################
#
#   Description:
#   Test of class() function
#
#   Author(s) : Chris Marrin
#
##########################################################################]]

require "luafusion"

print()
print()
print()
print("Test of class() function")
print()
print("You should see the following printed to the console:")
print();
print("    Show(x), a = foo")
print("    Show(y), a = bar")
print();
print("    before change:")
print("        x.a=foo, x.b=6.28, x.c=12.7, 5.6, 7.9")
print("        y.a=bar, y.b=12, y.c=12.7, 5.6, 7.9")
print();
print("    after change:")
print("        x.a=googoo, x.b=6.28, x.c=12.7, -1, 7.9")
print("        y.a=bar, y.b=-2, y.c=12.7, -1, 7.9")
print();
print();
print("--- Start Test ---")
print();

local C = class("AClass", Object, function(self)
	function show(self, param)
		print("    Show(", param, "), a = ", a);
	end
	a = "hello"
	b = 3.14
	c = Array(12.7, 5.6, 7.9)
	
	function initialize(self, p1, p2)
		a = p1
		b = p2
	end
end)

local x = C("foo", 6.28)
local y = C("bar", 12)
x:show("x")
y:show("y")

print();
print("    before change:")
print("        x.a=", x.a, ", x.b=", x.b, ", x.c=", x.c)
print("        y.a=", y.a, ", y.b=", y.b, ", y.c=", y.c)

C.c[1] = -1
x.a = "googoo"
y.b = -2

print();
print("    after change:")
print("        x.a=", x.a, ", x.b=", x.b, ", x.c=", x.c)
print("        y.a=", y.a, ", y.b=", y.b, ", y.c=", y.c)
print();
print();

