/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
-------------------------------------------------------------------------*/

#include <cstdarg>

#include "FusionColor.h"
#include "FusionValue.h"
#include "FusionEngine.h"
#include "FusionObject.h"
#include "FusionArgs.h"
#include "FusionFloatArray.h"
#include "FusionInt32Array.h"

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
				Value val = myValue.obj->getValue(HINT_STRING);
				if (val.isString()) {
					return Id(val.getString());
				}
				
				val = myValue.obj->getValue(HINT_NUMBER);
				if (val.isInt32() || val.isNumber()) {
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
			Value v = myValue.obj->getValue(HINT_BOOLEAN);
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
			Value v = myValue.obj->getValue(HINT_NUMBER);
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
			Value v = myValue.obj->getValue(HINT_NUMBER);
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
			Value v = myValue.obj->getValue(HINT_NUMBER);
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
			Value v = myValue.obj->getValue(HINT_STRING);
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
Value::setValue(Object* obj)
{
	_clearValue();
	if (obj == NULL) {
		setValue();
	}
	else {
		myType = T_OBJECT;
		myValue.obj = obj;
		myState = obj->getEngine()->getState();
	}
}

void
Value::setValue(lua_CFunction f)
{
	_clearValue();
	myState = Engine::getEngine()->getState();
	myType = T_FUNCTION;
	Args args(myState);
	args.push(f);
	myValue.i = args.ref();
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

void
Value::setValue(const Value& v)
{
	_clearValue();
	myType = v.myType;
	myState = v.myState;
	switch(myType) {
		case T_BOOLEAN:			myValue.i = v.myValue.i; break;
		case T_INT32:
		case T_ID_I:			myValue.i = v.myValue.i; break;
		case T_INT64:			myValue.i64 = v.myValue.i64; break;
		case T_ID_S:		
		case T_UTF8STRING:		myType = T_INT32; setValue(v.myValue.us); myType = T_UTF8STRING; break;
		case T_NUMBER:			myValue.d = v.myValue.d; break;
		case T_OBJECT:			myValue.obj = v.myValue.obj; break;
		case T_USERDATA:
		case T_TABLE:
		case T_FUNCTION:		myValue.i = _copyTable(v.myValue.i); break;
		case T_LIGHTUSERDATA:	myValue.ptr = v.myValue.ptr; break;
		case T_UNDEFINED:
		case T_NIL:				break;
		case T_VEC2F:			memcpy(myValue.vec, v.myValue.vec, sizeof(float)*2); break;
		case T_VEC3F:			memcpy(myValue.vec, v.myValue.vec, sizeof(float)*3); break;
		case T_VEC4F:			memcpy(myValue.vec, v.myValue.vec, sizeof(float)*4); break;
		case T_ROTATION:		memcpy(myValue.vec, v.myValue.vec, sizeof(float)*4); break;
		case T_COLOR3F:			memcpy(myValue.vec, v.myValue.vec, sizeof(float)*3); break;
		case T_COLOR4F:			memcpy(myValue.vec, v.myValue.vec, sizeof(float)*4); break;
		case T_MATRIX:			myValue.mat = new Matrix(*(v.myValue.mat)); break;
		default:				setValue(v.getObject()); break;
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
		args.pushProperty(id.getInt(), -1);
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
		args.setProperty(id.getInt(), -2);
	}
	args.pop();
}

void
Value::_parseString(const char* str, Value& val)
{
	Engine* engine = dynamic_cast<Engine*>(Engine::getEngine());
	if (engine == NULL)
		return;

	Args args(engine);
	args.parseString(str);
	val = args[-1];
	args.pop();
}

Value
Value::_makeVector(ValueType t) const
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
		case T_FLOATARRAY:
		{
			// Since we don't have a float array type, we will
			// convert the float array into the passed in preferred type
			FloatArray* a = (FloatArray*) args.getUserData(-3);
			switch(t) {
				case T_VEC2F:
					if (a->getNum() < 2)
						return Value();
					val = Vec2f((*a)[1], (*a)[2]);
					break;
				case T_VEC3F:
					if (a->getNum() < 3)
						return Value();
					val = Vec3f((*a)[1], (*a)[2], (*a)[3]);
					break;
				case T_VEC4F:
					if (a->getNum() < 4)
						return Value();
					val = Vec4f((*a)[1], (*a)[2], (*a)[3], (*a)[4]);
					break;
				case T_ROTATION:
					if (a->getNum() < 4)
						return Value();
					val = Rotation(Vec3f((*a)[1], (*a)[2], (*a)[3]), (*a)[4]);
					break;
				case T_COLOR3F:
					if (a->getNum() < 3)
						return Value();
					val = Color3f((*a)[1], (*a)[2], (*a)[3]);
					break;
				case T_COLOR4F:
					if (a->getNum() < 4)
						return Value();
					val = Color4f((*a)[1], (*a)[2], (*a)[3], (*a)[4]);
					break;
				case T_MATRIX:
					if (a->getNum() < 16)
						return Value();
					val = Matrix(&(*a)[1]);
					break;
			}
			break;
		}
		case T_INT32ARRAY:
		{
			// Since we don't have an int32_t array type, we will
			// convert the float array into the passed in preferred type
			Int32Array* a = (Int32Array*) args.getUserData(-3);
			switch(t) {
				case T_VEC2F:
					if (a->getNum() < 2)
						return Value();
					val = Vec2f((float) (*a)[1], (float) (*a)[2]);
					break;
				case T_VEC3F:
					if (a->getNum() < 3)
						return Value();
					val = Vec3f((float) (*a)[1], (float) (*a)[2], (float) (*a)[3]);
					break;
				case T_VEC4F:
					if (a->getNum() < 4)
						return Value();
					val = Vec4f((float) (*a)[1], (float) (*a)[2], (float) (*a)[3], (float) (*a)[4]);
					break;
				case T_ROTATION:
					if (a->getNum() < 4)
						return Value();
					val = Rotation(Vec3f((float) (*a)[1], (float) (*a)[2], (float) (*a)[3]), (float) (*a)[4]);
					break;
				case T_COLOR3F:
					if (a->getNum() < 3)
						return Value();
					val = Color3f((float) (*a)[1], (float) (*a)[2], (float) (*a)[3]);
					break;
				case T_COLOR4F:
					if (a->getNum() < 4)
						return Value();
					val = Color4f((float) (*a)[1], (float) (*a)[2], (float) (*a)[3], (float) (*a)[4]);
					break;
				case T_MATRIX:
					if (a->getNum() < 16)
						return Value();
					float m[16] = {	(float) (*a)[1], (float) (*a)[2], (float) (*a)[3], (float) (*a)[4], 
									(float) (*a)[5], (float) (*a)[6], (float) (*a)[7], (float) (*a)[8], 
									(float) (*a)[9], (float) (*a)[10], (float) (*a)[11], (float) (*a)[12], 
									(float) (*a)[13], (float) (*a)[14], (float) (*a)[15], (float) (*a)[16] };
					val = Matrix(m);
					break;
			}
			break;
		}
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
	case T_FLOATARRAY:
		{
			FloatArray* a = (FloatArray*) args.getUserData(-3);
			if (i > (int32_t) a->getNum())
				a->setNum(i);
				
			(*a)[i] = (float) v;
			retval = true;
			break;
		}
	case T_INT32ARRAY:
		{
			Int32Array* a = (Int32Array*) args.getUserData(-3);
			if (i > (int32_t) a->getNum())
				a->setNum(i);
				
			(*a)[i] = (int32_t) v;
			retval = true;
			break;
		}
	}
	
	args.pop(3);
	return retval;
}

