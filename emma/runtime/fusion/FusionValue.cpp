/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)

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

#include <cstdarg>

#include "FusionValue.h"
#include "FusionEngine.h"
#include "FusionObject.h"
#include "FusionArgs.h"

extern "C" {
	#include "lua.h"
	#include "lauxlib.h"
}

using namespace Fusion;

int32_t
Id::getInt() const
{
	if (myIsInt) {
		return myValue.i;
	}
	return (int32_t) String(myValue.s);
}


Id
Value::getId() const
{
	switch(myType) {
		case T_ID_S:
		case T_UTF8STRING:
			return Id(myValue.us);
		case T_BOOLEAN:
		case T_ID_I:
		case T_INT32:
			return Id(myValue.i);
		case T_INT64:
			return Id((int32_t) myValue.i64);
		case T_NUMBER:
			return Id((int32_t) myValue.d);
		case T_OBJECT:
			{
				// convert to a number or string
				Value val;
				if (myValue.obj->getValue(val, HINT_STRING) == OK && val.isString()) {
					return Id(val.getString());
				}
				if (myValue.obj->getValue(val, HINT_NUMBER) == OK && (val.isInt32() || val.isNumber())) {
					return Id(val.getInt32());
				}

				return Id();
			}
	}

	return Id();
}

bool
Value::getBoolean() const
{
	switch(myType) {
	case T_ID_S:
	case T_UTF8STRING:
		return !strcmp(myValue.us,"true");
	case T_NUMBER:
		return myValue.d != 0;
	case T_BOOLEAN:
	case T_INT32:
	case T_ID_I:
		return myValue.i != 0;
	case T_INT64:
		return myValue.i64 != 0;
	case T_OBJECT:
		{
			Value v;
			myValue.obj->getValue(v, HINT_BOOLEAN);
			if (!v.isBoolean())
				return false;
			return v.getBoolean();
		}
	}
	return false;
}

double
Value::getNumber() const
{
	switch(myType) {
	case T_ID_S:
	case T_UTF8STRING:
		return (double) String(myValue.us);
	case T_NUMBER:
		return myValue.d;
	case T_BOOLEAN:
	case T_INT32:
	case T_ID_I:
		return (double) myValue.i;
	case T_INT64:
		return (double) myValue.i64;
	case T_OBJECT:
		{
			if (myValue.obj->isNumber())
				return myValue.obj->getNumber();
			Value v;
			myValue.obj->getValue(v, HINT_NUMBER);
			if (!v.isNumber())
				return M_NAN;
			return v.getNumber();
		}
	}
	return M_NAN;
}

int32_t
Value::getInt32() const
{
	switch(myType) {
	case T_ID_S:
	case T_UTF8STRING:
		return (int32_t) String(myValue.us);
	case T_NUMBER:
		return (int32_t) myValue.d;
	case T_BOOLEAN:
	case T_INT32:
	case T_ID_I:
		return myValue.i;
	case T_OBJECT:
		{
			if (myValue.obj->isNumber())
				return (int32_t) myValue.obj->getNumber();
			Value v;
			myValue.obj->getValue(v, HINT_NUMBER);
			if (v.isObject())
				return -1;
			return (int32_t) v.getNumber();
		}
	}
	return -1;
}

int64_t
Value::getInt64() const
{
	switch(myType) {
	case T_ID_S:
	case T_UTF8STRING:
		return (int64_t) (double) String(myValue.us);
	case T_NUMBER:
		return (int64_t) myValue.d;
	case T_BOOLEAN:
	case T_INT32:
	case T_ID_I:
		return (int64_t) myValue.i;
	case T_INT64:
		return myValue.i64;
	case T_OBJECT:
		{
			if (myValue.obj->isNumber())
				return (int64_t) myValue.obj->getNumber();
			Value v;
			myValue.obj->getValue(v, HINT_NUMBER);
			if (v.isObject())
				return -1;
			return (int64_t) v.getNumber();
		}
	}
	return -1;
}

