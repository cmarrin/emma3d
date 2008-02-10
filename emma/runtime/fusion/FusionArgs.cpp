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

#include "FusionArgs.h"
#include "FusionEngine.h"
#include "FusionObject.h"

extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
	#include "lobject.h"
	#include "lstate.h"
}

using namespace Fusion;

void
Args::_initialize(Engine* e)
{
	assert(e != NULL);
	myState = e->getState();
}

void
Args::open()
{
	myState = lua_open();
	luaL_openlibs(myState);
}

void
Args::close()
{
	if (myState != NULL)
		lua_close(myState);
}

int32_t
Args::upvalueindex(int32_t i)
{
	return lua_upvalueindex(i);
}

void
Args::push(const Fusion::Value& v)
{
	if (myState == NULL)
		return;
		
	switch(v.getType()) {
		case Value::T_BOOLEAN:		lua_pushboolean(myState, v.getBoolean()); return;
		case Value::T_INT32:
		case Value::T_INT64:
		case Value::T_NUMBER:		lua_pushnumber(myState, v.getNumber()); return;
		case Value::T_ID_I:			lua_pushnumber(myState, v.getId().getInt()); return;
		case Value::T_UTF8STRING:	lua_pushstring(myState, v.getString()); return;
		case Value::T_ID_S:			lua_pushstring(myState, String(v.getId().getBuffer()).getString()); return;
		case Value::T_OBJECT:
			{
				Object* obj = dynamic_cast<Object*>(v.getObject());
				push(obj);
				return;
			}
		case Value::T_USERDATA:
			{
				int32_t t = v.getRef();
				if (t <= 0) {
					lua_pushnil(myState);
					return;
				}

				lua_rawgeti(myState, LUA_REGISTRYINDEX, t);
				return;
			}
		case Value::T_TABLE:
			{
				int32_t t = v.getRef();
				if (t <= 0) {
					lua_pushnil(myState);
					return;
				}

				lua_rawgeti(myState, LUA_REGISTRYINDEX, t);
				return;
			}
		case Value::T_FUNCTION:
			{
				int32_t f = v.getRef();
				if (f <= 0) {
					lua_pushnil(myState);
					return;
				}

				lua_rawgeti(myState, LUA_REGISTRYINDEX, f);
				return;
			}
		case Value::T_LIGHTUSERDATA:
			lua_pushlightuserdata(myState, v.getUserData());
			return;
		case Value::T_VEC2F:
			push(v.myValue.vec[0]);
			push(v.myValue.vec[1]);
			Vec2f::create(*this, 2);
			return;
		case Value::T_VEC3F:
		case Value::T_COLOR3F:
			push(v.myValue.vec[0]);
			push(v.myValue.vec[1]);
			push(v.myValue.vec[2]);
			if (v.getType() == Value::T_VEC3F)
				Vec3f::create(*this, 3);
			else
				Color3f::create(*this, 3);
			return;
		case Value::T_VEC4F:
		case Value::T_ROTATION:
		case Value::T_COLOR4F:
			push(v.myValue.vec[0]);
			push(v.myValue.vec[1]);
			push(v.myValue.vec[2]);
			push(v.myValue.vec[3]);
			if (v.getType() == Value::T_VEC4F)
				Vec4f::create(*this, 4);
			else if (v.getType() == Value::T_ROTATION)
				Rotation::create(*this, 4);
			else
				Color4f::create(*this, 4);
			return;
		default:			lua_pushnil(myState); return;
	}
}

void
Args::get(int32_t i, Fusion::Value& v) const
{
	v.setValue(*const_cast<Args*>(this), i);
}

void
Args::push(Object* obj)
{
	if (obj == NULL)
		lua_pushnil(myState);
	else {
		// Hackery to push obj as a userdata
		Udata* ud = ((Udata*) obj->getUserData())-1;
		lua_lock(myState);
		setuvalue(myState, myState->top, ud);
		myState->top++;
		lua_unlock(myState);
	}
}

Object*
Args::getObject(int32_t i) const
{
	if (!Object::isObject(*const_cast<Args*>(this), i))
		return NULL;
	return (Object*) OBJ_UD_OBJ_PTR((void**) lua_touserdata(myState, i));
}

const char*
Args::getString(int32_t i) const
{
	size_t size;
	return getString(i, size);
}

