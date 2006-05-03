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

#include <float.h>
#include <time.h>

extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
}

#include "Fusion.h"
#include "FusionBasic.h"
#include "FusionDataStream.h"
#include "FusionEngine.h"
#include "FusionString.h"
#include "FusionArgs.h"
#include "FusionValue.h"
#include "FusionObject.h"
#include "FusionArray.h"
#include "FusionMath.h"
#include "FusionDate.h"
#include "FusionFile.h"
#include "FusionILogger.h"
#include "FusionVec2f.h"

#include "initFusionLua.inc"

//#define DEBUG_LEAKS

Fusion::tlskey_t	Fusion::Engine::mygTLSKey = TLS_NOKEY;

// Global Lua functions
static int _gcFusion(lua_State* L)
{
	// stack: table
	lua_getfield(L, -1, "__fusion");
	Fusion::Engine** engine = static_cast<Fusion::Engine**>(lua_touserdata(L, -1));
	if (engine != NULL) {
		(*engine)->unref();
	}
	lua_pop(L, 2);
	return 0;
}

static const luaL_reg fusionlib[] = {
	{"print", Fusion::Engine::print},
	{"log", Fusion::Engine::log},
	{"debugBreak", Fusion::Engine::debugBreak},
	{"parseInt", Fusion::Engine::parseInt},
	{"parseFloat", Fusion::Engine::parseFloat},
	{"isNaN", Fusion::Engine::isNaN},
	{"isFinite", Fusion::Engine::isFinite},
	{"__gc", _gcFusion },
	{NULL, NULL}
};

// Exported function
extern "C" {
	FUSION_EXPORT int luaopen_luafusion (lua_State *L) {
		// make sure we have a good random seed
		srand((unsigned int)time(NULL));

		// make functions global
		lua_pushvalue(L, LUA_GLOBALSINDEX);
		luaL_register(L, NULL, fusionlib);

		// register functions
		luaL_register(L, "fusion", fusionlib);

		// TOS now has new table
		lua_pushvalue(L, -1);
		lua_setfield(L, -2, "__index");
		lua_pushvalue(L, -1);

		// we need a userdata to hold a pointer to the engine
		// so we can put an __gc metamethod on it to delete
		// the engine when we are done.
		Fusion::Engine* engine = new Fusion::Engine(L);
		engine->ref();
		void* ud = lua_newuserdata(L, sizeof(Fusion::Engine*));
		*((Fusion::Engine**) ud) = engine;

		// make the fusion table the metatable, because it has a __gc metamethod
		lua_pushvalue(L, -2);
		lua_setmetatable(L, -2);

		// and put a pointer to the ud in the table
		lua_setfield(L, -2, "__fusion");
		return 1;
	}
}

using namespace Fusion;

// This is just like print, except that it expects the first 2 params to 
// be strings. The first is the log level and the second is the subsystem.
int
Engine::log(lua_State *L) {
	String str;

	int n = lua_gettop(L);  /* number of arguments */
	if (n < 2) {
		lua_settop(L,0);
		return 0;
	}

	const char* levelString = lua_tostring(L, 1);
	const char* moduleString = lua_tostring(L, 2);

	// module should be 6 chars
	char module[7] = "      ";
	size_t len = strlen(moduleString);
	memcpy(module, moduleString, (len > 6) ? 6 : len);

	// get level enum
	LogLevelType level = L_INFO;
	if (strcmp(levelString, "OFF") == 0)			level = L_OFF;
	else if (strcmp(levelString, "ERROR") == 0)		level = L_ERROR;
	else if (strcmp(levelString, "WARNING") == 0)	level = L_WARNING;
	else if (strcmp(levelString, "INFO") == 0)		level = L_INFO;
	else if (strcmp(levelString, "DEBUG") == 0)		level = L_DEBUG;
	else if (strcmp(levelString, "REPORT") == 0)	level = L_REPORT;

	int i;
	lua_getglobal(L, "tostring");
	for (i=3; i<=n; i++) {
		const char *s;
		lua_pushvalue(L, -1);  /* function to be called */
		lua_pushvalue(L, i);   /* value to print */
		lua_call(L, 1, 1);
		s = lua_tostring(L, -1);  /* get result */
		if (s == NULL)
			return luaL_error(L, "`tostring' must return a string to `print'");
		str += String(s);
		lua_pop(L, 1);  /* pop result */
	}

	IEngine::getIEngine()->log(level,module,str);
	return 0;
}