bool
Value::getString(String& s) const
{
	switch(myType) {
	case T_ID_S:
	case T_UTF8STRING:
		s = myValue.us;
		return true;
	case T_NUMBER:
		s = String(myValue.d);
		return true;
	case T_BOOLEAN:
		s = (myValue.i == 0) ? "false" : "true";
		return true;
	case T_INT32:
	case T_ID_I:
		s = String(myValue.i);
		return true;
	case T_INT64:
		s = String((double) myValue.i64);
		return true;
	case T_VEC2F:
	case T_VEC3F:
	case T_VEC4F:
	case T_ROTATION:
	case T_COLOR3F:
	case T_COLOR4F:
		{
			s += myValue.vec[0];
			s += " ";
			s += myValue.vec[1];
			if (myType != T_VEC2F) {
				s += " ";
				s += myValue.vec[2];
				if (myType != T_VEC3F && myType != T_COLOR3F) {
					s += " ";
					s += myValue.vec[3];
				}
			}
			return true;
		}
	case T_MATRIX:
			s = myValue.mat->toString();
			return true;
	case T_OBJECT:
		{
			Value v;
			myValue.obj->getValue(v, HINT_STRING);
			if (!v.isString())
				return false;
			s = v.getString();
			return true;
		}
	case T_TABLE:
	case T_FUNCTION:
	case T_USERDATA:
		{
			Args args(myState);
			args.pushProperty("tostring");
			args.pushRef(myValue.i);
			args.call(1, 1);
			s = args[-1].getString();
			args.pop();
			return true;
		}
	}
	return false;
}

String
Value::getString() const
{
	String s;
	return getString(s) ? s : String();
}

void
Value::getString(const char*& s)
{
	if (myType != T_UTF8STRING && myType != T_ID_S) {
		setValue(getString());
	}
	s = myValue.us;
}

Object*
Value::getObject() const
{
	switch(myType) {
	case T_INT64:
	case T_INT32:
	case T_ID_I:
	case T_BOOLEAN:
	case T_NUMBER:
	case T_UTF8STRING:
	case T_ID_S:
		return NULL;
	case T_VEC2F:
	case T_VEC3F:
	case T_VEC4F:
	case T_ROTATION:
	case T_COLOR3F:
	case T_COLOR4F:
	case T_MATRIX:
		assert(0);
		return NULL;
	case T_OBJECT:
		return myValue.obj;
	default:
		return NULL;
	}
}

void*
Value::getUserData() const
{
	if (myType == T_LIGHTUSERDATA)
		return myValue.ptr;
	if (myType == T_USERDATA) {
		if (myValue.i == 0)
			return NULL;
		Args args(myState);
		args.pushRef(myValue.i);
		Value v;
		void* p = args.getUserData(-1);
		args.pop();
		return p;
	}
	return NULL;
}

void
Value::setValue(Args& args, int32_t i)
{
	_clearValue();
	myState = args.getState();

	// put the object at the passed stack index into this value
	int t = lua_type(myState, i);
	switch(t) {
		case LUA_TTHREAD:
		case LUA_TNONE:
		case LUA_TNIL:
			setValue();
			break;
		case LUA_TUSERDATA:
			// This could be one of our objects or some other userdata
			if (Object::isObject(args, i)) {
				setValue(args.getObject(i));
			}
			else {
				lua_pushvalue(myState, i);
				myValue.i = luaL_ref(myState, LUA_REGISTRYINDEX);
				myType = T_USERDATA;
			}
			break;
		case LUA_TTABLE:
			{
				lua_pushvalue(myState, i);
				myValue.i = luaL_ref(myState, LUA_REGISTRYINDEX);
				myType = T_TABLE;
				break;
			}
		case LUA_TFUNCTION:
			{
				lua_pushvalue(myState, i);
				myValue.i = luaL_ref(myState, LUA_REGISTRYINDEX);
				myType = T_FUNCTION;
				break;
			}
		case LUA_TNUMBER:			setValue(lua_tonumber(myState, i));			break;
		case LUA_TBOOLEAN:			setValue(lua_toboolean(myState, i) != 0);	break;
		case LUA_TSTRING:			setValue(lua_tostring(myState, i));			break;
		case LUA_TLIGHTUSERDATA:	setValue(lua_touserdata(myState, i));		break;
	}
}

int32_t
Value::_copyTable(int32_t t)
{
	if (t == 0)
		return 0;
	Args args(myState);
	args.pushRef(t);
	return args.ref();
}

void
Value::_clearTable(int32_t t)
{
	if (t == 0)
		return;
	Args args(myState);
	args.unref(t);
}

uint32_t
Value::_getTableSize(int32_t t) const
{
	uint32_t n = 0;
	Args args(myState);
	args.pushRef(t);
	n = args.getTableSize(-1);
	args.pop(1);
	return n;
}

void
Value::_getTableProperty(int32_t t, const Id& id, Value& val) const
{
	if (t == 0)
		return;
	Args args(myState);
	args.pushRef(t);
	if (id.isString()) {
		args.pushProperty(id.getBuffer(), -1);
	}
	else {
		args.pushProperty(id.getInt()+1, -1);
	}
	args.get(-1, val);
	args.pop(2);
}
void
Value::_setTableProperty(int32_t t, const Id& id, const Value& val)
{
	if (t == 0)
		return;
	Args args(myState);
	args.pushRef(t);
	args.push(val);
	if (id.isString()) {
		args.setProperty(id.getBuffer(), -2);
	}
	else {
		args.setProperty(id.getInt()+1, -2);
	}
	args.pop();
}

