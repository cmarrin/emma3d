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

#include "EmmaDeviceSensorNode.h"
#include "EmmaIInstance.h"

using namespace Emma;
using namespace Fusion;

ResultType
DeviceSensorNode::initializeClass()
{
	registerField("enabled",		"SFBoolean",	true);
	registerField("device",			"SFURL",		"");

	return OK;
}

ResultType
DeviceSensorNode::finalizeClass()
{
	return OK;
}

ResultType
DeviceSensorNode::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("enabled", property) == 0) {
	}
	return OK;
}

int32_t
DeviceSensorNode::interestNameToNumber(const String& name) const
{
	// try single characters
	if (name.getLength() == 1) {
		return name[0];
	}
	// try name
	if (myInterestNameToNumMap.getNum() == 0) {
		// use the prototype's map
		DeviceSensorNode* proto = dynamic_cast<DeviceSensorNode*>(getPrototype());
		if (proto != NULL) {
			int32_t i = proto->myInterestNameToNumMap.find(name);
			if (i >= 0) {
				return proto->myInterestNameToNumMap[i];
			}
		}
	}
	else {
		int32_t i = myInterestNameToNumMap.find(name);
		if (i >= 0) {
			return myInterestNameToNumMap[i];
		}
	}

	// try number
	int32_t next = -1;
	int32_t n = name.toInt32(next);
	if (next != name.getLength()) {
		IInstance::log(L_ERROR,"ncore ", "unknown interest value '%s'", name.getString());
		return -1;
	}

	return n;
}

String
DeviceSensorNode::interestNumberToName(int32_t key) const
{
	// see if it is in the name map
	if (myInterestNumToNameMap.getNum() == 0) {
		// use the prototype's map
		DeviceSensorNode* proto = dynamic_cast<DeviceSensorNode*>(getPrototype());
		if (proto != NULL) {
			int32_t i = proto->myInterestNumToNameMap.find(key);
			if (i >= 0) {
				return proto->myInterestNumToNameMap[i];
			}
		}
	}
	else {
		int32_t i = myInterestNumToNameMap.find(key);
		if (i >= 0) {
			return myInterestNumToNameMap[i];
		}
	}
	
	if (key <= 0x10ffff) {
		// if it is in the unicode range, output it
		wchar_t c = (wchar_t) key;
		return String(UString(&c, 1));
	}
	else {
		// output it as a number string
		return key;
	}
}