float*
Value::_getVectorFloatV()
{
	Args args(myState);
	if (getType() != T_USERDATA)
		return false;
	
	args.pushRef(myValue.i);			// v
	args.pushMetatable(-1);				// v,mt
	args.pushProperty(-1, -1);			// v,mt,type
	if (!args.isNumber(-1)) {
		args.pop(3);
		return false;
	}
	
	switch((ValueType) (int32_t) args.getNumber(-1)) {
	case T_VEC2F:
		return &((*((Vec2f*) args.getUserData(-3)))[0]);
	case T_VEC3F:
		return &((*((Vec3f*) args.getUserData(-3)))[0]);
	case T_VEC4F:
		return &((*((Vec4f*) args.getUserData(-3)))[0]);
	case T_ROTATION:
		return &((*((Rotation*) args.getUserData(-3)))[0]);
	case T_COLOR3F:
		return &((*((Color3f*) args.getUserData(-3)))[0]);
	case T_COLOR4F:
		return &((*((Color4f*) args.getUserData(-3)))[0]);
	case T_MATRIX:
		return &((*((Matrix*) args.getUserData(-3)))[0][0]);
	case T_FLOATARRAY: 
		{
			FloatArray* f = (FloatArray*) args.getUserData(-3);
			return f->getNum() ? &((*f)[1]) : NULL;
		}
	}
	
	return NULL;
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
			Value v = myValue.obj->getProperty("length");
			if (v.isNumber()) {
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
	case T_USERDATA: 
		{
			// if this is a float array, set the size
			Args args(myState);
			args.pushRef(myValue.i);			// v
			args.pushMetatable(-1);				// v,mt
			args.pushProperty(-1, -1);			// v,mt,type
			if (!args.isNumber(-1)) {
				args.pop(3);
				return 0;
			}

			if ((ValueType) (int32_t) args.getNumber(-1) == T_FLOATARRAY) {
				FloatArray* a = (FloatArray*) args.getUserData(-3);
				uint32_t n = a->getNum();
				args.pop(3);
				return n;
			}
			else if ((ValueType) (int32_t) args.getNumber(-1) == T_INT32ARRAY) {
				Int32Array* a = (Int32Array*) args.getUserData(-3);
				uint32_t n = a->getNum();
				args.pop(3);
				return n;
			}
			
			args.pop(3);
			return 0;
		}
	}
	return 0;
}

