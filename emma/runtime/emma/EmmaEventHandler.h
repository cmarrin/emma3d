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

namespace Emma {

// -----------------------------------
//
// Types/classes defined in this file:
// 
// -----------------------------------

//////////////////////////////////////////////////////////////////////////////
//
//  Class: EventHandler
//
///  Base class for event handlers. These get installed into the main
///  event loop in Instance
//
//////////////////////////////////////////////////////////////////////////////

class EventHandler {
public:
	EventHandler() : myIsEnabled(true) { }
	virtual ~EventHandler() { }

	/// Callback function that is implemented by the callee
	/// @param event specifies the time of the event.
	/// Event time will be the same for events occurring in the same render phase
	/// For example, PREUPDATE, POSTUPDATE, PRERENDER and POSTRENDER event callbacks
	/// will all pass the same event time for the same frame.
	/// Returning stop Emma from calling the rest of the handlers for this event
	/// If you return true, Emma will keep on calling rest of the handlers for this event
	virtual bool		handleEvent(const Event& event) = 0;

	void setEnabled(bool b)	{ myIsEnabled = b; }
	bool isEnabled()		{ return myIsEnabled; }

private:
	bool		myIsEnabled;
};

}
