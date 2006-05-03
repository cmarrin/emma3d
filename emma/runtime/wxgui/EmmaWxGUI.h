/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005 Manyone Foundation http://www.manyone.net
Also see acknowledgements in ***

This library is free software; you can redistribute it and/or modify it
under the terms of the GNU Lesser General Public License (LGPL) as 
published by the Free Software Foundation; either version 2.1 of the 
License, or (at your option) any later version.

This library is distributed in the hope that it will be useful, but 
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY 
or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public 
License for more details.

You should have received a copy of the GNU Lesser General Public License 
along with this library; if not, write to the Free Software Foundation, 
Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA or go to
http://www.gnu.org/copyleft/lesser.txt
-------------------------------------------------------------------------*/
#pragma once

#include "wx/wx.h"
#include "wxLua.h"
#include "wxLuaInterpreter.h"
#include "EmmaExtension.h"

// both Emma and wx declare DECLARE_CLASS, so let's undef wx's version here
// to avoid a warning
#undef DECLARE_CLASS

#include "Emma.h"
#include "FusionString.h"
#include "EmmaThread.h"
#include "EmmaNode.h"
#include "EmmaEventHandler.h"

class wxLuaHandler;

namespace Emma {

	class MyApp;

	#ifdef CDK
	/// WxGUI represents a user interface panel composed of WxWidgets.
	/// Create an .xrc file using, for example DialogBlocks to use in the url field of this node.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// WxGUI {
	/// 	field	SFURL		url		""
	/// 	field	SFString	name	""
	/// 	field	SFBoolean	show	true
	/// 	field	MFNode		widgets	[ ]
	/// 	field	SFVec2f		position	-1 -1
	///		field	SFBoolean	floating true
	/// 	eventOut SFDouble	width
	/// 	eventOut SFDouble	height
	///			// from LoadStatusNode
	/// 	eventOut SFEnumeration	loadStatus	// not implemented in V0.1
	/// 	eventOut SFDouble		loadTime
	/// }
	/// @endcode
	///
	/// @param url specifies a .xrc user interface resource file to be loaded and
	/// presented in this panel.
	/// Default value: ""
	/// @param name is the name of the panel, as it appears in the .xrc file.
	/// Default value: ""
	/// @param show specifies whether this panel is visible or not.
	/// Default value: true
	/// @param widgets specifies 0 or more WxWidget objects, each of which names
	/// a widget contained within the loaded resource file.  Any widget objects found
	/// handles action events from its UI fixture in this panel.  See WxWidget.
	/// Default value: [ ]
	/// @param position is desired location of the dialog, in pixels. If floating is true
	/// this is relative to the upper left corner of the display. In this case, positions
	/// less than zero indicate that the window system should select a suitable position. If
	/// floating is false, then non-negative positions place the upper left corner of the
	/// dialog relative to the upper left corner of the Emma window. Negative positions
	/// place the lower right corner of the dialog relative to the lower right corner of the
	/// Emma window. Negative positions are converted to positive offsets using the formula:
	/// -1 - x and -1 - y. In other words, offsets of -1 result in an offset of 0 from the 
	/// right or bottom edge of the window. X and Y offsets can be positive or negative
	/// independently. For instance, an offset of (-5,12) places the right edge of the dialog
	/// 4 pixels from the right edge of the Emma window and places the top edge of the
	/// dialog 12 pixels from the top edge of the Emma window.
	/// Default value:  -1 -1
	/// @param floating is true to make the dialog float on the display (not constrained to
	/// the Emma window) and false to make the Emma window the parent of the dialog.
	/// When floating is false, the dialog moves whenever the Emma window moves. See position
	/// for information on how to position the dialog within the parent window.
	/// Default value:  true
	/// @param width is resultant width of the panel created from the .xrc file
	/// given in screen coordinates.
	/// @param height is resultant height of the panel created from the .xrc file
	/// given in screen coordinates.
	/// @param loadStatus indicates the status of the resource file that is loading.
	/// Possible values are "NONE", "REQUESTED", "FAILED", "ABORTED",
	/// and "LOADED". See LoadStatusNode.
	/// @param loadTime sends the current time whenever the load succeeds.
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// See @ref WxGUI.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// WxGUI represents a user interface panel composed of WxWidgets.
	/// @author Chris Marrin, Murat Aktihanoglu @date 5/24/2005
	#endif // SDK

	class WxGUI : public Node, public EventHandler, public Extension, public Thread, public wxLuaNativeCallback
	{
		friend class MyApp;

	public :
		WxGUI();
		virtual ~WxGUI();

		DECLARE_CLASS(WxGUI, Node);

		// overridden from Thread
		Fusion::ResultType execute();

		// overridden from wxLuaNativeCallback
		virtual void execute(wxEvent* event);
		
		virtual Fusion::ResultType	preInitialize();
		virtual Fusion::ResultType	finalize();

		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value);

		// override from EventHandler
		virtual bool		handleEvent(const Event& event);

		virtual int			filterWxEvent(wxEvent& event);

		virtual Fusion::Value		createMenu();
		virtual void		addMenuEvent(int32_t id);
		virtual Fusion::Value		getGUI()		{ return myGUIVal; }


	protected:
		enum WxGuiEventType { NONE, URL, NAME, SHOW, FLOATING, WIDGETS, POSITION, UNLOAD, TERMINATE };

		bool				_unloadResource();
		bool				_createDialog();
		void				_setEvents();
		void				_updatePosition();
		void				_fieldFired(WxGuiEventType);
		void				_processEvent(WxGuiEventType t);
		bool				_sendEvent(WxGuiEventType t);

	private:

		wxWindow*			myGUIWindow;
		wxMenu*				myGUIMenu;
		Fusion::Value		myGUIVal;
		wxWindow*			myParent;

		// field values
		Fusion::String			myUrl;
		Fusion::String			myName;
		bool						myShow;
		Fusion::Vec2f				myPosition;
		bool						myFloating;
		Fusion::Value				myWx;
		Gate						myGate;
		MyApp*						myApp;
	};

	DECLARE_EVENT_TYPE(WXGUI_EVENT, -1)
	DEFINE_EVENT_TYPE(WXGUI_EVENT)

	class MyApp : public wxApp
	{
	public:
		MyApp(WxGUI* gui);
		~MyApp();

		int FilterEvent(wxEvent& event)		{ return myGUI->filterWxEvent(event); }

		void run()							{ myEventLoop->Run(); }
		void terminate()					{ myEventLoop->Exit(); wxWakeUpMainThread(); }

	private:
		void	onMyEvent(wxCommandEvent &event)
		{
			WxGUI* gui = (WxGUI*) event.GetClientData();
			if (gui) {
				gui->_fieldFired((WxGUI::WxGuiEventType) event.GetExtraLong());
			}
		}

		DECLARE_EVENT_TABLE();

		WxGUI*				myGUI;
		wxLuaInterpreter*	myInterp;
		wxEventLoop*		myEventLoop;
	};


}