const char*
Args::getString(int32_t i, size_t& size) const
{
	if (lua_type(myState, i) == LUA_TSTRING)
		return lua_tolstring(myState, i, &size);

	// object on stack is not a string, convert it to one.
	Value val;
	get(i, val);
	String s = val.getString();
	const_cast<Args*>(this)->push(Value(s));
	const_cast<Args*>(this)->replace((i<0) ? (i-1) : i);
	return getString(i, size);
}

double
Args::getNumber(int32_t i) const
{
	if (lua_type(myState, i) == LUA_TNUMBER)
		return lua_tonumber(myState, i);

	// object on stack is not a number, convert it to one.
	Value val;
	get(i, val);
	if (val.isUndefined()) {
		return M_NAN;
	}

	double d = val.getNumber();
	const_cast<Args*>(this)->push(d);
	const_cast<Args*>(this)->replace((i<0) ? (i-1) : i);
	return getNumber(i);
}

void*
Args::getUserData(int32_t i) const
{
	return lua_touserdata(myState, i);
}

int32_t
Args::getNum() const
{
	return lua_gettop(myState);
}

int32_t
Args::ref()
{
	int32_t i = luaL_ref(myState, LUA_REGISTRYINDEX);
	return i;
}

void
Args::unref(int32_t r)
{
	luaL_unref(myState, LUA_REGISTRYINDEX, r);
}

void
Args::pushRef(int32_t r)
{
	lua_rawgeti(myState, LUA_REGISTRYINDEX, r);
}

int32_t
Args::weakref()
{
	pushProperty("__weakRefTable");
	if (!isTable(-1)) {
		pop();
		createTable();
		push("v");
		setProperty("__mode", -2, true);
		dup(-1);
		setMetatable(-2);
		dup(-1);
		setProperty("__weakRefTable");
	}
	insert(-2);
	int32_t i = luaL_ref(myState, -2);
	pop();
	return i;
}

void
Args::weakunref(int32_t r)
{
	pushProperty("__weakRefTable");
	if (!isTable(-1)) {
		pop();
		return;
	}
	
	luaL_unref(myState, -1, r);
	pop();
}

void
Args::pushWeakRef(int32_t r)
{
	pushProperty("__weakRefTable");
	if (!isTable(-1)) {
		pop();
		push();
		return;
	}
	
	lua_rawgeti(myState, -1, r);
	remove(-2);
}

bool
Args::isEqual(const char* s, int32_t i) const
{
	lua_pushstring(myState, s);
	bool r = lua_rawequal(myState, -1, (i<0) ? (i-1) : i) != 0;
	lua_pop(myState, 1);
	return r;
}

bool
Args::isEqual(int32_t i1, int32_t i2, bool raw) const
{
	if (raw)
		return lua_rawequal(myState, i1, i2) != 0;
	else
		return lua_equal(myState, i1, i2) != 0;
}

void
Args::setTable(int32_t i, bool raw)
{
	if (raw)
		lua_rawset(myState, i);
	else
		lua_settable(myState, i);
}

void
Args::setMetatable(int32_t i)
{
	lua_setmetatable(myState, i);
}

void
Args::pushMetatable(int32_t i)
{
	lua_getmetatable(myState, i);
}

int32_t
Args::getTableSize(int32_t i)
{
	return (int32_t) lua_objlen(myState, i);
}

void
Args::push(lua_CFunction f, int32_t nupvalues)
{
	lua_pushcclosure(myState, f, nupvalues);
}

void
Args::pushProperty(const char* s)
{
	lua_getfield(myState, LUA_GLOBALSINDEX, s);
}

void
Args::pushProperty(int32_t index)
{
	lua_rawgeti(myState, LUA_GLOBALSINDEX, index);
}

void
Args::push(void* u)
{
	lua_pushlightuserdata(myState, u);
}

void
Args::push(double d)
{
	lua_pushnumber(myState, d);
}

void
Args::push(bool b)
{
	lua_pushboolean(myState, b);
}

void
Args::push(const char* s, int32_t len)
{
	if (len < 0) {
		lua_pushstring(myState, s);
	}
	else {
		lua_pushlstring(myState, s, (size_t) len);
	}
}

void
Args::push()
{
	lua_pushnil(myState);
}

void
Args::pushProperty(const char*s, int32_t i, bool raw)
{
	if (raw) {
		lua_pushstring(myState, s);
		lua_rawget(myState, (i<0) ? (i-1) : i);
	}
	else {
		lua_getfield(myState, i, s);
	}
}

void
Args::pushProperty(int32_t index, int32_t i)
{
	lua_rawgeti(myState, i, index);
}