void
Value::setNum(uint32_t n)
{
	if (myType == T_OBJECT) {
		myValue.obj->setProperty("length", Value(n));
	}
	else if (myType == T_TABLE) {
		// toss any elements past n
		uint32_t cur = getNum();
		for ( ; n < cur; ++n)
			setProperty(n+1, Value());
	}
	else if (myType == T_USERDATA) {
		// if this is a float array, set the size
		Args args(myState);
		args.pushRef(myValue.i);			// v
		args.pushMetatable(-1);				// v,mt
		args.pushProperty(-1, -1);			// v,mt,type
		if (!args.isNumber(-1)) {
			args.pop(3);
			return;
		}

		if ((ValueType) (int32_t) args.getNumber(-1) == T_FLOATARRAY) {
			FloatArray* a = (FloatArray*) args.getUserData(-3);
			a->setNum(n);
		}
		if ((ValueType) (int32_t) args.getNumber(-1) == T_INT32ARRAY) {
			Int32Array* a = (Int32Array*) args.getUserData(-3);
			a->setNum(n);
		}
		
		args.pop(3);
		return;
	}
}

Value
Value::getProperty(const Id& id) const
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
			return *this;
		}
		else
			return Value();
	case T_VEC2F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 2) {
			return Value(myValue.vec[id.getInt()]);
		}
		else
			return Fusion::FAILED;
	case T_VEC3F:
	case T_COLOR3F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 3) {
			return Value(myValue.vec[id.getInt()]);
		}
		else
			return Fusion::FAILED;
	case T_VEC4F:
	case T_ROTATION:
	case T_COLOR4F:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 4) {
			if (id.getInt() < 4) {
				return Value(myValue.vec[id.getInt()]);
			}
			return Value();
		}
		else
			return Value();
	case T_MATRIX:
		if (id.isInt() && id.getInt() >= 0 && id.getInt() < 16) {
			int32_t i = id.getInt();
			return Value((*myValue.mat)[i/4][i%4]);
		}
		else
			return Value();
	case T_OBJECT:
		{
			Value val = myValue.obj->getProperty(id);
			if (val.isUndefined() && id.isInt() && id.getInt() == 0) {
				// special case, we just want to return the object
				return *this;
			}
			return val;
		}
	case T_TABLE:
	case T_USERDATA:
		{
			Value val;
			_getTableProperty(myValue.i, id, val);
			return val;
		}
	}
	return Value();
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

