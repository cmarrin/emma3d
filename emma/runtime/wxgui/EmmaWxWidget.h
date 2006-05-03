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

#include "Emma.h"
#include "EmmaNode.h"

namespace Emma {
	
	#ifdef CDK
	/// WxWidget represents a widget in the dialog of the parent WxGUI node
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// WxWidget {
	/// 	field		SFString	name			""
	/// 	eventOut	SFValue		action
	/// 	eventOut	SFBoolean	isWidgetSet
	/// }
	/// @endcode
	///
	/// @param name is the name of the widget, as it appears in the .xrc file.
	/// Default value: ""
	/// @param action emits a value when the widget fires its default event.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	///	...
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// WxWidget represents a widget in the dialog of the parent WxGUI node
	/// @remarks Base class Node
	/// @author Chris Marrin @date 8/16/2005
	#endif // SDK

	class WxWidget : public Node, public wxLuaNativeCallback {
	public:
		WxWidget();
		virtual ~WxWidget();

		DECLARE_CLASS(WxWidget, Node);

		// overridden from wxLuaNativeCallback
		virtual void execute(wxEvent* event);
		
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		void			setEvents(const Fusion::Value& gui, bool isMenu);

		// Lua callable functions
		Fusion::Value			getWidget() const				{ return myWidget; }

	protected:
		int				getDefaultEventType(const Fusion::Value& val) const;

	private:
		void			setWidget(const Fusion::Value& win);

		Fusion::Value	myWidget;
		wxEventType		myDefaultEventType;
	};
}