int
Engine::print (lua_State *L) {
	String str;

	int n = lua_gettop(L);  /* number of arguments */
	int i;
	lua_getglobal(L, "tostring");
	for (i=1; i<=n; i++) {
		const char *s;
		lua_pushvalue(L, -1);  /* function to be called */
		lua_pushvalue(L, i);   /* value to print */
		lua_call(L, 1, 1);
		s = lua_tostring(L, -1);  /* get result */
		if (s == NULL)
			return luaL_error(L, "`tostring' must return a string to `print'");
		str += String(s);
		lua_pop(L, 1);  /* pop result */
	}

	//str += L"\n";
	// escape out any formatting chars
	String tmp;

	while (1) {
		int32_t i = str.first('%');
		if (i < 0)
			break;
		tmp += str.getSubString(0,i);
		tmp += "%";
		str = str.getSubString(i+1);
	}

	if (!tmp.isEmpty()) {
		tmp += str;
		str = tmp;
	}

	IEngine::getIEngine()->log(L_INFO,"lua   ",str);
	return 0;
}

int
Engine::debugBreak(lua_State *L)
{
	double n = lua_tonumber(L,1);
	const char* s = lua_tostring(L,2);
	IEngine::getIEngine()->log(L_INFO,"lua   ","debug break(%d):%hs", (int) n, s);

	// this switch statement allows you to set breakpoints
	int dummy;
	switch((int) n) {
		case 0: dummy = 0; break;
		case 1: dummy = 0; break;
		case 2: dummy = 0; break;
		case 3: dummy = 0; break;
		case 4: dummy = 0; break;
		case 5: dummy = 0; break;
		case 6: dummy = 0; break;
		case 7: dummy = 0; break;
		case 8: dummy = 0; break;
		case 9: dummy = 0; break;
	}

	lua_settop(L, 0);
	return 0;
}

int
Engine::parseInt(lua_State *L)
{
	// stack: string, radix
	// return: number
	Args args(L);
	String s(args.getString(1));
	int32_t radix = (int32_t) args.getNumber(2);
	double num = M_NAN;
	if (radix == 0 || (radix >=2 && radix <= 36)) {
		uint32_t next;
		num = (double) s.toInt32(next, radix);
		if (next == 0)
			num = M_NAN;
	}
	args.pop(2);
	args.push(num);
	return 1;
}

int
Engine::parseFloat(lua_State *L)
{
	// stack: string
	// return: number
	Args args(L);
	String s(args.getString(1));
	uint32_t next;
	double num = s.toDouble(next);
	if (next == 0)
		num = M_NAN;

	args.pop(1);
	args.push(num);
	return 1;
}

int
Engine::isNaN(lua_State *L)
{
	// stack: number
	// return: bool
	Args args(L);
	double num = args.getNumber(1);
	args.pop(1);
	args.push(IS_NAN(num));
	return 1;
}

int
Engine::isFinite(lua_State *L)
{
	// stack: number
	// return: bool
	Args args(L);
	double num = args.getNumber(1);
	args.pop(1);
	args.push(num != M_INF && num != M_MINUS_INF);
	return 1;
}

static int
_next(lua_State *L)
{
	Args args(L);
	if (!Object::isObject(args, 1)) {
		if (!lua_istable(L, 1)) {
			IEngine::getIEngine()->log(L_ERROR,"lua   ","bad argument #1 to next (must be table or Fusion Object)");
			return 0;
		}
	}
	else {
		// replace the Fusion object with the table
		if (!args[1].isObject()) {
			assert(0);
			return 0;
		}
		args.pushfenv(1);
		args.replace(1);
	}

	// handle like the normal one
	lua_settop(L, 2);  /* create a 2nd argument if there isn't one */
	if (lua_next(L, 1)) {
		return 2;
	}
	else {
		lua_pushnil(L);
		return 1;
	}
}