Object*
Value::create() const
{ Args args(myState); return create(args, 0); }

Object*
Value::create(const Value& val1) const
{ Args args(myState); args.push(val1); return create(args, 1); }

Object*
Value::create(const Value& val1, const Value& val2) const
{ Args args(myState); args.push(val1); args.push(val2); return create(args, 2); }

Object*
Value::create(const Value& val1, const Value& val2, const Value& val3) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); return create(args, 3); }

Object*
Value::create(const Value& val1, const Value& val2, const Value& val3, const Value& val4) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); return create(args, 4); }

Object*
Value::create(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); return create(args, 5); }

Object*
Value::create(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5, const Value& val6) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); args.push(val6); return create(args, 6); }

Object*
Value::create(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5, const Value& val6, const Value& val7) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); args.push(val6); args.push(val7); return create(args, 7); }

Object*
Value::create(Args& args, int32_t nargs) const
{
	if (!isObject())
		return NULL;
		
	Object* proto = getObject()->getPrototype();
	if (proto == NULL)
		proto = getObject();
		
	Object* obj = proto->newObject();
	obj->setPrototype(proto);
	obj->initialize(nargs);
	return obj;
}

bool
Value::hasProperty(const Id& id) const
{
	if (myState == NULL || !isObject())
		return false;
		
	Args args(myState);
	args.push(id);
	bool inProto;
	if (getObject()->hasProperty(args, inProto)) {
		args.pop(3);
		return true;
	}
	args.pop();
	return false;
}

bool
Value::isCallable() const
{
	if (myState == NULL)
		return false;
		
	Args args(myState);
	args.push(*this);
	bool f = args.isCallable(-1);
	args.pop();
	return f;
}

bool
Value::isPrototypeOf(Object* obj) const
{
	return isObject() ? getObject()->isPrototypeOf(obj) : false;
}

Value
Value::callProperty(const Id& id) const
{ Args args(myState); return callProperty(id, args, 0); }

Value
Value::callProperty(const Id& id, const Value& val1) const
{ Args args(myState); args.push(val1); return callProperty(id, args, 1); }

Value
Value::callProperty(const Id& id, const Value& val1, const Value& val2) const
{ Args args(myState); args.push(val1); args.push(val2); return callProperty(id, args, 2); }

Value
Value::callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); return callProperty(id, args, 3); }

Value
Value::callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); return callProperty(id, args, 4); }

Value
Value::callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); return callProperty(id, args, 5); }

Value
Value::callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5, const Value& val6) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); args.push(val6); return callProperty(id, args, 6); }

Value
Value::callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5, const Value& val6, const Value& val7) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4);
													args.push(val5); args.push(val6); args.push(val7); return callProperty(id, args, 7); }

Value
Value::callProperty(const Id& id, Args& args, int32_t nargs) const
{
	if (args.getState() == NULL) {
		Engine::getEngine()->log(L_ERROR,"lua   ","Cannot call '%s', object is nil", id.isString() ? id.getBuffer() : String(id.getInt()).getString());
		return Value();
	}
	Value val = getProperty(id);
	Value retval;
	ResultType result = val._callValue(args, nargs, retval);
	if (result == NOTFOUND)
		Engine::getEngine()->log(L_ERROR,"lua   ","Cannot call '%s', property does not exist", id.isString() ? id.getBuffer() : String(id.getInt()).getString());
	return retval;
}

Value
Value::callValue() const
{ Args args(myState); return callValue(args, 0); }

Value
Value::callValue(const Value& val1) const
{ Args args(myState); args.push(val1); return callValue(args, 1); }

