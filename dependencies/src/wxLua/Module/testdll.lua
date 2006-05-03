-- library tester
-----------------

local libname="wxLUA"
local libfile = "./wxLuaDLL.dll";
local funcname = "wxLua";


if( loadlib == nil ) then
   error( "Unable to load "..libname.." library. No Loadlib found" );
end

local func,os_err,canonical_err;

func, os_err, canonical_err = loadlib( libfile, funcname );

if( not func ) then
   if( canonical_err == "absent" ) then
      error( "Unable to load "..libname.." library. Lua built without loadlib." );
   end
   if( canonical_err == "init" ) then
      error( libname.." library ("..libfile..") is missing init function ("..funcname..")\nOS said: "..os_err);
   end
   if( canonical_err == "open" ) then
      error( libname.." library ("..libfile..") cannot be loaded.\nOS said: "..os_err);
   end
end

print("library loaded, call it...")

wx = func();
print(libname.." Version: "..wx.Version)

print("library call succesful.")

dofile("../Examples/Calculator.wx.lua")

wx.wxGetBaseApp():MainLoop()

wx = nil

collectgarbage()

print("done")


