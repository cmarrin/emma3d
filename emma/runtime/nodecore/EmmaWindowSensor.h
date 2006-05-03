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
#include "EmmaDeviceSensorNode.h"

namespace Emma {
	
	#ifdef CDK
	/// WindowSensor listens for window related system events.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// WindowSensor {
	/// 		// from DeviceSensorNode
	/// 	field		SFBoolean	enabled				true
	///		field		SFURL		device				""
	///
	///		eventOut	SFBoolean	isInside
	///		eventOut	SFBoolean	hasInputFocus
	///		eventOut	SFBoolean	isIconified
	///		eventOut	SFVec2f		size
	/// }
	/// @endcode
	///
	/// @param enabled controls whether this node will emit any events.
	/// Default value: true
	/// @param device is a string identifying the device this sensor is listening to.
	/// Default value: ""
	/// @param isInside fires true when the pointing device enters the window and
	///	false when it leaves the window.
	/// @param hasInputFocus fires true when this window gains input focus and
	///	false when it loses focus.
	/// @param isIconified fires true when the window is iconified and false when it is
	/// uniconified.
	/// @param size fires with the current x,y size of the window in pixels whenever the
	/// window size changes.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	///	...
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// WindowSensor listens for window related system events.
	/// @remarks Base class DeviceSensorNode
	/// @author Chris Marrin @date 8/30/2005
	#endif // SDK

	class WindowSensor : public DeviceSensorNode {
	public:
		WindowSensor() : myIconifiedState(-1)	{ }
		virtual ~WindowSensor()					{ }

		DECLARE_CLASS(WindowSensor, DeviceSensorNode);
		
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value);
		virtual bool		handleEvent(const Event& event);

	protected:
		// this starts out -1 meaning we don't know. When the first active event
		// comes in, we fire it and set it to 0 (iconified) or 1 (not iconified).
		int					myIconifiedState;
	private:
	};
}