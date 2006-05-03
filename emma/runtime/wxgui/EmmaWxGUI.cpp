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

#include "wx/wx.h"
#include "wx/xrc/xmlres.h"
#include "wx/fs_inet.h"
#include "wx/evtloop.h"
#include "wxLuaCallback.h"

// both Emma and wx declare DECLARE_CLASS, so let's undef wx's version here
// to avoid a warning
#undef DECLARE_CLASS

#include "EmmaWxGUI.h"
#include "FusionArgs.h"
#include "EmmaIInstance.h"
#include "EmmaIWindow.h"
#include "EmmaEvent.h"
#include "EmmaSFURL.h"
#include "EmmaWxWidget.h"
#include "FusionEngine.h"

#include "wxLuaLibrary.h"
#include "wxLuaInternals.h"

extern "C" {
	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Emma::WxGUI::newClassObject();
	}
}

using namespace Emma;
using namespace Fusion;

BEGIN_EVENT_TABLE(MyApp, wxApp)
	EVT_COMMAND(-1, WXGUI_EVENT, MyApp::onMyEvent)
END_EVENT_TABLE()


WxGUI::WxGUI():
myParent(NULL),
myGUIWindow(NULL),
myGUIMenu(NULL),
myShow(true),
myFloating(false),
myPosition(0.0f,0.0f),
myApp(NULL)
{
}

WxGUI::~WxGUI()
{
}

ResultType
WxGUI::initializeClass()
{
	// start the GUI thread and wait for it to get started
	start();
	myGate.wait();

	registerField("url", "SFURL");
	registerField("name", "SFString");
	registerField("loadTime", "SFDouble");
	registerField("position", "SFVec2f", Vec2f(-1, -1));
	registerField("width", "SFDouble", -1);
	registerField("height", "SFDouble", -1);
	registerField("show", "SFBoolean", true);
	registerField("widgets", "MFNode");
	registerField("floating", "SFBoolean");
	registerField("action",		"SFValue");

	registerFunction("createMenu", &WxGUI::createMenu);
	registerFunction("addMenuEvent", &WxGUI::addMenuEvent);
	registerFunction("getGUI", &WxGUI::getGUI);

	setProperty("WxWidget", WxWidget::newClassObject());
	return OK;
}

ResultType
WxGUI::finalizeClass()
{
	if (myApp != NULL) {
		myApp->terminate();
	}
	terminate();

	// wxLua leaves some cruft behind
	Args args(getEngine());
	lua_State* L = args.getState();
    lua_pushstring(L, "wxLuaReferences");
    lua_pushnil(L);
    lua_rawset(L, LUA_REGISTRYINDEX);

	return OK;
}

ResultType
WxGUI::preInitialize()
{
	IInstance::getIInstance()->registerEventHandler(SDL_VIDEORESIZEMASK|SDL_VIDEOEXPOSEMASK, this);
	return OK;
}

ResultType
WxGUI::finalize()
{
	IInstance::getIInstance()->unregisterEventHandler(SDL_VIDEORESIZEMASK|SDL_VIDEOEXPOSEMASK, this);

	// unload the xrc file loaded by this instance
	myGate.close();
	if ( _sendEvent(UNLOAD) )
	{
		myGate.wait();
	}

	return OK;
}

bool
WxGUI::handleEvent(const Event& event)
{
	if ( event.getEvent().type == SDL_VIDEORESIZE ||  event.getEvent().type == SDL_VIDEOEXPOSE)
	{
		// if this is a non-floating gui
		if ( !myFloating )
		{
			// Emma window has moved
			_sendEvent(POSITION);
		}
	}
	return true;
}

int
WxGUI::filterWxEvent(wxEvent& event)
{
	wxLuaEvent* le = dynamic_cast<wxLuaEvent*>(&event);
	if (le == NULL)
		return -1;

	if (le->GetEventType() == wxEVT_LUA_ERROR) {
			IInstance::log(L_ERROR,"WxGUI ", String(UString(le->GetString().c_str())));
	}
	else if (le->GetEventType() == wxEVT_LUA_WARNING) {
	}
	else if (le->GetEventType() == wxEVT_LUA_CONSOLE) {
	}
	else if (le->GetEventType() == wxEVT_LUA_CREATION) {
	}
	else if (le->GetEventType() == wxEVT_LUA_SHUTDOWN) {
	}
	else if (le->GetEventType() == wxEVT_LUA_DEBUG_HOOK) {
	}
	return 1;
}