// key is on TOS
void
Args::pushTable(int32_t i, bool raw)
{
	if (raw)
		lua_rawget(myState, i);
	else
		lua_gettable(myState, i);
}

// for these calls the value to set is on TOS
void
Args::setProperty(const char* s)
{
	// value to set is on TOS
	lua_setfield(myState, LUA_GLOBALSINDEX, s);
}

void
Args::setProperty(int32_t index)
{
	// value to set is on TOS
	lua_rawseti(myState, LUA_GLOBALSINDEX, index);
}

void
Args::setProperty(const char* s, int32_t i, bool raw)
{
	// value to set is on TOS
	if (raw) {
		lua_pushstring(myState, s);
		lua_insert(myState, -2);
		lua_rawset(myState, (i<0) ? (i-1) : i);
	}
	else {
		lua_setfield(myState, i, s);
	}
}

void
Args::setProperty(int32_t index, int32_t i)
{
	// value to set is on TOS
	lua_rawseti(myState, i, index);
}


void	Args::pop(uint32_t n)					{ lua_pop(myState, (int) n); }
void	Args::dup(int32_t i)					{ lua_pushvalue(myState, (int) i); }
void	Args::remove(int32_t i)					{ lua_remove(myState, (int) i); }
void	Args::replace(int32_t i)				{ lua_replace(myState, (int) i); }
void	Args::insert(int32_t i)					{ lua_insert(myState, (int) i);	}
bool	Args::isNil(int32_t i) const			{ return lua_isnil(myState, i) != 0; }
bool	Args::isTable(int32_t i) const			{ return lua_istable(myState, i) != 0; }
bool	Args::isLightUserData(int32_t i) const	{ return lua_type(myState, i) == LUA_TLIGHTUSERDATA; }
bool	Args::isUserData(int32_t i)	const		{ return lua_type(myState, i) == LUA_TUSERDATA; }
bool	Args::isFunction(int32_t i) const		{ return lua_isfunction(myState, i) != 0; }
bool	Args::isString(int32_t i) const			{ return lua_type(myState, i) == LUA_TSTRING; }
bool	Args::isNumber(int32_t i) const			{ return lua_type(myState, i) == LUA_TNUMBER; }
bool	Args::isBoolean(int32_t i) const		{ return lua_type(myState, i) == LUA_TBOOLEAN; }
void	Args::createTable()						{ lua_newtable(myState); }
void*	Args::createUserData(size_t size)		{ return lua_newuserdata(myState, size); }
void	Args::concat(int32_t n)					{ lua_concat(myState, n); }
int32_t	Args::next(int32_t i)					{ return lua_next(myState, i); }
void	Args::pushWhere(int32_t level) const	{ luaL_where(myState, level); }
void	Args::setfenv(int32_t i)				{ lua_setfenv(myState, i); }
void	Args::pushfenv(int32_t i)				{ lua_getfenv(myState, i); }

int32_t
Args::call(int32_t nargs, int32_t nresults, int32_t errfunc)
{
	return lua_pcall(myState, nargs, nresults, errfunc);
}

bool
Args::loadString(const char* s, const char* name)
{
	return luaL_loadbuffer(myState, s, strlen(s), name) != 0;
}

int32_t
Args::getUpValueIndex(int32_t i)
{
	return lua_upvalueindex(i);
}

void
Args::error()
{
	pushWhere(1);
	insert(-2);
	concat(2);
	lua_error(myState);
}

void
Args::argerror(int32_t narg, const char *extramsg)
{
	luaL_argerror(myState, narg, extramsg);
}

bool
Args::isCallable(int32_t i)
{
	// make sure we have a valid function
	bool callable = true;
	if (!isFunction(i)) {
		// see if it has a __call method
		if (!isTable(i) && !isUserData(i)) {
			callable = false;
		}
		else {
			pushMetatable(i);
			if (!isTable(-1)) {
				callable = false;
			}
			else {
				pushProperty("__call", -1);
				if (!isFunction(-1)) {
					callable = false;
				}
				pop();
			}
			pop();
		}
	}

	return callable;
}

static bool
iswhitespace(unsigned char c)
{
	return ::isspace(c) || c == ',';
}

static const char*
skipwhitespace(const char* s)
{
	while (iswhitespace(*s))
		++s;
	return s;
}

static int getHexDigit(char c)
{
	if (!isxdigit(c))
		return -1;
	if (c >= 'a')
		return (int) (c-'a'+10);
	if (c >= 'A')
		return (int) (c-'A'+10);
	return (int) (c-0x30);
}

