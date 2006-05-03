--[[/*
##########################################################################
#
#   Description:
#   Mesh morphing test
#
#   Author(s) : Murat Aktihanoglu
#
##########################################################################
*/]]

local wChoice = {};
local wScript = {};
local wHeadlight = {};
local wGauge = {};

disableAllAnimations = function()
	lTop.BACKFLIP.enabled = false;
	lTop.SIDEKICK.enabled = false;
	lTop.CROUCH.enabled = false;
	lTop.WALK.enabled = true;
end

-- script to get executed
globalScript = "lTop.NINJA.rotation = { 0, 1, 0, lTop.T.fraction*Math.PI*2 }"

return ProtoNode {

	WxGUI = ProtoNode( "<<$SYS_DIR>>/EmmaWxGUI.emx",{}),
	
	initialize = function(self)
	
		local res = wx.wxXmlResourceGetDefault()
		
		res:InitAllHandlers()
		
		res:Load(resource.environment["$APP_DIR"].."ninja.xrc")
		
		dialog = wx.wxEmptyDialog()
		
		if res:LoadDialogCreate(dialog, wx.wxNull, "ID_DIALOG") == wx.FALSE then
			wx.wxMessageBox("Error loading xrc resources!",
							"ninja moves!",
							wx.wxOK + wx.wxICON_EXCLAMATION,
							wx.wxNull)
		end
        dialog:Move(5,5)
        dialog:Show(wx.TRUE)

	    wChoice  = wx.wxFindWindowByName("ID_CHOICE", dialog);
	    
		if not wChoice:DynamicCast("wxChoice") then
			print("choice ctrl error!!!")
		else 
			print("initial value ="..wChoice:GetStringSelection())
		end
		
	    wScript  = wx.wxFindWindowByName("ID_TEXTCTRL", dialog);
	    
		if not wScript:DynamicCast("wxTextCtrl") then
			print("text ctrl error!!!")
		else 
			print("initial value ="..wScript:GetValue())
			wScript:SetValue(globalScript)
		end
	    
	    wHeadlight  = wx.wxFindWindowByName("ID_CHECKBOX", dialog);
	    
		if not wHeadlight:DynamicCast("wxCheckBox") then
			print("checkbox ctrl error!!!")
		else 
			wHeadlight:SetValue(true)
		end
		
	    wGauge  = wx.wxFindWindowByName("ID_GAUGE", dialog);
	    
		if not wGauge:DynamicCast("wxGauge") then
			print("gauge ctrl error!!!")
		else 
			wGauge:SetValue(0)
		end
		
	    wBackground  = wx.wxFindWindowByName("ID_RADIOBOX", dialog);
	    
		if not wBackground:DynamicCast("wxRadioBox") then
			print("radio box ctrl error!!!")
		else 
		end
		
		lTop = self;
		
		-- Choice event handling
        dialog:ConnectEvent( 
			res:GetXRCID("ID_CHOICE"), 
			wx.wxEVT_COMMAND_CHOICE_SELECTED,
	        function(event) 
				if ( wChoice ) then
					local s = wChoice:GetStringSelection()
					print("selection changed ")
					print(s)
					disableAllAnimations()
					if ( s == "Walk" ) then
						lTop.WALK.enabled = true;
					elseif ( s == "SideKick" ) then
						lTop.SIDEKICK.enabled = true;
					elseif ( s == "Crouch" ) then
						lTop.CROUCH.enabled = true;
					elseif ( s == "Backflip" ) then
						lTop.BACKFLIP.enabled = true;
					end
				end	
			end
		)
		
		-- button event handling
        dialog:ConnectEvent( 
			res:GetXRCID("ID_BUTTON"), 
			wx.wxEVT_COMMAND_BUTTON_CLICKED,
	        function(event) 
				local s = wScript:GetValue()
				print("script will change to ")
				print(s)
				globalScript = s
			end
		)
		
		-- checkbox event handling
        dialog:ConnectEvent( 
			res:GetXRCID("ID_CHECKBOX"), 
			wx.wxEVT_COMMAND_CHECKBOX_CLICKED,
	        function(event) 
				print("headlight = ",wHeadlight:GetValue())
				lTop.ENV.headlight = wHeadlight:GetValue()
			end
		)
		-- checkbox event handling
        dialog:ConnectEvent( 
			res:GetXRCID("ID_RADIOBOX"), 
			wx.wxEVT_COMMAND_RADIOBOX_SELECTED,
	        function(event) 
				print("headlight = ",wHeadlight:GetValue())
				if ( 0 == wBackground:GetSelection() ) then
					lTop.BEACHSTONES.visible = true
					lTop.ROCKWALL.visible = false
				else
					lTop.BEACHSTONES.visible = false
					lTop.ROCKWALL.visible = true
				end
			end
		)

	end,
	
	__initialize = function(self,o)
		self.children = {
			
			Environment {
				self = self,
				DEF = "ENV",
			},
			-- bg image 1
			Shape {
				self = self,
				DEF = "BEACHSTONES",
				material = Material {
					self = self,
					ambient = { 1, 1, 1, 1 },
					texture = Texture {
						self = self,
						surface = ImageSurface {
							self = self,
							url = "../assets/BeachStones.jpg"
						}
					}
				},			
				geometry = Mesh {
					self = self,
					vertex = {   -2, 2, 0,  0.0, 0.0,
								2, 2, 0,  1.0, 0.0,
								-2,-2, 0,  0.0, 1.0,
								2,-2, 0,  1.0, 1.0  
								},
					index = { 
						0, 3, 1,
						0, 2, 3
					},
					meshType = "TRIANGLE_INDEXED",
					vertexDefinition = { "VEC3F", "POSITION", "VEC2F", "TEXTURE_COORDINATES" },
					vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
					indexType = "HBU_STATIC_WRITE_ONLY",
				},
				translation = { 0, 5, -30 },
				rotation = { 1, 0, 0, 0 }, --Math.PI/2 },
				scale = { 5, 5, 5 },
				visible = true
			},
			-- bg image 2
			Shape {
				self = self,
				DEF = "ROCKWALL",
				material = Material {
					self = self,
					ambient = { 1, 1, 1, 1 },
					texture = Texture {
						self = self,
						surface = ImageSurface {
							self = self,
							url = "../assets/rockwall.tga"
						}
					}
				},			
				geometry = Mesh {
					self = self,
					vertex = {   -2, 2, 0,  0.0, 0.0,
								2, 2, 0,  1.0, 0.0,
								-2,-2, 0,  0.0, 1.0,
								2,-2, 0,  1.0, 1.0  
								},
					index = { 
						0, 3, 1,
						0, 2, 3
					},
					meshType = "TRIANGLE_INDEXED",
					vertexDefinition = { "VEC3F", "POSITION", "VEC2F", "TEXTURE_COORDINATES" },
					vertexType = "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE",
					indexType = "HBU_STATIC_WRITE_ONLY",
				},
				translation = { 0, 5, -35 },
				rotation = { 1, 0, 0, 0 },
				scale = { 5, 5, 5 },
				visible = false
			},
			Shape {
				self = self,
				DEF = "NINJA",
				translation = { 0, -3, -5 },
				scale = { 0.04, 0.04, 0.04 },
				rotation = { 0,1,0, 2.9 },
				geometry = MeshInline {
					self = self,
					url = "../assets/ninja.mesh",
					assetURLs = { "../assets/ninja.material" },
					currentAnimations = {
						MeshAnimation {
							self = self,
							DEF = "WALK",
							name = "Walk",
							enabled = true;
						},
						MeshAnimation {
							self = self,
							DEF = "SIDEKICK",
							name = "SideKick",
							enabled = false; 
						},
						MeshAnimation {
							self = self,
							DEF = "CROUCH",
							name = "Crouch",
							enabled = false; 
						},
						MeshAnimation {
							self = self,
							DEF = "BACKFLIP",
							name = "Backflip",
							enabled = false; 
						}
					},
					timer = Timer { self = self, loop = true }
				}
			} ,
			Timer {
				self = self,
				DEF = "T",
				interval = 10,
				loop = true,
			},
			BackgroundInline{
				self = self,
				url = { "../assets/Skybox.material" },
				name = "Examples/MorningSkyBox",
				type = "SKYBOX"
			}

		}
	   	self.T.fraction = self.T.fraction
		self.T.fraction:addEvent(false,
            function(self)
                    wGauge:SetValue(1000*self.fraction)
                    eval(globalScript)
            end
        )
		__initProps(self,o)
	end
}
