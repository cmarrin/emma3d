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
-- 2.8GHz P4			JS - Using JSClass			2.17 sec
-- 1.7GHz P4			JS - Using JSClass			4.01 sec
-- 1.7GHz P4			JS - Using ObjectOps		3.95 sec
-- 1.7GHz P4			JS - EcValue optimiz.		3.45 sec
-- 2.8GHz P4			JS - SFVec3f optimiz.		2.23 sec
-- 1.7GHz P4			JS - SFVec3f optimiz.		4.26 sec
-- 3GHz P4				Lua							1.03 sec
-- 1.7GHz P4			Lua							2.21 sec
--
-- This test took around 6.2 seconds in Blendo!

require "emma"

print();
print();
print();
print("Timing test for accessing a native object");
print();
print("You should see the following printed to the console:");
print();
print("Start test...");
print("Test took XXX seconds");
print();
print();
print("OK, here comes the output:");
print();

print("Start test...");
local a = SFVec3f();
local ax,ay,az;
local n = 1000000
if os.getenv("$CONTAINER_NAME") == "autoloader" then
	n = 100
end
local t = emma.getCurrentTime();
for i=0,n do
	a.x = i; a.y = i+1; a.z = i+2;
	ax = a.x;
	ay = a.y;
	az = a.z;
end
t = emma.getCurrentTime() - t;
print("Test took "..t.." seconds");
