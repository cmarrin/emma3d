--[[
########################################################################
#
#   Description:
#   Timing test for accessing a native object
#
#   Author(s) : Chris Marrin
#
##########################################################################]]
--
-- Machine				Status						Time (rel)
-- -------				------						----------
-- 2.8GHz P4			JS - Initial				3.58 sec
-- 1.7GHz P4			JS - Initial				5.64 sec
-- 3GHz P4				Lua							2.59 sec
-- 1.7GHz P4			Lua							4.85 sec
--

require "emma"

print();
print();
print();
print("Timing test for accessing a native object");
print();
print("After a delay (wait for it...), you should see");
print("  the following printed to the console:");
print();
print("Start test...");
print("Test took XXX seconds");
print();
print();
print("OK, here comes the output:");
print();

print("Start test...");
local v1 = Node();
v1.a = SFVec3f(1,2,3);
v1.b = SFVec3f(4,5,6);
local c = SFVec3f(10,11,12);
local d = { 7,8,9 };
local ax, ay, az;

local n = 1000000
if os.getenv("$CONTAINER_NAME") == "autoloader" then
	n = 100
end
local t = emma.getCurrentTime();
for i=0,n do
	v1.a = d;
	v1.b = c;
	ax = v1.a.x;
	ay = v1.a.y;
	az = v1.a.z;
end
t = emma.getCurrentTime() - t;
print("Test took "..t.." seconds");
