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
#include "FusionColor.h"
#include "FusionILogger.h"
#include "FusionVec2f.h"
#include "FusionXML.h"
#include "FusionFloatArray.h"

//#define DEBUG_LEAKS
//#define INIT_FROM_FILE

#ifndef INIT_FROM_FILE
#include "initFusion.h"
#endif

using namespace Fusion;

Fusion::tlskey_t	Engine::mygTLSKey = TLS_NOKEY;

ResultType
Engine::initializeClass()
{
	return OK;
}

ResultType
Engine::finalizeClass()
{
	return OK;
}

int
Engine::load(lua_State *L)
{
	// stack:engine,filename or engine,File
	Args args(L);
	Engine* engine = dynamic_cast<Engine*>(args[1].getObject());
	if (engine == NULL)
		return 0;
	
	Value val = args[2];
	if (val.isString()) {
		// filename
		Value retval;
		String name = "@";
		name += val.getString();
		if (engine->load(val.getString(), retval, engine, name)) {
			args.push(retval);
			return 1;
		}
		
		return 0;
	}
	else {
		File* file = dynamic_cast<File*>(val.getObject());
		if (file == NULL)
			return 0;
		
		Value retval;
		String name = "@";
		name += file->getDataStream()->getFileName();
		if (engine->load(file->getDataStream(), retval, engine, name)) {
			args.push(retval);
			return 1;
		}
	}
	
	return 0;
}
		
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

	Engine::getEngine()->log(level,module,str);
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

	Engine::getEngine()->log(L_INFO,"lua   ",str);
	return 0;
}

