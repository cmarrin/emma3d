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

#include "EmmaSFValue.h"
#include "FusionValue.h"

using namespace Emma;
using namespace Fusion;

ResultType
SFValue::toString(UTF8String& s) const
{
	s = valueOf().getUTF8String();
	return OK;
}

ResultType
SFValue::initializeClass()
{
	return OK;
}

ResultType
SFValue::finalizeClass()
{
	return OK;
}

ResultType
SFValue::initialize()
{
	Args args(getEngine());

	if (args.getNum() >= 2) {
		Value val;
		args.get(2, val);
		setValue(val);
	}

	return OK;
}

int
SFValue::setIndex(lua_State* l)
{
	// stack:self,prop,value
	Args args(l);
	Value val;
	args.get(-1, val);

	if (args.isString(-2)) {
		const char* prop = args.getString(-2);
		valueOf().setProperty(prop, val);
	}
	else {
		int32_t i = (int32_t) args.getDouble(-2);
		valueOf().setProperty(i, val);
	}
	
	args.pop(3);
	return 0;
}

int
SFValue::getIndex(lua_State* l)
{
	// stack:self,prop
	Args args(l);

	// first see if this is a property of the SFValue object
	// but before we can do that we need to get the prop off
	// the stack
	Id id;
	if (args.isString(-1)) {
		id.setValue(args.getString(-1));
	}
	else {
		id.setValue((int32_t) args.getDouble(-1));
	}

	int ret = Object::getIndex(l);
	if (ret != 0) {
		return ret;
	}

	// not a property of the field, try the contained value
	Value val;
	valueOf().getProperty(id, val);
	args.push(val);
	return 1;
}

ResultType
SFValue::getValue(Value& s, HintType hint) const
{
	switch(hint) {
		case HINT_STRING:	s = valueOf().getUTF8String(); break;
		case HINT_NUMBER:	s = valueOf().getDouble(); break;
		case HINT_BOOLEAN:	s = valueOf().getBoolean(); break;
		case HINT_VEC2F:
			{
				Vec2f v;
				valueOf().getValue(v);
				s = Value(v);
				break;
			}
		case HINT_VEC3F:
			{
				Vec3f v;
				valueOf().getValue(v);
				s = Value(v);
				break;
			}
		case HINT_VEC4F:
			{
				Vec4f v;
				valueOf().getValue(v);
				s = Value(v);
				break;
			}
		case HINT_ROTATION:
			{
				Rotation v;
				valueOf().getValue(v);
				s = Value(v);
				break;
			}
		case HINT_COLOR3F:
			{
				Color3f v;
				valueOf().getValue(v);
				s = Value(v);
				break;
			}
		case HINT_COLOR4F:
			{
				Color4f v;
				valueOf().getValue(v);
				s = Value(v);
				break;
			}
		default:
			s = valueOf();
			break;
	}
	return OK;
}

ResultType
SFValue::setValue(const Fusion::Value& val)
{
	// the value is stored in the object in a property called "__value"
	Args args(getEngine());
	args.push(this);						// self
	args.pushfenv(-1);						// self,t
	args.push(val);							// self,t,val
	args.setProperty("__value", -2, true);	// self,t
	args.pop(2);
	return OK;
}

Value
SFValue::valueOf() const
{
	// the value is stored in the object in a property called "__value"
	Args args(getEngine());
	args.push(this);						// self
	args.pushfenv(-1);						// self,t
	args.pushProperty("__value", -1, true);	//self,t,val
	Value val = args[-1];
	args.pop(3);
	return val;
}