static int
_inext(lua_State *L)
{
	Args args(L);
	if (!Object::isObject(args, 1)) {
		if (!lua_istable(L, 1)) {
			IEngine::getIEngine()->log(L_ERROR,"lua   ","bad argument #1 to inext (must be table or Fusion Object)");
			return 0;
		}
	}

	// handle like Lua
	int32_t i = args[2].getInt32();
	i++;  /* next value */
	if (Object::isObject(args, 1)) {
		if ((int32_t) args[1].getNum() <= i) {
			return 0;
		}

		// replace the Fusion object with the table
		args.pushfenv(1);
		args.replace(1);
		args.push(i);
		args.pushProperty(i, 1);
		return 2;
	}

	lua_pushinteger(L, i);
	lua_rawgeti(L, 1, i);
	return (lua_isnil(L, -1)) ? 0 : 2;
}

int
Engine::pairs(lua_State *L)
{
	// stack:obj
	// type can be a Lua table or an Emma object
	Args args(L);
	if (!Object::isObject(args, 1)) {
		if (!args.isTable(1)) {
			IEngine::getIEngine()->log(L_ERROR,"lua   ","bad argument #1 to pairs (must be table or Fusion Object)");
			return 0;
		}
	}

	// handle it like the normal one
	lua_pushvalue(L, lua_upvalueindex(1));  /* return generator, */
	lua_pushvalue(L, 1);					/* state, */
	lua_pushnil(L);							/* and initial value */
	return 3;
}

int
Engine::ipairs(lua_State *L)
{
	// stack:obj
	// type can be a Lua table or an Emma object
	Args args(L);
	if (!Object::isObject(args, 1)) {
		if (!args.isTable(1)) {
			IEngine::getIEngine()->log(L_ERROR,"lua   ","bad argument #1 to ipairs (must be table or Fusion Object)");
			return 0;
		}
	}

	// handle it like the normal one, except that for Object, the initial index is -1
	// so we can iterate from 0 to n-1
	lua_pushvalue(L, lua_upvalueindex(1));  /* return generator, */
	lua_pushvalue(L, 1);					/* state, */
	lua_pushinteger(L, Object::isObject(args, 1) ? -1 : 0);
	return 3;
}

static int
_primitiveValueOf(lua_State* L)
{
	return 1;
}

static int
_primitiveToString(lua_State* L)
{
	Args args(L);
	Value val = args[-1];
	args.push(val.getString().getString());
	return 1;
}

// Function which gets called whenever you try to get a property of a primitive value
static int
_primitiveIndex(lua_State* L)
{
	String prop = lua_tostring(L,-1);
	if (prop == "valueOf") {
		lua_pushcfunction(L, _primitiveValueOf);
		return 1;
	}
	else if (prop == "toString") {
		lua_pushcfunction(L, _primitiveToString);
		return 1;
	}
		
	return 0;
}

