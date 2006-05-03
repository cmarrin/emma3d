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
	/// ValueSensor listens for changes in value of the target
	/// device (mouse motion by default).
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// ValueSensor {
	/// 		// from DeviceSensorNode
	/// 	field		SFBoolean	enabled			true
	/// 	field		SFURL		device			""
	/// 	field		MFString	valueOfInterest	[ ]
	///
	/// 	eventOut	MFFloat		value
	/// }
	/// @endcode
	///
	/// @param enabled specifies whether this node will emit any events.
	/// Default value: true
	/// @param device provides a string identifying the device this sensor is listening to.
	/// Default value: ""
	/// @param valueOfInterest specifies a list of one or more values from the selected
	/// device that will cause the value eventOut to fire. If more than one value
	/// is given this node will fire when any of those values change. The value
	/// event will contain an array containing the most recent value for each element specified in the 
	/// valueOfInterest array, in the order given. Each element of this array must be a 
	/// single recognized value enumerant, such as "MOUSEX" or "JOYSTICKY".
	/// Default value: [ ]
	/// @param value emits an array of floating point values. Each element is the most recent
	/// value received from the valuator specified in the valueOfInterest array.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	///	...
	/// </p>
	/// <p>
	/// The valuator string constants defined by default include:
	/// <p><table border="0">
	/// <tr><td>"MOUSEX"</td><td>Mouse X location</td></tr>
	/// <tr><td>"MOUSEY"</td><td>Mouse Y location</td></tr>
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// ValueSensor listens for changes in value of the target
	/// device (mouse motion by default).
	/// @remarks Base class DeviceSensorNode
	/// @author Chris Marrin @date 8/30/2005
	#endif // SDK

	class ValueSensor : public DeviceSensorNode {
	public:
		ValueSensor() : myIsValueSet(false)		{ }
		virtual ~ValueSensor()					{ }

		DECLARE_CLASS(ValueSensor, DeviceSensorNode);
		
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value);
		virtual bool		handleEvent(const Event& event);

	protected:
	private:
		Fusion::Vector<int32_t>				myValueList;
		bool								myIsValueSet;
	};
}