
luaopen = loadlib("wxLuaDLL.dll", "wxLua")
if luaopen ~= nil then
    wx = luaopen()
    print("wxLua version is", wx.Version)
    luaopen = nil
    collectgarbage()
end

if wx ~= nil then
    dofile("Examples\\Scribble.wx.lua")
    wx.wxGetBaseApp():MainLoop()
    wx = nil
    collectgarbage()
end

print("done.")