Value
Value::callValue(const Value& val1, const Value& val2) const
{ Args args(myState); args.push(val1); args.push(val2); return callValue(args, 2); }

Value
Value::callValue(const Value& val1, const Value& val2, const Value& val3) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); return callValue(args, 3); }

Value
Value::callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); return callValue(args, 4); }

Value
Value::callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); return callValue(args, 5); }

Value
Value::callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5, const Value& val6) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); args.push(val6); return callValue(args, 6); }

Value
Value::callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
													const Value& val5, const Value& val6, const Value& val7) const
{ Args args(myState); args.push(val1); args.push(val2); args.push(val3); args.push(val4); 
													args.push(val5); args.push(val6); args.push(val7); return callValue(args, 7); }

Value
Value::callValue(Args& args, int32_t nargs) const
{
	Value retval;
	return (_callValue(args, nargs, retval) == OK) ? retval : Value();
}

ResultType
Value::_callValue(Args& args, int32_t nargs, Value& retval) const
{
	if (isFunction() || isUserData() || isTable() || isObject()) {
		args.push(*this);
	}
	else if (isString()) {
		int err = args.loadString(getString(), "Value::callValue");
		if (err != 0) {
			Value v;
			args.get(-1, v);
			args.pop();
			Engine::getEngine()->log(L_ERROR,"lua   ","parse error:%s", v.getString().getString());
			return FAILED;
		}
	}
	else {
		args.pop(nargs);
		return NOTFOUND;
	}

	// f is now at TOS, move it down before the args
	args.insert(-(nargs+1));
	return doCall("", args, nargs, retval);;
}

