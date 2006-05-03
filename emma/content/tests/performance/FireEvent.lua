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
-- 2.8GHz P4			JS - Initial				8.22 sec
-- 1.7GHz P4			JS - Initial				
-- 2.8GHz P4			JS - local func store		7.49 sec
-- 2.8GHz P4			JS - use JSScript			4.64 sec
-- 3GHz P4				Lua							3.25 sec
-- 1.7GHz P4			Lua							6.65 sec
--

require "emma"

print();
print();
print();
print("Timing test for accessing a native object");
print();
print("After a significant delay (wait for it...), you should see");
print("  the following printed to the console:");
print();
print("Start test...");
print("Test took XXX seconds (v1.b=10 11 12)");
print("    appx. XXXXXXX events per frame");
print();
print();
print("OK, here comes the output:");
print();


print("Start test...")
_G.v1 = Node()
_G.v1:registerField("a", "SFVec3f", SFVec3f(1,2,3))
_G.v1.b = SFVec3f(4,5,6)
_G.v1:addEvent(_G.v1, "a", function(self) _G.v1.b = _G.v1.a end);
local c = SFVec3f(10,11,12);
local d = {7,8,9};
local n = 1000000
if os.getenv("$CONTAINER_NAME") == "autoloader" then
	print "running inside auto loader, n set to 100"
	n = 100
end
local t = emma.getCurrentTime();
for i=0,n do
	--_G.v1.b = _G.v1.a
	--_G.v1.b = _G.v1.a
	--_G.v1:set_a(c)
	--_G.v1:set_a(d)
	_G.v1.a = d
	_G.v1.a = c
end
t = emma.getCurrentTime() - t;
print("Test took "..t.." seconds (v1.b=".._G.v1.b..")");
print("    appx. "..(0.033/(t/1000000)*2).." events per frame");