// this is called on emma's render thread
ResultType
WxGUI::endFieldFiring(const char* property, const Fusion::Value& value)
{
	WxGuiEventType	t = NONE;

	// first deal with the emma node access issues here, then jump to the other thread
	// cache all the values needed by the wxgui thread in local member variables
	if (strcmp(property, "url") == 0) {
		Value field;
		getProperty(property, field);

		// set the filebase if not already set

		SFURL* sfurl = dynamic_cast<SFURL*>(field.getObject());
		Value val = value;

		assert(sfurl != NULL);
		if (sfurl != NULL) {
			// set the value so it will resolve the filename
			sfurl->setValue(value);
			sfurl->getValue(val);
		}

		t = URL;
		myUrl = val.getString();
	}
	else if (strcmp(property, "name") == 0) {
		t = NAME;
		myName = value.getString();
	}
	else if (strcmp(property, "position") == 0) {
		t = POSITION;
		value.getValue(myPosition);
	}
	else if (strcmp(property, "show") == 0) {
		t = SHOW;
		myShow = value.getBoolean();
	}
	else if (strcmp(property, "widgets") == 0) {
		t = WIDGETS;
	}
	else if (strcmp(property, "floating") == 0) {
		t = FLOATING;
		myFloating = value.getBoolean();
	}
	else {
		// width, height and other fields might be firing here, do not assert
		//assert(false);
	}

	if ( NONE != t )
	{
		// send event over to the GUI thread
		ResultType ret = getEngine()->getProperty("wx", myWx);
		assert(Fusion::OK == ret);

		myGate.close();
		_sendEvent(t);
		myGate.wait();

	}

	return OK;
}

// this will be called on the wxgui's own thread
void
WxGUI::_fieldFired(WxGuiEventType t)
{
	switch( t )
	{
	case URL:
	case NAME:
		//if (args->isEqual("url", -2)) {
		_createDialog();
		break;
	case POSITION:
		_updatePosition();
		break;
	case SHOW:
		{
			if (myGUIWindow != NULL) {
				myGUIWindow->Show(myShow);
			}
			else if (myGUIMenu != NULL && myShow ) {
				// popup the menu
				Value val;
				int id = XRCID("ID_MENUITEM1");
				wxMenuItem* item = myGUIMenu->FindItem(id);
				wxFrame frame((wxFrame *)NULL, wxID_ANY, L"");

				wxPoint parentPos(0,0);
				if (myParent != NULL) {
					parentPos = myParent->GetPosition();
				}
				frame.Move(parentPos);
				frame.Raise();
				frame.PopupMenu(myGUIMenu, myPosition[0], myPosition[1]);

				// generate dummy events for the mouse buttons
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONUP;
				e.button.button = SDL_BUTTON_LEFT;
				e.button.state = SDL_RELEASED;
				e.button.which = 0;
				e.button.x = 0;
				e.button.y = 0;
				IInstance::getIInstance()->processEvent(e);
				e.button.button = SDL_BUTTON_MIDDLE;
				IInstance::getIInstance()->processEvent(e);
				e.button.button = SDL_BUTTON_RIGHT;
				IInstance::getIInstance()->processEvent(e);
			}
		}
		break;
	case WIDGETS:
		_setEvents();
		break;
	case FLOATING:
		break;
	case UNLOAD:
		_unloadResource();
	}

	myGate.open();
}

extern int s_wxWindow;
extern int s_wxEvent;

bool
WxGUI::_unloadResource()
{
	if (myUrl.isEmpty() || myName.isEmpty()) {
		return false;
	}

	Value res;
	myWx.callProperty("wxXmlResourceGetDefault", res);

	Value ret;
	Args args(getEngine());
	args.push(res);
	args.push(Value(myUrl));
	res.callProperty("Unload", ret, args, 2);
	if (!ret.getBoolean()) {
		IInstance::log(L_ERROR,"WxGUI ", "Could not unload .xrc file '%s'", myUrl.getString() );
		return false;
	}
	return true;
}