ResultType
Value::doCall(const Id& id, Args& args, int32_t nargs, Value& retval)
{
	// make sure we have a valid function
	if (!args.isCallable(-1-nargs)) {
		args.pop(nargs+1);
		return NOTFOUND;
	}

	int err = args.call(nargs, 1);
	if (err == 0) {
		retval = args[-1];
		args.pop();
		return OK;
	}

	// for now we handle all errors the same. TOS has an error message
	// which we will log and then return false
	Value errval;
	args.get(-1, errval);
	args.pop();
	String prop = id.isString() ? id.getBuffer() : String(id.getInt()).getString();
	if (prop.isEmpty()) {
		Engine::getEngine()->log(L_ERROR,"engine","calling function:%hs", 
						errval.getString().getString());
	}
	else {
		Engine::getEngine()->log(L_ERROR,"engine","calling property '%hs':%hs", 
						prop.getString(), errval.getString().getString());
	}
	
	return FAILED;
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
		case T_USERDATA:
			return _getVectorFloatV();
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
	if (getType() == T_USERDATA) {
		Args args(myState);
	
		args.pushRef(myValue.i);			// v
		args.pushMetatable(-1);				// v,mt
		args.pushProperty(-1, -1);			// v,mt,type
		if (!args.isNumber(-1)) {
			args.pop(3);
			return NULL;
		}
	
		if ((ValueType) (int32_t) args.getNumber(-1) != T_INT32ARRAY)
			return NULL;
			
		Int32Array* f = (Int32Array*) args.getUserData(-3);
		return f->getNum() ? &((*f)[1]) : NULL;
	}
	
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
			Value val = getObject()->getValue(HINT_VEC2F);
			if (!val.isVec2f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 2 numeric elements
			Value val;
			_getTableProperty(getRef(), 1, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[1] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector(T_VEC2F);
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
			Value val = getObject()->getValue(HINT_VEC3F);
			if (!val.isVec3f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 3 numeric elements
			Value val;
			_getTableProperty(getRef(), 1, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[2] = (float) val.getNumber();
			if (IS_NAN(v[2]))
				v[2] = 0;
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector(T_VEC3F);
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
			Value val = getObject()->getValue(HINT_VEC4F);
			if (!val.isVec4f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 4 numeric elements
			Value val;
			_getTableProperty(getRef(), 1, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[2] = (float) val.getNumber();
			_getTableProperty(getRef(), 4, val);
			v[3] = (float) val.getNumber();
			if (IS_NAN(v[2]))
				v[2] = 0;
			if (IS_NAN(v[3]))
				v[3] = 1;
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]) && !IS_NAN(v[3]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector(T_VEC4F);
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
			Value val = getObject()->getValue(HINT_ROTATION);
			if (!val.isRotation())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 4 numeric elements
			Value val;
			_getTableProperty(getRef(), 1, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[2] = (float) val.getNumber();
			_getTableProperty(getRef(), 4, val);
			v[3] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]) && !IS_NAN(v[3]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector(T_ROTATION);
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
			Value val = getObject()->getValue(HINT_COLOR3F);
			if (!val.isColor3f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 3 numeric elements
			Value val;
			_getTableProperty(getRef(), 1, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[2] = (float) val.getNumber();
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector(T_COLOR3F);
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
			// TODO: CFM - need to deal with alpha in Color object
			Value val;
			_parseString(myValue.us, val);
			
			// see if the
			if (val.isString()) {
				// might be a color
				Engine* engine = dynamic_cast<Engine*>(Engine::getEngine());
				if (engine == NULL)
					return false;
				val = engine->getProperty("Color").getProperty(val.getString().tolower());
			}
			return val.getValue(v);
		}
	case T_COLOR3F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2], 1);
		return true;
	case T_COLOR4F:
		v.setValue(myValue.vec[0], myValue.vec[1], myValue.vec[2], myValue.vec[3]);
		return true;
	case T_OBJECT:
		{
			Value val = getObject()->getValue(HINT_COLOR4F);
			if (!val.isColor4f())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			Value val;
			
			// might be a color
			if (_getTableSize(getRef()) == 1) {
				_getTableProperty(getRef(), 1, val);
				if (val.isString()) {
					Engine* engine = dynamic_cast<Engine*>(Engine::getEngine());
					if (engine == NULL)
						return false;
					val = engine->getProperty("Color").getProperty(val.getString().tolower());
					return val.getValue(v);
				}
			}

			// get 4 numeric elements
			_getTableProperty(getRef(), 1, val);
			v[0] = (float) val.getNumber();
			_getTableProperty(getRef(), 2, val);
			v[1] = (float) val.getNumber();
			_getTableProperty(getRef(), 3, val);
			v[2] = (float) val.getNumber();
			_getTableProperty(getRef(), 4, val);
			v[3] = (float) val.getNumber();
			if (IS_NAN(v[3])) {
				v[3] = 1;
			}
			return !IS_NAN(v[0]) && !IS_NAN(v[1]) && !IS_NAN(v[2]) && !IS_NAN(v[3]);
		}
	case T_USERDATA:
		// convert to a vector obj, if possible
		{
			Value val = _makeVector(T_COLOR4F);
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
			Value val = getObject()->getValue(HINT_MATRIX);
			if (!val.isMatrix())
				return false;
			return val.getValue(v);
		}
	case T_TABLE:
		{
			// get 16 numeric elements
			Value val;
			float f;
			for (uint32_t i = 1; i <= 16; ++i) {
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
			Value val = _makeVector(T_MATRIX);
			return val.getValue(v);
		}
	}
	v.makeIdentity();
	return false;
}

Value
Value::createTable()
{
	Args args(Engine::getEngine());
	args.createTable();
	Value val = args[-1];
	args.pop();
	return val;
}

void
Value::insert(int32_t i, const Value& val)
{
	uint32_t n = getNum();
	if (i < 0)
		i = n+i+2;

	for (int32_t j = n; j >= i; --j)
		setProperty(j+1, getProperty(j));
		
	setProperty(i, val);
	setNum(n+1);
}
		
Value
Value::remove(int32_t i)
{
	uint32_t n = getNum();
	if (i < 0)
		i = n+i+1;

	Value val = getProperty(i);
	for ( ; i < (int32_t) n; ++i)
		setProperty(i, getProperty(i+1));
		
	setNum(n-1);
	return val;
}

// generic array copier with lots of optimizations
void
Value::copyArray(const Value& _val)
{
	// There are lots of optimizations we can do here.
	// The val and this might just be the same object
	if (isObject() && _val.getObject() == getObject())
		return;

	// if the value is a string parse it first
	Value val = _val;

	if (val.isString())
		val = val.parse();

	uint32_t nsrc = val.getNum();
	uint32_t ndst = nsrc;

	// If the source or destination can be represented by an 
	// array of floats or int32s (which many can) we can do some good
	// optimizations. For this sort of numeric copying we have 4 
	// cases, depending on the number of values in each element of
	// the array. For instance, a Vec3f has 3 values,
	// so when it is represented as an array of floats, it has 3 floats
	// This is represented by the getElementSize() method, which
	// returns 1 for scalars and >1 for vectors.
	uint32_t neltdst = getElementSize();
	uint32_t neltsrc = val.getElementSize();

	assert(neltsrc > 0 && neltdst > 0);
	if (neltsrc == 0 || neltdst == 0)
		return;

	// first determine the destination size
	bool isFast = true;

	if (neltsrc != neltdst) {
		if (neltsrc == 1)
			ndst /= neltdst;
		else if (neltdst == 1)
			ndst *= neltsrc;
		else {
			// both src and dst are vecs and don't have the same 
			// number of values per element. If there are more
			// src values than dst, leave off the extra values.
			// Otherwise, pad each value with zeroes. Either
			// way, ndst equals nsrc. But we can't do this
			// with any kind of fast copy
			isFast = false;
		}
	}
	setNum(ndst);

	if (isFast) {
		const float* srcf = val.getFloatV();
		if (srcf != NULL) {
			float* dstf = Value(this).getFloatV();
			if (dstf != NULL) {
				// float-to-float case
				assert(neltsrc*nsrc == neltdst*ndst);
				memcpy(dstf, srcf, neltdst*ndst*sizeof(float));
				return;
			}
		}
		else {
			const int32_t* srci = val.getInt32V();
			if (srci != NULL) {
				int32_t* dsti = Value(this).getInt32V();
				if (dsti != NULL) {
					// int-to-int case
					assert(neltsrc*nsrc == neltdst*ndst);
					memcpy(dsti, srci, neltdst*ndst*sizeof(int32_t));
					return;
				}
			}
		}
	}

	// do the slow, element by element case
	if (nsrc == ndst) {
		for (uint32_t i = 1; i <= ndst; ++i) {
			Value v = val.getProperty(i);
			setProperty(i, v);
		}
	}
	else if (nsrc > ndst) {
		// collect up multiple src elements into a single dst element
		assert(neltsrc == 1);
		Value v;

		for (uint32_t i = 0; i < ndst; ++i) {
			Value elt = getProperty(i);

			for (uint32_t j = 0; j < neltdst; ++j) {
				v = val.getProperty(i*neltdst+j);
				elt.setProperty(j, v);
			}
			setProperty(i, elt);
		}
	}
	else {
		// split out components of src element and put in consecutive dst elements
		assert(neltdst == 1);
		Value v;

		for (uint32_t i = 0; i < nsrc; ++i) {
			Value elt = val.getProperty(i);

			for (uint32_t j = 0; j < neltsrc; ++j) {
				v = elt.getProperty(j);
				setProperty(i*neltsrc+j, v);
			}
		}
	}
}

Value::Iterator::Iterator(const Value& val) : myTable(val)
{
	if (myTable.isObject()) {
		Args args(myTable.getObject()->getEngine());
		args.push(myTable);
		args.pushfenv(-1);
		myTable = args[-1];
		args.pop(2);
	}
	else if (!myTable.isTable()) {
		// invalid
		return;
	}
	next();
}
void
Value::Iterator::next() {
	if (!myTable.isTable()) {
		return;
	}
	Args args(myTable.getState());
	args.push(myTable);				// t
	args.push(myCurProp);			// t,prop
	if (args.next(-2) == 0) {		// t,[prop,val]
		myCurProp = Value();
		args.pop();
		return;
	}
	myCurProp = args[-2];
	myCurVal = args[-1];
	args.pop(3);
}