void
Value::_parseString(const char* str, Value& val)
{
	Engine* engine = dynamic_cast<Engine*>(IEngine::getIEngine());
	if (engine == NULL)
		return;

	Args args(engine);
	args.parseString(str);
	val = args[-1];
	args.pop();
}

Value
Value::_makeVector() const
{
	Args args(myState);
	if (getType() != T_USERDATA) {
		return Value();
	}

	args.pushRef(myValue.i);			// v
	args.pushMetatable(-1);				// v,mt
	args.pushProperty(-1, -1);			// v,mt,type
	if (!args.isNumber(-1)) {
		args.pop(3);
		return Value();
	}

	Value val;

	switch((ValueType) (int32_t) args.getNumber(-1)) {
		case T_VEC2F:
			val = *(Vec2f*) args.getUserData(-3);
			break;
		case T_VEC3F:
			val = *(Vec3f*) args.getUserData(-3);
			break;
		case T_VEC4F:
			val = *(Vec4f*) args.getUserData(-3);
			break;
		case T_ROTATION:
			val = *(Rotation*) args.getUserData(-3);
			break;
		case T_COLOR3F:
			val = *(Color3f*) args.getUserData(-3);
			break;
		case T_COLOR4F:
			val = *(Color4f*) args.getUserData(-3);
			break;
		case T_MATRIX:
			val = *(Matrix*) args.getUserData(-3);
			break;
	}

	args.pop(3);
	return val;
}

bool
Value::_setVectorProperty(int32_t i, double v)
{
	Args args(myState);
	if (i < 0 || getType() != T_USERDATA) {
		return false;
	}
	
	args.pushRef(myValue.i);			// v
	args.pushMetatable(-1);				// v,mt
	args.pushProperty(-1, -1);			// v,mt,type
	if (!args.isNumber(-1)) {
		args.pop(3);
		return false;
	}
	
	Value val;
	bool retval = false;
	
	switch((ValueType) (int32_t) args.getNumber(-1)) {
	case T_VEC2F:
		if (i < 2) {
			(*(Vec2f*) args.getUserData(-3))[i] = (float) v;
			retval = true;
		}
		break;
	case T_VEC3F:
		if (i < 3) {
			(*(Vec3f*) args.getUserData(-3))[i] = (float) v;
			retval = true;
		}
		break;
	case T_VEC4F:
		if (i < 4) {
			(*(Vec4f*) args.getUserData(-3))[i] = (float) v;
			retval = true;
		}
		break;
	case T_ROTATION:
		if (i < 4) {
			(*(Rotation*) args.getUserData(-3))[i] = (float) v;
			retval = true;
		}
		break;
	case T_COLOR3F:
		if (i < 3) {
			(*(Color3f*) args.getUserData(-3))[i] = (float) v;
			retval = true;
		}
		break;
	case T_COLOR4F:
		if (i < 4) {
			(*(Color4f*) args.getUserData(-3))[i] = (float) v;
			retval = true;
		}
		break;
	case T_MATRIX:
		if (i < 16) {
			(*(Matrix*) args.getUserData(-3))[0][i] = (float) v;
			retval = true;
		}
		break;
	}
	
	return retval;
}

uint32_t
Value::getElementSize() const
{
	switch(getType()) {
		case T_VEC2F:
			return 2;
		case T_VEC3F:
		case T_COLOR3F:
			return 3;
		case T_VEC4F:
		case T_ROTATION:
		case T_COLOR4F:
			return 4;
		case T_MATRIX:
			return 16;
		case T_OBJECT:
			{
				Object* obj = dynamic_cast<Object*>(getObject());
				return obj ? obj->getElementSize() : 0;
			}
		default:
			return 1;
	}
}

uint32_t
Value::getNum() const
{
	switch(myType) {
	case T_BOOLEAN:
	case T_INT32:
	case T_INT64:
	case T_NUMBER:
	case T_UTF8STRING:
	case T_ID_S:
	case T_ID_I:
	case T_VEC2F:
	case T_VEC3F:
	case T_COLOR3F:
	case T_VEC4F:
	case T_ROTATION:
	case T_COLOR4F:
	case T_MATRIX:
		return 1;
	case T_OBJECT:
		{
			Value v;
			if ( OK == myValue.obj->getProperty("length", v)) {
				double d = v.getNumber();
				if (!IS_NAN(d)) {
					if (d < 0)
						d = 0;
					return (uint32_t) d;
				}
			}
			return 1;
		}
	case T_TABLE:
		return _getTableSize(myValue.i);
	}
	return 0;
}

