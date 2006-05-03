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
#include "EmmaChildNode.h"
#include "EmmaEventHandler.h"
#include "FusionOrderedArray.h"

namespace Emma {
	
	#ifdef CDK
	/// DeviceSensorNode is the base class for all sensors which
	/// listen to physical devices. These can be built-in (like
	/// keyboard and mouse) or plugged in, like space-balls.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// DeviceSensorNode {
	/// 	field	SFBoolean	enabled			true
	///		field	SFURL		device			""
	/// }
	/// @endcode
	///
	/// @param enabled controls whether this node will emit any events.
	/// Default value: true
	/// @param device is a string identifying the device this sensor is listening to.
	/// Default value: ""
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	///	...
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// DeviceSensorNode is the base class for all sensors which
	/// listen to physical devices. These can be built-in (like
	/// keyboard and mouse) or plugged in, like space-balls.
	/// @remarks Base class ChildNode
	/// @author Chris Marrin @date 8/30/2005
	#endif // SDK

	class DeviceSensorNode : public ChildNode, public EventHandler {
	public:
		DeviceSensorNode()			{ }
		virtual ~DeviceSensorNode()	{ }

		DECLARE_CLASS(DeviceSensorNode, ChildNode);
		
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		// override from EventHandler
		virtual bool		handleEvent(const Event& event)		{ return true; }

	protected:
		void				clearInterestMaps()
		{
			myInterestNameToNumMap.clear();
			myInterestNumToNameMap.clear();
		}

		void				addInterestMap(const Fusion::String& name, int32_t num)
		{
			myInterestNameToNumMap.insert(name, num);
			myInterestNumToNameMap.insert(num, name);
		}

		int32_t				interestNameToNumber(const Fusion::String& name) const;
		Fusion::String			interestNumberToName(int32_t n) const;

	private:
		Fusion::OrderedArray<Fusion::String, int32_t>	myInterestNameToNumMap;
		Fusion::OrderedArray<int32_t, Fusion::String>	myInterestNumToNameMap;
	};
}