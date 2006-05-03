
local wSlider = {};

return ProtoNode {

	WxGUI = ProtoNode( "<<$SYS_DIR>>/EmmaWxGUI.emx",{}),
	
	initialize = function(self)
	
		local res = wx.wxXmlResourceGetDefault()
		
		res:InitAllHandlers()
		
		res:Load(resource.environment["$APP_DIR"].."first.xrc")
		
		dialog = wx.wxEmptyDialog()
		
		if res:LoadDialogCreate(dialog, wx.wxNull, "ID_DIALOG") == wx.FALSE then
			wx.wxMessageBox("Error loading xrc resources!",
							"simpleTest",
							wx.wxOK + wx.wxICON_EXCLAMATION,
							wx.wxNull)
		end
        dialog:Centre()
        dialog:Show(wx.TRUE)

	    wSlider  = wx.wxFindWindowByName("ID_SLIDER", dialog);
	    
		if not wSlider:DynamicCast("wxSlider") then
			print("error!!!")
		else 
			print("initial value ="..wSlider:GetValue())
		end
			
        dialog:ConnectEvent( 
			res:GetXRCID("ID_SLIDER"), 
			wx.wxEVT_COMMAND_SLIDER_UPDATED,
	        function(event) 
				if ( wSlider ) then
					self.T.rate = wSlider:GetValue()/10000
--					print("value = "..wSlider:GetValue())
				end	
			end
		)
	end,
	
	__initialize = function(self,o)
		self.children = {

			Shape {
				DEF = "Rotor",
				translation = { 0, 0, -50 },
				scale = { 0.5, 0.5, 0.5 },
				material = MaterialInline {
					name = "Examples/EnvMappedRustySteel",
					assetURLs = { "../scenes/assets/EnvMapTest.material" }
				},			
				geometry = MeshInline {
					url = "../scenes/assets/ogrehead.mesh",
					assetURLs = { "../scenes/assets/Ogre.material" }
				}
			} ,
			Timer {
				DEF = "T",
				interval = 10,
				loop = true,
				fraction = DO {
					function(self)
						self.Rotor.rotation = { 0, 1, 0, self.fraction*Math.PI*2 }
					end
				}
			}

		}
		__initProps(self,o)
	end
}