int
Engine::debugBreak(lua_State *L)
{
	double n = lua_tonumber(L,1);
	const char* s = lua_tostring(L,2);
	Engine::getEngine()->log(L_INFO,"lua   ","debug break(%d):%hs", (int) n, s);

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

int
Engine::resolveFileName(lua_State *L)
{
	// stack: filename,filebase
	// return: string
	Args args(L);
	String filename = args.getString(1);
	String filebase = args.getString(2);
	filename = filename.resolveFileName(filebase);
	args.pop(2);
	args.push(filename);
	return 1;
}

static int
_next(lua_State *L)
{
	Args args(L);
	if (!Object::isObject(args, 1)) {
		if (!lua_istable(L, 1)) {
			Engine::getEngine()->log(L_ERROR,"lua   ","bad argument #1 to next (must be table or Fusion Object)");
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
			Engine::getEngine()->log(L_ERROR,"lua   ","bad argument #1 to inext (must be table or Fusion Object)");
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
			Engine::getEngine()->log(L_ERROR,"lua   ","bad argument #1 to pairs (must be table or Fusion Object)");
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
			Engine::getEngine()->log(L_ERROR,"lua   ","bad argument #1 to ipairs (must be table or Fusion Object)");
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

// lifted from Lua to support xmlLoader
static const char *pushnexttemplate (lua_State *L, const char *path)
{
	// skip separators
	while (*path == *LUA_PATHSEP)
		path++;
	
	// no more templates
	if (*path == '\0')
		return NULL;

	// find next separator
	const char* l = strchr(path, *LUA_PATHSEP);
	if (l == NULL)
		l = path + strlen(path);
	lua_pushlstring(L, path, l - path);  /* template */
	return l;
}

// the function returned by xmlLoader
static int _xmlLoadFunc(lua_State* L)
{
	// function has an upvalue storing the actual object to be returned
	Args args(L);
	args.push(args[Args::getUpValueIndex(1)]);
	return 1;
}

// searcher for xml files (used by require)
static int _xmlLoader(lua_State *L)
{
	Engine* engine = Engine::getEngine();
	
	// get the path
	String xmlpath = engine->getGlobal().getProperty("package").getProperty("xmlpath").getString();
	if (xmlpath.isEmpty())
		luaL_error(L, "package.xmlpath must be a nonempty string");

	const char *filename = NULL;
	const char *name = luaL_checkstring(L, 1);

	// find the file to load
	name = luaL_gsub(L, name, ".", LUA_DIRSEP);
		
	// error accumulator
	lua_pushstring(L, "");
	const char* path = xmlpath.getString();
	while ((path = pushnexttemplate(L, path)) != NULL) {
		// return if no more templates
		if (!path)
			return 1;
			
		filename = luaL_gsub(L, lua_tostring(L, -1), LUA_PATH_MARK, name);
		
		// if file exists and is readable, use it
		FILE *f = fopen(filename, "r");
		fclose(f);
		if (f)
			break;
		
		// remove path template and file name
		lua_pop(L, 2);
		lua_pushfstring(L, "\n\tno file " LUA_QS, filename);
		lua_concat(L, 2);
	}
	
	// use the found filename
	Value retval;
	if (!engine->load(filename, retval, Value(), NULL))
		luaL_error(L, "error loading module " LUA_QS " from file " LUA_QS "(see previous error)",
								lua_tostring(L, 1), filename);
	
	// library loaded successfully, now we need to return a function that will return
	// the retval, because require is going to run the returned function
	Args args(L);
	args.push(retval);
	args.push(_xmlLoadFunc, 1);
	return 1;
}

Engine*
Engine::createEngine(lua_State* L)
{
	if (L == NULL) {
		L = lua_open();
		luaL_openlibs(L);
	}
	
	Engine::setStaticState(L);
	Engine* engine = new Engine();
	engine->setPrototype(engine->getProperty("Object"));
	return engine;
}	

Engine::Engine()
	: myState(getStaticState())
	, myLogger(NULL)
	, myRefCount(0)
	, myShouldQuit(false)
{
	// first we set the engine pointer so everything else can reference the state
	ref();
	setEngine(this);
	
	// add a pointer to the engine to the global object
	getGlobal().setProperty("__engine", this);
	
	// make sure we have a good random seed
	srand((unsigned int)time(NULL));
	
	// add the resource path to the path variables
	String luaPath = Basic::getLuaPath();
	String nativePath = Basic::getLuaNativePath();
	String xmlpath = Basic::getAppResourcesPath();
	xmlpath += "/protos/?.xml";
	
	Value pkg = getGlobal().getProperty("package");
	String path = pkg.getProperty("path").getString();
	path += ";";
	path += luaPath;
	pkg.setProperty("path", path);
	
	path = pkg.getProperty("cpath").getString();
	path += ";";
	path += nativePath;
	pkg.setProperty("cpath", path);

	pkg.setProperty("xmlpath", xmlpath);
	
	// add the xmlLoader to packages.loader
	Value pkgloaders = pkg.getProperty("loaders");
	uint32_t nloaders = pkgloaders.getNum();
	pkgloaders.setProperty(nloaders+1, _xmlLoader);

	// replace the pairs and ipairs global functions
	lua_pushcfunction(myState, _next);
	lua_pushcclosure(myState, pairs, 1);
	lua_setfield(myState, LUA_GLOBALSINDEX, "pairs");

	lua_pushcfunction(myState, _inext);
	lua_pushcclosure(myState, ipairs, 1);
	lua_setfield(myState, LUA_GLOBALSINDEX, "ipairs");

	// create a table to use as the metatable for primitive types (number, string, boolean)
	lua_newtable(myState);						// t
	lua_pushcfunction(myState, _primitiveIndex);	// t,func
	lua_setfield(myState, -2, "__index");			// t
	lua_pushnumber(myState, 0);					// t,0
	lua_pushvalue(myState, -2);					// t,0,t
	lua_setmetatable(myState, -2);				// t,0
	lua_pop(myState, 1);							// t
	lua_pushstring(myState, "");					// t,""
	lua_pushvalue(myState, -2);					// t,"",t
	lua_setmetatable(myState, -2);				// t,""
	lua_pop(myState, 1);							// t
	lua_pushboolean(myState, true);				// t,true
	lua_pushvalue(myState, -2);					// t,true,t
	lua_setmetatable(myState, -2);				// t,true
	lua_pop(myState, 2);

	// add base classes
	setProperty("Object", Object::getClassObject());
	setProperty("Array", Array::getClassObject());
	setProperty("Math", Math::getClassObject());
	setProperty("Date", Date::getClassObject());
	setProperty("File", File::getClassObject());
	setProperty("Color", Color::getClassObject());
	
	// instantiate light object protos
	Args args(getState());
	args.push(this);
	Vec2f::create(args, 0);
	args.setProperty("Vec2f", -2);
	Vec3f::create(args, 0);
	args.setProperty("Vec3f", -2);
	Vec4f::create(args, 0);
	args.setProperty("Vec4f", -2);
	Rotation::create(args, 0);
	args.setProperty("Rotation", -2);
	Color3f::create(args, 0);
	args.setProperty("Color3f", -2);
	Color4f::create(args, 0);
	args.setProperty("Color4f", -2);
	Matrix::create(args, 0);
	args.setProperty("Matrix", -2);
	FloatArray::create(args, 0);
	args.setProperty("FloatArray", -2);
	
	// add the static functions
	args.push(&Engine::load);
	args.setProperty("load", -2);
	args.push(&Engine::print);
	args.setProperty("print", -2);
	args.push(&Engine::log);
	args.setProperty("log", -2);
	args.push(&Engine::debugBreak);
	args.setProperty("debugBreak", -2);
	args.push(&Engine::parseInt);
	args.setProperty("parseInt", -2);
	args.push(&Engine::parseFloat);
	args.setProperty("parseFloat", -2);
	args.push(&Engine::isNaN);
	args.setProperty("isNaN", -2);
	args.push(&Engine::isFinite);
	args.setProperty("isFinite", -2);
	args.push(&Engine::resolveFileName);
	args.setProperty("resolveFileName", -2);
	
	args.pop();

	// add the constants
	setProperty("NaN", M_NAN);
	setProperty("Infinity", M_INF);
	setProperty("undefined", Value());

	// put a wide open ACL entry in and let the higher level logic tighten it up
	addACLEntry("", ACL_ALLOW|ACL_READ|ACL_WRITE|ACL_EXEC|ACL_RENAME|ACL_REMOVE|ACL_DIR);

	// Now load the initFusion.lua file
	DataStream ds;
	Value val;

#ifndef INIT_FROM_FILE
	if (ds.openString(initFusion)) {
		ds.setMimeType("application/x-lua");
#else
	if (ds.open("initFusion.lua")) {
#endif
		load(&ds, val, Value(), "@initFusion.lua");
		ds.close();
	}
	
	// the XML object uses things in initFusion, so create it here.
	setProperty("XML", XML::getClassObject());	
}

Engine::~Engine()
{	
}

Value
Engine::getGlobal()
{
	Args args(getState());
	return args[LUA_GLOBALSINDEX];
}

Object*
Engine::createObject(const String& name, Args& args, int32_t nargs) const
{
	Value objval = getProperty(name);
	if (!objval.isObject()) {
		Engine::getEngine()->log(L_ERROR,"engine","Can't create object: '%hs' does not exist", name.getString());
		return NULL;
	}

	Value val = objval.callValue(args, nargs);
	
	// ref the object here so it doesn't go away when the Value does
	Object* obj = dynamic_cast<Object*>(val.getObject());
	if (obj != NULL)
		obj->ref();
	return obj;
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
	int32_t sz = ds->ds->read(ds->buf, sizeof(ds->buf));
	if (sz < 0) {
		Engine::getEngine()->log(L_ERROR,"lua   ","error reading '%s':%s", 
								   ds->ds->getFileName().getString(), Fusion::DataStream::getErrorString(ds->ds->getErrorCode()).getString());
		*size = 0;
	}
	else {
		*size = (size_t) sz;
	}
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
			String line = args.getWhere(1);
			if (line.isEmpty())
				Engine::getEngine()->log(L_ERROR,"lua   ","parse error:%s", v.getString().getString());
			else
				Engine::getEngine()->log(L_ERROR,"lua   ","parse error:%s\ncalled from:%s", v.getString().getString(), line.getString());
		}
		return FAILED;
	}

	// set env as the environment obj
	//if (env.isTable() || env.isObject() || env.isUserData()) {
	//	args.push(env);
	///	args.setfenv(-2);
	//}

	args.push(self);
	err = args.call(1,1);

	if (err != 0) {
		Value v;
		args.get(-1, v);
		args.pop();
		String line = args.getWhere(1);
		if (line.isEmpty())
			Engine::getEngine()->log(L_ERROR,"lua   ","eval error:%s", v.getString().getString());
		else
			Engine::getEngine()->log(L_ERROR,"lua   ","eval error:%s\ncalled from:%s", v.getString().getString(), line.getString());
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
	// convert to an absolute path
	String f = filename.resolveFileName(myFileBase);
	DataStream ds;
	ds.open(f);
	if (ds.getErrorCode() != OK) {
		Engine::getEngine()->log(L_ERROR,"lua   ","Unable to load %s: %s", 
								f.getString(), DataStream::getErrorString(ds.getErrorCode()).getString());
		return false;
	}
	return load(&ds, val, env, name);
}

bool
Engine::load(DataStream* ds, Value& val, const Value& env, const char* name)
{
	if (ds->getMimeType() != "application/x-lua" && ds->getExtension() != "lua") {
		// use generic loader
		Value obj = getGlobal().callProperty("getStreamHandler", Value(ds->getMimeType()), Value(ds->getExtension()));
		if (obj.isObject()) {
			File* f = File::create(0);
			f->setDataStream(ds);
			val = obj.callProperty("loadStream", obj, Value(f));
			return true;
		}
		
		if (ds->getMimeType().isEmpty())
			Engine::getEngine()->log(L_ERROR,"lua   ","file extension '%s' not recognized", ds->getExtension().getString());
		else
			Engine::getEngine()->log(L_ERROR,"lua   ","file type '%s' not recognized", ds->getMimeType().getString());
		return false;
	}
	
	LuaLoadDataStream* lds = new LuaLoadDataStream;
	lds->ds = ds;

	if (name == NULL || name[0] == '\0') {
		String fn = "@";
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
		
		// format the incoming string
		String str = String::vformat(fmt, arglist);
		String prefix = String::format("%s:%s: ", strLevel.getString(), strModule);
		
		// split the string into lines
		Vector<String> a;
		str.split("\n", a);

		// output the string to the console
		for (uint32_t i = 0; i < a.getNum(); ++i) {
			if (i == 0)
				Basic::print(prefix.getString());
			else {
				for (uint32_t j = 0; j < prefix.getLength(); ++j)
					Basic::print(" ");
				Basic::print("    ");
			}
			Basic::print(a[i].getString());
			Basic::print("\n");
		}
		
		// if this is an error, open a message dialog
		if (level == L_ERROR) {
			String title = a[0];
			a.removeIndex(0);
			String message = String::join(a, "\n");
			Basic::showMessageDialog(true, title, message);
		}
	}
	else {
		myLogger->log(level, module, fmt, arglist);
	}

	va_end(arglist);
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

lua_State*
Engine::getStaticState()
{
	if (mygTLSKey == TLS_NOKEY) {
		return NULL;
	}
	return static_cast<lua_State*>(tlsGetValue(mygTLSKey));
}

void
Engine::setStaticState(lua_State* L)
{
	assert(L);
	if (mygTLSKey == TLS_NOKEY) {
		mygTLSKey = tlsAlloc();
	}
	tlsSetValue(mygTLSKey, L);
}
