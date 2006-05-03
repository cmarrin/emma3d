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
#include "wxLuaCallback.h"

// both Emma and wx declare DECLARE_CLASS, so let's undef wx's version here
// to avoid a warning
#undef DECLARE_CLASS

#include "EmmaWxWidget.h"
#include "FusionDataStream.h"
#include "FusionEngine.h"
#include "EmmaIInstance.h"

using namespace Emma;
using namespace Fusion;

WxWidget::WxWidget() : myDefaultEventType(wxEVT_NULL)
{
}

WxWidget::~WxWidget()
{
}

ResultType
WxWidget::initializeClass()
{
	//		field    SFString			name			""
	//
	//		eventOut SFValue			action
	registerField("name",		"SFString");
	registerField("action",		"SFValue");
	registerField("isWidgetSet","SFBoolean");

	registerFunction("getWidget", &WxWidget::getWidget);

	return OK;
}

ResultType
WxWidget::finalizeClass()
{
	return OK;
}

ResultType
WxWidget::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("interval", property) == 0) {
	}
	return OK;
}

void
WxWidget::setEvents(const Value& gui, bool isMenu)
{
	if (gui.isNil())
		return;

	Value name;
	getProperty("name", name);
	if (name.getString().isEmpty())
		return;

	name.setValue(name.getString());

	int32_t id = wxXmlResource::GetXRCID(UString(name.getString()).getString());
	Value widget;

	Args args(getEngine());

	if (isMenu) {
		// find the widget using the menu
		args.push(gui);
		args.push(Value(id));
		gui.callProperty("FindItemById", widget, args, 2);
	}
	else {
		Value wx;
		getEngine()->getProperty("wx", wx);
		wx.callProperty("wxFindWindowByName", widget, name);
	}

	setWidget(widget);

	if (widget.isUserData()) {
		// connect the default event
		Value ret;
		if (myDefaultEventType != wxEVT_NULL) {
			ConnectEvent(args.getState(), wxDynamicCast(*(void**) gui.getUserData(), wxEvtHandler), this, myDefaultEventType, id);
		}
	}
}

int
WxWidget::getDefaultEventType(const Value& val) const
{
	if (!val.isUserData())
		return (int) wxEVT_NULL;

	wxObject* obj = wxDynamicCast(*(void**) val.getUserData(), wxObject);

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxSlider")))
		return (int) wxEVT_COMMAND_SLIDER_UPDATED;

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxCheckBox")))
		return (int) wxEVT_COMMAND_CHECKBOX_CLICKED;

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxButton")))
		return (int) wxEVT_COMMAND_BUTTON_CLICKED;

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxTextCtrl")))
		return (int) wxEVT_NULL;

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxMenuItem")))
		return (int) wxEVT_COMMAND_MENU_SELECTED;

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxChoice")))
		return (int) wxEVT_COMMAND_CHOICE_SELECTED;

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxRadioBox")))
		return (int) wxEVT_COMMAND_RADIOBOX_SELECTED;

	return (int) wxEVT_NULL;
}

void
WxWidget::setWidget(const Value& win)
{
	// check for all supported types
	if (win.getUserData() == NULL)
		return;

	wxObject* obj = wxDynamicCast(*(void**) win.getUserData(), wxObject);

	bool isWidgetSet = false;

	Args args(getEngine());

	if (obj->IsKindOf(wxClassInfo::FindClass(L"wxSlider"))) {
		args.push(win);
		args.push(Value("wxSlider"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxCheckBox"))) {
		args.push(win);
		args.push(Value("wxCheckBox"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxButton"))) {
		args.push(win);
		args.push(Value("wxButton"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxTextCtrl"))) {
		args.push(win);
		args.push(Value("wxTextCtrl"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxMenuItem"))) {
		args.push(win);
		args.push(Value("wxMenuItem"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxChoice"))) {
		args.push(win);
		args.push(Value("wxChoice"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxGauge95"))) {
		args.push(win);
		args.push(Value("wxGauge"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}
	else if (obj->IsKindOf(wxClassInfo::FindClass(L"wxRadioBox"))) {
		args.push(win);
		args.push(Value("wxRadioBox"));
		win.callProperty("DynamicCast", myWidget, args, 2);
		if (!myWidget.isNil()) {
			isWidgetSet = true;
		}
	}

	myDefaultEventType = isWidgetSet ? getDefaultEventType(myWidget) : wxEVT_NULL;
	IInstance::getIInstance()->addDeferredEvent(this, "isWidgetSet", Value(isWidgetSet));
}

void
WxWidget::execute(wxEvent* event)
{
	// for now just handle the default event
	if (event->GetEventType() == myDefaultEventType) {
		IInstance::getIInstance()->addDeferredEvent(this, "action", Value(event));
	}
}