bool
WxGUI::_createDialog()
{
	if (myUrl.isEmpty() || myName.isEmpty()) {
		return false;
	}

	assert(NULL == myGUIWindow);
	assert(NULL == myGUIMenu);

	Value res;
	myWx.callProperty("wxXmlResourceGetDefault", res);

	Value ret;
	res.callProperty("InitAllHandlers", ret, res);

	Args args(getEngine());

	args.push(res);
	args.push(Value(myUrl));
	res.callProperty("Load", ret, args, 2);
	if (!ret.getBoolean()) {
		IInstance::log(L_ERROR,"WxGUI ", "Could not load .xrc file '%s'", myUrl.getString() );
		myGUIWindow = NULL;
		myGUIMenu = NULL;
		return false;
	}

	// set the Emma window as the parent window of this dialog
	if (IInstance::getIInstance()->getIWindow() && !myFloating)
	{
		// get the window handle
		void * w = IInstance::getIInstance()->getIWindow()->getHandle();
		assert(w);
		// create a dummy window object with this handle
		myParent = new wxWindow();

		// set the handle
		myParent->SetHWND((WXHWND)w);
	}
	else
	{
		myParent = NULL;
	}

	Value parentVal;

	if (myParent != NULL) {
		pushuserdatatype(args.getState(), s_wxWindow, myParent);
		args.get(-1, parentVal);
		args.pop();
	}
	else {
		myWx.getProperty("wxNull", parentVal);
	}

	// try loading any resource we know about
	myGUIWindow = NULL;
	myGUIMenu = NULL;

	args.push(res);
	args.push(parentVal);
	args.push(Value(myName));
	res.callProperty("LoadDialog", myGUIVal, args, 3);
	if (myGUIVal.isUserData()) {
		myGUIWindow = static_cast<wxWindow*>(*((void**) myGUIVal.getUserData()));
	}
	else {
		args.push(res);
		args.push(Value(myName));
		res.callProperty("LoadMenu", myGUIVal, args, 2);
		if (myGUIVal.isUserData()) {
			myGUIMenu = static_cast<wxMenu*>(*((void**) myGUIVal.getUserData()));
		}
	}

	if (myGUIWindow == NULL && myGUIMenu == NULL) {
		return false;
	}

	if (myGUIWindow != NULL) {
		_updatePosition();

		if (myGUIWindow != NULL) {
			myGUIWindow->Show(myShow);
		}
	}

	_setEvents();

	if (myGUIWindow != NULL) {
		// set the window width and height
		wxSize size = myGUIWindow->GetClientSize();

		setProperty("width", Value(size.GetWidth()));
		setProperty("height", Value(size.GetHeight()));
	}
	else {
		setProperty("width", Value(-1));
		setProperty("height", Value(-1));
	}

	getEngine()->getProperty("eventTime", ret);

	setProperty("loadTime", ret);

	return true;
}

void
WxGUI::_setEvents()
{
	// The widgets value is a MFNode containing
	// a list of WxWidget objects. Each object
	// has a name property which should match the
	// id of a widget in the GUI. If so, we hook up
	// events for this widget.
	Value widgets;
	getProperty("widgets", widgets);
	uint32_t len = widgets.getNum();
	Value elt;

	for (uint32_t i = 0; i < len; ++i) {
		widgets.getProperty(i, elt);
		WxWidget* widget = dynamic_cast<WxWidget*>(elt.getObject());
		if (widget != NULL) {
			widget->setEvents(myGUIVal, myGUIMenu != NULL);
		}
	}
}

