--[[
// Timing test for garbage collection
//
// Machine				Status				Time (rel)
// -------				------				----------
// 2.8GHz P4			
// 1.7GHz P4			
//
]]

require "emma"

print("Start test...");

local t = emma.getCurrentTime();

for i=1,1000000 do
	a = Node();
	a = nil;           -- this will get the global a garbage-collected ?
end
	
t = emma.getCurrentTime() - t;
print("Test took "..t.." seconds");
		