void
Value::setNum(uint32_t n)
{
	if (myType == T_OBJECT) {
		myValue.obj->setProperty("length", Value(n));
	}
}

ResultType
Value::getProperty(const Id& id, Value& val) const
{
	switch(myType) {
	case T_BOOLEAN:
	case T_INT32:
	case T_INT64:
	case T_NUMBER:
	case T_UTF8STRING:
	case T_ID_S:
	case T_ID_I:
		if (id.isInt() && id.getInt() == 0) {
			val.setValue(*this);
			return OK;
		}
		else
			return FAILED;
	case T_VEC2F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 2) {
			val.setValue(myValue.vec[id.getInt()]);
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_VEC3F:
	case T_COLOR3F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 3) {
			val.setValue(myValue.vec[id.getInt()]);
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_VEC4F:
	case T_ROTATION:
	case T_COLOR4F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 4) {
			if (id.getInt() < 4) {
				val.setValue(myValue.vec[id.getInt()]);
			}
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_MATRIX:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 16) {
			int32_t i = id.getInt();
			val.setValue((*myValue.mat)[i/4][i%4]);
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_OBJECT:
		{
			ResultType result = myValue.obj->getProperty(id, val);
			if (result == NOTFOUND && id.isInt() && id.getInt() == 0) {
				// special case, we just want to return the object
				val = myValue.obj;
				return OK;
			}
			return result;
		}
	case T_TABLE:
	case T_USERDATA:
		_getTableProperty(myValue.i, id, val);
		return OK;
	}
	return FAILED;
}

ResultType
Value::setProperty(const Id& id, const Value& val)
{
	switch(myType) {
	case T_BOOLEAN:
	case T_INT32:
	case T_INT64:
	case T_NUMBER:
	case T_UTF8STRING:
	case T_ID_S:
	case T_ID_I:
		return FAILED;
	case T_VEC2F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 2) {
			myValue.vec[id.getInt()] = (float) val.getNumber();
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_VEC3F:
	case T_COLOR3F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 3) {
			myValue.vec[id.getInt()] = (float) val.getNumber();
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_VEC4F:
	case T_ROTATION:
	case T_COLOR4F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 4) {
			myValue.vec[id.getInt()] = (float) val.getNumber();
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_MATRIX:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 16) {
			int32_t i = id.getInt();
			(*myValue.mat)[i/4][i%4] = (float) val.getNumber();
			return Fusion::OK;
		}
		else
			return Fusion::FAILED;
	case T_OBJECT:
		return myValue.obj->setProperty(id, val);
	case T_TABLE:
		_setTableProperty(myValue.i, id, val);
		return OK;
	case T_USERDATA:
		if (!id.isInt() || !val.isNumber())
			return FAILED;
		_setVectorProperty(id.getInt(), val.getNumber());
		break;
	}
	return FAILED;
}

ResultType
Value::callProperty(const Id& id, Value& retval) const
{
	Args args(myState);
	return callProperty(id, retval, args, 0);
}

ResultType
Value::callProperty(const Id& id, Value& retval, const Value& val) const
{
	Args args(myState);
	args.push(val);
	return callProperty(id, retval, args, 1);
}

ResultType
Value::callProperty(const Id& id, Value& retval, Args& args, int32_t nargs) const
{
	Value val;
	getProperty(id, val);
	return val.callValue(retval, args, nargs);
}

ResultType
Value::callValue(Value& retval) const
{
	Args args(myState);
	return callValue(retval, args, 0);
}

ResultType
Value::callValue(Value& retval, const Value& val) const
{
	Args args(myState);
	args.push(val);
	return callValue(retval, args, 1);
}

ResultType
Value::callValue(Value& retval, Args& args, int32_t nargs) const
{
	return IEngine::getIEngine()->callValue(*this, retval, args, nargs);
}

float*
Value::getFloatV()
{
	switch(getType()) {
		case T_VEC2F:
		case T_VEC3F:
		case T_VEC4F:
		case T_ROTATION:
		case T_COLOR3F:
		case T_COLOR4F:
			return myValue.vec;
	case T_MATRIX:
		return (*myValue.mat)[0];
		case T_OBJECT:
			{
				Object* obj = getObject();
				if (obj == NULL)
					return NULL;
				return obj->getFloatV();
			}
		default: return NULL;
	}
}