void
WxGUI::_updatePosition()
{
	Value ret;
	if ( myGUIWindow != NULL)
	{
		Vec2f v = myPosition;
		if (myParent != NULL && !myFloating) {

			wxPoint wp = myParent->GetPosition();
			wxSize ws = myParent->GetSize();
			wxSize ds = myGUIWindow->GetSize();

			if (v[0] >= 0) {
				v[0] += wp.x;
			}
			else {
				v[0] = wp.x + ws.GetWidth() + v[0] + 1 - ds.GetWidth();
			}
			if (v[1] >= 0) {
				v[1] += wp.y;
			}
			else {
				v[1] = wp.y + ws.GetHeight() + v[1] + 1 - ds.GetHeight();
			}
		}
		myGUIWindow->Move(v[0], v[1]);
	}
}

Value
WxGUI::createMenu()
{
	// toss any old values
	myGUIVal.setValue();
	myGUIWindow = NULL;
	myGUIMenu = NULL;
	//if (myParent != NULL) {
	//	delete myParent;
	//	myParent = NULL;
	//}

	// create an empty menu
	Value wx;
	getEngine()->getProperty("wx", wx);
	wx.callProperty("wxMenu", myGUIVal);
	if (myGUIVal.isUserData()) {
		myGUIMenu = static_cast<wxMenu*>(*((void**) myGUIVal.getUserData()));
	}

	// get the parent if we're not
	Value floating;
	getProperty("floating", floating);
	if (IInstance::getIInstance()->getIWindow() && !floating.getBoolean())
	{
		// get the window handle
		void * w = IInstance::getIInstance()->getIWindow()->getHandle();
		assert(w);
		// create a dummy window object with this handle
		myParent = new wxWindow();

		// set the handle
		myParent->SetHWND((WXHWND)w);
	}

	return myGUIVal;
}

void
WxGUI::addMenuEvent(int32_t id)
{
	// set the handler function
	if (myGUIMenu == NULL) {
		return;
	}

	Args args(getEngine());
	ConnectEvent(args.getState(), wxDynamicCast(*(void**) myGUIVal.getUserData(), wxEvtHandler),
														this, wxEVT_COMMAND_MENU_SELECTED, id);
}

void
WxGUI::execute(wxEvent* event)
{
	// for now just handle menu events
	if (event->GetEventType() == wxEVT_COMMAND_MENU_SELECTED) {
		IInstance::getIInstance()->addDeferredEvent(this, "action", Value(event->GetId()));
	}
}

bool
WxGUI::_sendEvent(WxGuiEventType t)
{
	WxGUI* proto = dynamic_cast<WxGUI*>(getPrototype());
	if (proto == NULL || proto->myApp == NULL)
		return false;

    wxCommandEvent event(WXGUI_EVENT, -1);
	event.SetExtraLong((long) t);
	event.SetClientData(this);
	proto->myApp->AddPendingEvent(event);
	wxWakeUpMainThread();
	return true;
}

Fusion::ResultType WxGUI::execute()
{
	// create a wxApp to be the main loop
	myApp = new MyApp(this);

	// The main thread is waiting for us. This allows us to access Lua. Now we will
	// tell the main thread to continue and we can't touch Lua from now on.
	myGate.open();

	try {
		// Start the message loop.
		myApp->run();
	}
	catch ( ... )
	{
		IInstance::log(L_ERROR,"WxGUI ", "Exception while running : WxGUI disabled" );
	}

	if ( myApp ) {
		delete myApp;
		myApp = NULL;
	}
	return Fusion::OK;
}

MyApp::MyApp(WxGUI* gui) : myGUI(gui)
{
#ifdef _WIN32
    wxSetInstance(GetModuleHandle(NULL));
#endif

	int argc = 0;
	wxEntryStart(argc, (char**) NULL);

	myEventLoop = new wxEventLoop();

	Args args(myGUI->getEngine());
	myInterp = new wxLuaInterpreter(args.getState(), NULL);
	myInterp->SetEventHandler(this);

	wxLog::SetActiveTarget(NULL);
	wxLog::EnableLogging(false);
	wxLog::DontCreateOnDemand();
	wxFileSystem::AddHandler(new wxInternetFSHandler);
}

MyApp::~MyApp()
{
	OnExit();

	// toss everything
	if (myInterp) {
		delete myInterp;
		myInterp = NULL;
	}

	if (myEventLoop) {
		delete myEventLoop;
		myEventLoop = NULL;
	}
}

