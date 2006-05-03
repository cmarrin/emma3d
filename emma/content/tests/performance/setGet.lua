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
-- Machine				Status				Time (rel)
-- -------				------				----------
-- 2.8GHz P4			JS					0.80 sec
-- 3GHz P4				Lua					0.52 sec
-- 1.7GHz P4			Lua					0.93 sec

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
local a = Object();
local b
local n = 1000000
if os.getenv("$CONTAINER_NAME") == "autoloader" then
	n = 100
end
local t = emma.getCurrentTime();
for i=0,n do
	a.thing1 = i;
	b = a.thing1;
end
t = emma.getCurrentTime() - t;
print("Test took "..t.." seconds");