int32_t*
Value::getInt32V()
{
	if (getType() != T_OBJECT)
		return NULL;

	Object* obj = dynamic_cast<Object*>(getObject());
	if (obj == NULL)
		return NULL;
	return obj->getInt32V();
}

bool
Value::getValue(Vec2f& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_VEC2F:
	case T_VEC3F:
	case T_VEC4F:
	case T_ROTATION:
		v.setValue(myValue.vec[0], myValue.vec[1]);
		return true;
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_VEC2F);
			if (!val.isVec2f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 2 numeric elements
			Value val;
			_getTableProperty(getRef(), 0, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 1, val);
			v[1] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	}
	v.setValue(0,0);
	return false;
}

bool
Value::getValue(Vec3f& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_VEC2F:
		v.setValue(myValue.vec[0], myValue.vec[1], 0);
		return true;
	case T_VEC3F:
	case T_VEC4F:
	case T_ROTATION:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2]);
		return true;
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_VEC3F);
			if (!val.isVec3f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 3 numeric elements
			Value val;
			_getTableProperty(getRef(), 0, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 1, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[2] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	}
	v.setValue(0,0,0);
	return false;
}

bool
Value::getValue(Vec4f& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_VEC2F:
		v.setValue(myValue.vec[0], myValue.vec[1], 0, 1);
		return true;
	case T_VEC3F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2], 1);
		return true;
	case T_VEC4F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2], myValue.vec[3]);
		return true;
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_VEC4F);
			if (!val.isVec4f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 4 numeric elements
			Value val;
			_getTableProperty(getRef(), 0, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 1, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[2] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[3] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]) && !IS_NAN(v[3]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	}
	v.setValue(0,0,0,1);
	return false;
}

bool
Value::getValue(Rotation& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_ROTATION:
		v.setValue(Vec3f(myValue.vec[0], myValue.vec[1], myValue.vec[2]), myValue.vec[3]);
		return true;
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_ROTATION);
			if (!val.isRotation())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 4 numeric elements
			Value val;
			_getTableProperty(getRef(), 0, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 1, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[2] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[3] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]) && !IS_NAN(v[3]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	}
	v.setValue(Vec3f(0,0,1),0);
	return false;
}

bool
Value::getValue(Color3f& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_COLOR3F:
	case T_COLOR4F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2]);
		return true;
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_COLOR3F);
			if (!val.isColor3f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 3 numeric elements
			Value val;
			_getTableProperty(getRef(), 0, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 1, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[2] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	case T_NUMBER:
	case T_INT32:
	case T_INT64:
	case T_ID_I:
		{
			// assume this is a color value
			float f = (float) getNumber();
			uint32_t color = *((uint32_t*) &f);
			v.setValue(((float) ((color>>16) & 0xff))/255, 
						((float) ((color>>8) & 0xff))/255, 
						((float) (color & 0xff))/255);
			return true;
		}
	}
	v.setValue(0,0,0);
	return false;
}

bool
Value::getValue(Color4f& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_COLOR3F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2], 0);
		return true;
	case T_COLOR4F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2], myValue.vec[3]);
		return true;
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_COLOR4F);
			if (!val.isColor4f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 4 numeric elements
			Value val;
			_getTableProperty(getRef(), 0, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 1, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[2] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[3] = (float) val.getNumber();
			if (IS_NAN(v[3])) {
				v[3] = 1;
			}
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]) && !IS_NAN(v[3]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	case T_NUMBER:
	case T_INT32:
	case T_INT64:
	case T_ID_I:
		{
			// assume this is a color value
			float f = (float) getNumber();
			uint32_t color = *((uint32_t*) &f);
			v.setValue(((float) ((color>>16) & 0xff))/255, 
						((float) ((color>>8) & 0xff))/255, 
						((float) (color & 0xff))/255,
						((float) ((color>>24) & 0xff))/255);
			return true;
		}
	}
	v.setValue(0,0,0,0);
	return false;
}

bool
Value::getValue(Matrix& v) const
{
	switch(getType()) {
	case T_UTF8STRING:
		{
			Value val;
			_parseString(myValue.us, val);
			return val.getValue(v);
		}
	case T_OBJECT:
		{
			Value val;
			getObject()->getValue(val, HINT_MATRIX);
			if (!val.isMatrix())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 16 numeric elements
			Value val;
			float f;
			for (uint32_t i = 0; i < 16; ++i) {
				_getTableProperty(getRef(), i, val);
				f = (float) val.getNumber();
				if (IS_NAN(f))
					return false;
				v[0][i] = f;
			}
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector();
			return val.getValue(v);
		}
	}
	v.makeIdentity();
	return false;
}