void
Args::parseString(const String& text)
{
	// Parse the text and return with a table containing the results on TOS.
	// String can start with whitespace, which is ignored. Whitespace includes 
	// commas. Text can contain strings, numbers or boolean values separated 
	// by whitespace Text can end with more whitespace. If an element is not 
	// string nor number nor boolean, store it as an "expression". This is stored 
	// as a table containing a single string value in a property called "expr".
	
	createTable();
	const char* p = skipwhitespace(text.getString());
	int32_t i = 1;

	while (*p != '\0') {
		// scan for number, string or boolean
		if (*p == '"' || *p == '\'') {
			// we have a string
			char endchar = *p++;
			const char* s = p;
			while (*p != endchar) {
				if (*p == '\\') {
					// skip a quoted character
					p++;
				}
				else if (*p == '\0') {
					push("no closing quote on string");
					error();
					return;
				}
				p++;
			}
			push(String(s, (int32_t) (p-s)));
			setProperty(i++, -2);
			p++;
		}
		else if (*p == '(') {
			// we have an expression
			const char* s = p++;
			int level = 0;

			while (1) {
				if (*p == '(') {
					// increase level
					level++;
				}
				else if (*p == ')') {
					// decrease level
					if (level-- == 0) {
						break;
					}
				}
				else if (*p == '\0') {
					push("no closing parenthesis on expression");
					error();
					return;
				}
				else if (*p == '"' || *p == '\'') {
					// skip past the string
					char endchar = *p++;
					while (*p != endchar) {
						if (*p == '\\') {
							// skip a quoted character
							p++;
						}
						else if (*p == '\0') {
							push("no closing quote on string");
							error();
							return;
						}
						p++;
					}
				}
				p++;
			}

			// store this as an expression
			p++;
			createTable();
			push(String(s, (int32_t) (p-s)));
			setProperty("expr", -2);
			setProperty(i++, -2);
		}
		else if (*p == '#') {
			// check for number formats
			//
			// Allowable formats are:
			//		#rgb			- 1 hex digit for r,g,b (0-F)
			//		#rrggbb			- 2 hex digits for r,g,b (00-FF)
			//		rgb(r,g,b)		- 4 numeric values for rgba (0-1)
			//		rgba(r,g,b,a)	- 4 numeric values for rgba (0-1)
			//		<color string>	- a w3c color  name
			
			// get text up to the next whitespace
			const char* s = p;
			while (!iswhitespace(*p) && *p != '\0') ++p;
			String str(s, (int32_t) (p-s));
			
			int r1,r2,g1,g2,b1,b2;
			
			if (str.length() == 4) {
				r1 = getHexDigit(str[1]); r2 = r1;
				g1 = getHexDigit(str[2]); g2 = g1;
				b1 = getHexDigit(str[3]); b2 = b1;
			}
			else if (str.length() == 7) {
				r1 = getHexDigit(str[1]); r2 = getHexDigit(str[2]);
				g1 = getHexDigit(str[3]); g2 = getHexDigit(str[4]);
				b1 = getHexDigit(str[5]); b2 = getHexDigit(str[6]);
			}
			else {
				push("invalid hex color length");
				error();
				return;
			}

			if (r1<0 || r2<0 || g1<0 || g2<0 || b1<0 || b2<0) {
				push("invalid hex color digit");
				error();
				return;
			}
			
			push(Value((float) ((r1*16)+r2)/255));
			setProperty(i++, -2);
			push(Value((float) ((g1*16)+g2)/255));
			setProperty(i++, -2);
			push(Value((float) ((b1*16)+b2)/255));
			setProperty(i++, -2);
		}
		else {
			// get text up to the next whitespace
			const char* s = p;
			while (!iswhitespace(*p) && *p != '\0') ++p;

			String str(s, (int32_t) (p-s));
			if (str == "false") {
				push(Value(false));
				setProperty(i++, -2);
			}
			else if (str == "true") {
				push(Value(true));
				setProperty(i++, -2);
			}
			else {
				uint32_t next;
				double d = str.toDouble(next);
				if (str[next] != '\0') {
					// just store this as an expression
					createTable();
					push(str);
					setProperty("expr", -2);
					setProperty(i++, -2);
				}
				else {
					push(d);
					setProperty(i++, -2);
				}
			}
		}

		p = skipwhitespace(p);
	}
}