Engine::Engine(lua_State* L) :
	myState(L),
	myLogger(NULL),
	myRefCount(0)
{
	// do TLS init
	setThreadOwner(true);

	// replace the pairs and ipairs global functions
	lua_pushcfunction(L, _next);
	lua_pushcclosure(L, pairs, 1);
	lua_setfield(L, LUA_GLOBALSINDEX, "pairs");

	lua_pushcfunction(L, _inext);
	lua_pushcclosure(L, ipairs, 1);
	lua_setfield(L, LUA_GLOBALSINDEX, "ipairs");

	// add properties from ECMAScript
	setProperty("NaN", M_NAN);
	setProperty("Infinity", M_INF);
	setProperty("undefined", Value());

	// create a table to use as the metatable for primitive types (number, string, boolean)
	lua_newtable(L);						// t
	lua_pushcfunction(L, _primitiveIndex);	// t,func
	lua_setfield(L, -2, "__index");			// t
	lua_pushnumber(L, 0);					// t,0
	lua_pushvalue(L, -2);					// t,0,t
	lua_setmetatable(L, -2);				// t,0
	lua_pop(L, 1);							// t
	lua_pushstring(L, "");					// t,""
	lua_pushvalue(L, -2);					// t,"",t
	lua_setmetatable(L, -2);				// t,""
	lua_pop(L, 1);							// t
	lua_pushboolean(L, true);				// t,true
	lua_pushvalue(L, -2);					// t,true,t
	lua_setmetatable(L, -2);				// t,true
	lua_pop(L, 2);

	// instantiate the base protos
	registerGlobalObject("Object", Object::newClassObject());
	registerGlobalObject("Array", Array::newClassObject());
	registerGlobalObject("Math", Math::newClassObject());
	registerGlobalObject("Date", Date::newClassObject());
	registerGlobalObject("File", File::newClassObject());
	
	// instantiate light object protos
	Args args(L);
	Vec2f::create(args, 0);
	args.setProperty("Vec2f");
	Vec3f::create(args, 0);
	args.setProperty("Vec3f");
	Vec4f::create(args, 0);
	args.setProperty("Vec4f");
	Rotation::create(args, 0);
	args.setProperty("Rotation");
	Color3f::create(args, 0);
	args.setProperty("Color3f");
	Color4f::create(args, 0);
	args.setProperty("Color4f");

	// put a wide open ACL entry in and let the higher level logic tighten it up
	addACLEntry("", ACL_ALLOW|ACL_READ|ACL_WRITE|ACL_EXEC|ACL_RENAME|ACL_REMOVE|ACL_DIR);

	// Now load the init.lua file
	DataStream ds;
	String s(::initFusionLua);

	Value val;

	if (ds.openString(s)) {
		load(&ds, val, Value(), "@initFusion.lua");
		ds.close();
	}
}

Engine::~Engine()
{	
	Value retval;
	callProperty("finalize", retval);
}

void
Engine::registerGlobalObject(const char* name, Object* obj)
{
	setProperty(name, obj);
	if (obj != NULL)
		obj->unref();
}

IObject*
Engine::createObject(const String& name) const
{
	Args args(myState);
	return createObject(name, args, 0);
}

IObject*
Engine::createObject(const String& name, const Value& val) const
{
	Args args(myState);
	args.push(val);
	return createObject(name, args, 1);
}

IObject*
Engine::createObject(const String& name, Args& args, int32_t nargs) const
{
	Value val;
	if (NOTFOUND == callProperty(name, val, args, nargs)) {
		IEngine::getIEngine()->log(L_ERROR,"engine","Can't create object: '%hs' does not exist", name.getString());
		return NULL;
	}

	// ref the object here so it doesn't go away when the Value does
	Object* obj = dynamic_cast<Object*>(val.getObject());
	if (obj != NULL)
		obj->ref();
	return obj;
}

ResultType
Engine::setProperty(const Id& id, const Value& val)
{
	Args args(myState);
	args.push(val);
	if (id.isString()) {
		args.setProperty(id.getBuffer());
	}
	else {
		args.setProperty(id.getInt());
	}
	return OK;
}

ResultType
Engine::getProperty(const Id& id, Value& val) const
{
	Args args(myState);
	if (id.isString()) {
		args.pushProperty(id.getBuffer());
	}
	else {
		args.pushProperty(id.getInt());
	}
	args.get(-1, val);
	args.pop();
	return OK;
}

ResultType
Engine::callValue(const Value& func, Value& retval) const
{
	Args args(myState);
	return callValue(func, retval, args, 0);
}

ResultType
Engine::callValue(const Value& func, Value& retval, const Value& val) const
{
	Args args(myState);
	args.push(val);
	return callValue(func, retval, args, 1);
}

