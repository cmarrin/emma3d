

luaopen = loadlib("wxLuaDLL.dll", "wxLua")

wx = luaopen()
print(wx.Version)

luaopen = nil

dofile("..\\Examples\\Calculator.wx.lua")

wx.wxGetBaseApp():MainLoop()

wx = nil

collectgarbage()

print("done")