ResultType
Engine::callValue(const Value& val, Value& retval, Args& args, int32_t nargs) const
{
	if (val.isFunction() || val.isUserData() || val.isTable() || val.isObject()) {
		args.push(val);
	}
	else if (val.isString()) {
		int err = args.loadString(val.getString(), "Engine::callValue");
		if (err != 0) {
			Value v;
			args.get(-1, v);
			args.pop();
			IEngine::getIEngine()->log(L_ERROR,"lua   ","parse error:%s", v.getString().getString());
			return FAILED;
		}
	}
	else
		return FAILED;

	// f is now at TOS, move it down before the args
	args.insert(-(nargs+1));
	return doCall("", args, nargs, retval);
}

ResultType
Engine::callProperty(const Id& id, Value& retval) const
{
	Args args(myState);
	return callProperty(id, retval, args, 0);
}

ResultType
Engine::callProperty(const Id& id, Value& retval, const Value& val) const
{
	Args args(myState);
	args.push(val);
	return callProperty(id, retval, args, 1);
}

ResultType
Engine::callProperty(const Id& id, Value& retval, Args& args, int32_t nargs) const
{
	if (id.isString()) {
		args.pushProperty(id.getBuffer());
	}
	else {
		args.pushProperty(id.getInt());
	}

	// f is now at TOS, move it down before the args
	args.insert(-(nargs+1));
	return doCall(id, args, nargs, retval);
}

ResultType
Engine::doCall(const Id& id, Args& args, int32_t nargs, Value& retval)
{
	// make sure we have a valid function
	if (!args.isCallable(-1-nargs)) {
		args.pop(nargs+1);
		return NOTFOUND;
	}

	int err = args.call(nargs, 1);
	if (err == 0) {
		args.get(-1, retval);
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
		IEngine::getIEngine()->log(L_ERROR,"engine","calling function:%hs", 
						errval.getString().getString());
	}
	else {
		IEngine::getIEngine()->log(L_ERROR,"engine","calling property '%hs':%hs", 
						prop.getString(), errval.getString().getString());
	}

	retval.setValue();
	return FAILED;
}

// Lua loading interface. Can load from a string or a file
class LuaLoadString {
public:
	const char *s;
	size_t size;
};

class LuaLoadDataStream {
public:
	DataStream* ds;
	char buf[4096];
};

static const char *
luaChunkreaderString(lua_State *L, void *ud, size_t *size)
{
	LuaLoadString *ls = (LuaLoadString *) ud;
	if (ls->size == 0)
		return NULL;
	*size = ls->size;
	ls->size = 0;
	return ls->s;
}

static const char *
luaChunkreaderDataStream(lua_State *L, void *ud, size_t *size)
{
	LuaLoadDataStream *ds = (LuaLoadDataStream *) ud;
	*size = ds->ds->read(ds->buf, sizeof(ds->buf));
	return ds->buf;
}

static ResultType
_eval(lua_State* L, lua_Chunkreader reader, void* data, Value& val, const Value& env, const Value& self, const char* name, bool showError)
{
	Args args(L);

	int err = lua_load(L, reader, data, name);
	if (err != 0) {
		Value v;
		args.get(-1, v);
		args.pop();
		if (showError) {
			IEngine::getIEngine()->log(L_ERROR,"lua   ","parse error:%s", v.getString().getString());
			String line = args.getWhere(1);
			if (!line.isEmpty()) {
				IEngine::getIEngine()->log(L_ERROR,"lua   ","    called from:%s", line.getString());
			}
		}
		return FAILED;
	}

	// set env as the environment obj
	if (env.isTable() || env.isObject() || env.isUserData()) {
		args.push(env);
		args.setfenv(-2);
	}

	args.push(self);
	err = args.call(1,1);

	if (err != 0) {
		Value v;
		args.get(-1, v);
		args.pop();
		IEngine::getIEngine()->log(L_ERROR,"engine","eval error:%s", v.getString().getString());
		String line = args.getWhere(1);
		if (!line.isEmpty()) {
			IEngine::getIEngine()->log(L_ERROR,"lua   ","    called from:%s", line.getString());
		}
		return OK;
	}

	args.get(-1, val);
	args.pop();
	return OK;
}

ResultType
Engine::eval(const char* str, Value& val, const Value& env, const Value& self, const char* name, bool showError)
{
	LuaLoadString ls;
	ls.s = str;
	ls.size = strlen(str);
	return _eval(myState, luaChunkreaderString, &ls, val, env, self, name, showError);
}

bool
Engine::load(const String& filename, Value& val, const Value& env, const char* name)
{
	DataStream ds;
	ds.open(filename);
	return load(&ds, val, env, name);
}

bool
Engine::load(DataStream* ds, Value& val, const Value& env, const char* name)
{
	LuaLoadDataStream* lds = new LuaLoadDataStream;
	lds->ds = ds;

	if (name == NULL || name[0] == '\0') {
		String fn = String(L"@");
		fn += ds->getFileName();
		_eval(myState, luaChunkreaderDataStream, lds, val, env, Value(), String(fn).getString(), true);
	}
	else {
		_eval(myState, luaChunkreaderDataStream, lds, val, env, Value(), name, true);
	}

	delete lds;
	return true;
}

void
Engine::log(LogLevelType level, const char* module, const char* fmt, ... )
{
	va_list	arglist;
	va_start(arglist, fmt);
	if (myLogger == NULL) {
		String strLevel = "????";

		switch (level)
		{
			case L_ERROR : strLevel = "ERR!"; break;
			case L_WARNING : strLevel = "Warn"; break;
			case L_INFO : strLevel = "info"; break;
			case L_DEBUG : strLevel = "dbug"; break;
			default: assert(0);	break;
		}

		// make sure module is 6 chars
		char strModule[7] = "      ";
		if (module != NULL) {
			for (uint32_t i = 0; i < 6; ++i) {
				if (module[i] == '\0') {
					break;
				}
				strModule[i] = module[i];
			}
		}

		// now format the string
		String str = String::format("%s:%s: ", strLevel.getString(), strModule);
		str += String::vformat(fmt, arglist);
		fprintf(stderr, str.getString());
		if ( str[str.getLength()-1] != '\n' ) {
			fprintf(stderr, "\n");
		}

		Basic::print(str.getString());
		Basic::print("\n");
	}
	else {
		myLogger->log(level, module, fmt, arglist);
	}

	va_end(arglist);
}

IEngine*
IEngine::getIEngine()
{
	return Engine::getIEngine();
}

void
IEngine::setIEngine(IEngine* e)
{
	return Engine::setIEngine(e);
}

void
Engine::addACLEntry(const String& path, uint32_t perm)
{
	ACLEntry& e = myACL.append();
	e.path = path;
	e.perm = perm;
}

void
Engine::removeACLEntry(const String& path, uint32_t perm)
{
	for (uint32_t i = 0; i < myACL.getNum(); ++i) {
		ACLEntry& e = myACL[i];
		if (e.path == path && e.perm == perm) {
			myACL.removeIndex(i);
			break;
		}
	}
}

void
Engine::clearACL()
{
	myACL.clear();
}

bool
Engine::isACLAllowed(const String filename, uint32_t perm, String& approvedPath)
{
	// always allow http access
	if (filename.getSubString(0, 4) == "http:" || filename.getSubString(0, 5) == "https:") {
		approvedPath = filename;
		return true;
	}

	// never allow an empty string
	if (filename.getLength() == 0) {
		return false;
	}

	// make sure filename is a full path name.
	String path;

	if (filename[0] != '/' && filename[0] != '\\' && filename[1] != ':') {
		path = Basic::getcwd();
		if (path[path.getLength()-1] != '/' && path[path.getLength()-1] != '\\') {
			path += "/";
		}
		path += filename;
		path = path.resolveFileName("");
	}
	else {
		path = filename;
	}

	// clear the allow bit
	perm &= ~ACL_ALLOW;

	for (uint32_t i = 0; i < myACL.getNum(); ++i) {
		ACLEntry& e = myACL[i];
		if ((e.perm & perm) == perm) {
			if (e.path.getLength() == 0 || strncmp(path.getString(), e.path.getString(), e.path.getLength()) == 0) {
				if ((e.perm & ACL_ALLOW) != 0) {
					approvedPath = path;
					return true;
				}
				else {
					return false;
				}
			}
		}
	}

	return false;
}
