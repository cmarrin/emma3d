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

#include "FusionObject.h"
#include "FusionArgs.h"
#include "FusionValue.h"
#include "FusionString.h"
#include "FusionEngine.h"
#include "FusionArray.h"

extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
}

using namespace Fusion;

void
Object::registerStaticFunction(const char* name, int (*func)(Args& args))
{
	Args args(getEngine());
	union { int (*f)(Args& args); void* p; } u;
	u.f = func;
	args.push(this);
	args.push(name);
	args.push(u.p);
	args.push(staticargsthunk, 1);
	_registerFinish(args);
}

int
Object::staticargsthunk(lua_State* L)
{
	typedef int (*F)(Args& args);
	union { F f; void* p; } u;
	u.p = lua_touserdata(L, lua_upvalueindex(1));
	Args args(L);
	return (*(u.f))(args);
}

inline void setMTFunction(Args& args, const char* name, lua_CFunction func)
{
	args.push(name);			// this,t,mt,name
	args.push(func);			// this,t,mt,name,func
	args.setTable(-3, true);	// this,t,mt
}

Object*
Object::_createObject(Object* obj, Object* proto, int32_t nargs)
{
	obj->setPrototype(proto);
	obj->initialize(nargs);
	return obj;
}

Object*
Object::_getClassObject(Object* (*objfunc)(), const char* name, Object* parent, void* id)
{
	// see if the proto exists, if not create it.
	// Protos are kept in a __prototypes list in the engine
	Args args(Engine::getEngine());
	args.push(Engine::getEngine());				// engine
	args.pushProperty("__prototypes",-1);		// engine,list
	if (args.isNil(-1)) {
		args.pop();								// engine
		args.createTable();						// engine,list
		args.dup(-1);							// engine,list,list
		args.setProperty("__prototypes", -3);	// engine,list
	}
	
	args.push(id);								// engine,list,id
	args.pushTable(-2, true);					// engine,list,entry
	if (args.isNil(-1)) {
		// not found, create it
		Object* obj = objfunc();
		obj->myIsProto = true;
		obj->setProperty("__name", name);
		obj->setPrototype(parent);
		args.pop();								// engine,list
		args.push(obj);							// engine,list,entry
		args.push(id);							// engine,list,entry,id
		args.dup(-2);							// engine,list,entry,id,entry
		args.setTable(-4, true);				// engine,list,entry
		obj->initializeClass();
	}
	
	Object* proto = args[-1].getObject();		// engine,list,entry
	args.pop(3);
	return proto;
}

Object::Object():
	myIsProto(false),
	myIsDeleted(false),
	myRefCount(0),
	myPrototype(0),
	myRef(0),
	myParent(0),
	myEventList(NULL)
{
	myEngine = dynamic_cast<Engine*>(Engine::getEngine());
	if (myEngine)
		myEngine->ref();

	lua_State* L = Engine::getStaticState();
	assert(L != NULL);
	Args args(L);

	myUserData = (void**) args.createUserData(sizeof(Object*)+sizeof(void*));
	OBJ_UD_SIG_PTR(myUserData) = (void*) OBJ_UD_SIG;
	OBJ_UD_OBJ_PTR(myUserData) = this;

	// stack now has userdata, which is Lua aspect of this object

	// create a table which will hold properties
	args.createTable();								// this,t

	// get the metatable
	args.pushProperty(OBJ_MT_INDEX);				// this,t,mt

	if (!args.isTable(-1)) {
		// metatable does not exist yet, create it
		args.pop(1);					// this,t
		args.createTable();				// this,t,mt

		setMTFunction(args, "__index", __index);
		setMTFunction(args, "__newindex", __newindex);
		setMTFunction(args, "__call", __call);
		setMTFunction(args, "__gc", __luagc);
		setMTFunction(args, "__concat", __concat);
		setMTFunction(args, "__tostring", __tostring);
		setMTFunction(args, "__add", __add);
		setMTFunction(args, "__sub", __sub);
		setMTFunction(args, "__mul", __mul);
		setMTFunction(args, "__div", __div);
		setMTFunction(args, "__pow", __pow);
		setMTFunction(args, "__eq", __eq);
		setMTFunction(args, "__lt", __lt);
		setMTFunction(args, "__le", __le);
		setMTFunction(args, "__unm", __unm);

		// save the new table in the global list
		args.dup(-1);										// this,t,mt,mt
		args.setProperty(OBJ_MT_INDEX);						// this,t,mt
	}

	// set the metatable on the userdata
	args.setMetatable(-3);				// this,t

	// make the __index metamethod of the table the global object so
	// that when it is the fenv, we will resolve properties not
	// in the table in globals
	args.dup(-1);						// this,t,t
	args.dup(LUA_GLOBALSINDEX);			// this,t,t,global
	args.setProperty("__index", -2);	// this,t,t
	args.setMetatable(-2);				// this,t
	
	// put the table into the fenv
	args.setfenv(-2);					// this

	// make sure the object does not go away. This ref will be removed by
	// the __call function when the pointer is safely back in the stack
	ref();
	args.pop(1);
}

ResultType
Object::initialize(int32_t nargs)
{
	// Stack: parent,attrs,child0,child1,...
	Args args(getEngine());
	if (nargs > 0)
		setParent(args[-nargs].getObject());
		
	if (nargs > 1)
		_addAttrs(args[-nargs+1]);
		
	for (int32_t i = 2; i < nargs; ++i)
		_addChild(args[-nargs+i]);
		
	return OK;
}

Object::~Object()
{
	if (myEventList != NULL)
		delete myEventList;
		
	Args args(getEngine());
	if (myPrototype > 0) {
		args.unref(myPrototype);
	}

	getEngine()->unref();
}

int
Object::__luagc(lua_State* L)
{
	// userdata is passed on the stack. Get the obj pointer from it
	// and delete it.
	Args args(L);
	Value selfval = args[1];
	Object* selfobj = selfval.getObject();
	if (selfobj == NULL) {
		args.clear();
		return 0;
	}

	assert(!selfobj->myIsDeleted);
	bool isProto = selfobj->hasOwnProperty("__isproto");
	Value retval;

	if (selfobj->myIsProto || isProto) {
		if (selfval.isPropertyCallable("finalizeClass"))
			selfval.callProperty("finalizeClass", retval);
		selfobj->finalizeClass();
	}
	else {
		if (selfval.isPropertyCallable("finalize"))
			selfval.callProperty("finalize", retval);
	}

	selfobj->myIsDeleted = true;
	OBJ_UD_OBJ_PTR(selfobj->myUserData) = NULL;
	delete selfobj;
	return 0;
}

ResultType
Object::initializeClass()
{
	registerFunction("toString", (String(Object::*)() const) &Object::toString);
	registerFunction("valueOf", (Value(Object::*)() const) &Object::valueOf);
	registerFunction("isPrototypeOf", &Object::isPrototypeOf);
	registerFunction("eval", &Object::eval);
	registerFunction("hasOwnProperty", &Object::hasOwnProperty);
	registerFunction("registerInterface", &Object::registerInterface);
	registerFunction("queryInterface", &Object::queryInterface);
	registerFunction("getPrototype", &Object::getPrototype);
	registerFunction("find", &Object::_find);
	registerFunction("addChild", &Object::_addChild);
	registerFunction("addAttrs", &Object::_addAttrs);
	registerFunction("setfenv", &Object::_setfenv);
	registerFunction("getTable", &Object::_getTable);
	registerFunction("addEventProperty", &Object::addEventProperty);
	registerFunction("removeEventProperty", &Object::removeEventProperty);
	registerFunction("getFileBase", &Object::getFileBase);
	registerStaticFunction("getautofenv", &Object::pushautofenv);
	return OK;
}

ResultType
Object::finalizeClass()
{
	return OK;
}

void
Object::registerInterface(const String& name, const Value& iface, const String& impl)
{
	// name is the interface name, impl is the id of the object
	// in this object which implements it. If impl is empty then
	// this object implements the interface itself.
	// The iface value can be a string or a table. If it is a 
	// string, it is assumed to be a table expression.
	// evalExpr is used to convert it to a table. This table
	// contains properties which are function names and values
	// which are argument list sfor these functions. We compare
	// the interface supplied by the implementation with this to
	// make sure it is valid and generate errors if not.
	Value interfaces;

	// make sure the __interfaces property exists locally
	if (!hasOwnProperty("__interfaces")) {
		Args args(getEngine());
		args.createTable();
		interfaces = args[-1];
		args.pop();
		setProperty("__interfaces", interfaces);
	}
	else {
		interfaces = getProperty("__interfaces");
	}

	// add the entry
	interfaces.setProperty(name, impl);

	// now check the interface
	// First see if the impl object implements this interface
	Object* implobj = this;
	if (impl != "") {
		Value val = getProperty(impl);
		implobj = val.getObject();
	}

	if (implobj == NULL) {
		Engine::getEngine()->log(L_ERROR,"engine","registerInterface: while registering '%s', impl. object '%s' does not exist", 
									name.getString(), impl.getString());
		return;
	}

	if (implobj->queryInterface(name) == NULL) {
		Engine::getEngine()->log(L_ERROR,"engine","registerInterface: while registering '%s', impl. object '%s' does not implement this interface", 
									name.getString(), impl.getString());
		return;
	}

	// now get the interface table
	Value t = iface;
	if (iface.isString()) {
		t = eval(iface);
	}

	if (!t.isTable()) {
		return;
	}

	// TODO: CFM - for now just check the function name. Later we will check
	// the args
	// TODO: CFM - for now only allow actual functions. Later we will also
	// allow any object that has a __call function in its metatable
	Args args(getEngine());
	for (Value::Iterator i(t); !i.isDone(); i.next() ) {
		Value f = implobj->getProperty(i.key().getString());
		if (!f.isFunction()) {
			Engine::getEngine()->log(L_ERROR,"engine","registerInterface: while registering '%s', property '%s' is not a function", 
									name.getString(), i.key().getString().getString());
		}
	}
}

Object*
Object::queryInterface(const String& name)
{
	Object* retObject = NULL;
	Object* retParentInterfaceObject = NULL;

	Value interfaces = getProperty("__interfaces");
	if (interfaces.isUndefined()) {
		return NULL;
	}

	Value impl = interfaces.getProperty(name);
	if (!impl.isString() && NULL!=getPrototype() ) {
		retParentInterfaceObject = getPrototype()->queryInterface(name);
	}
	else
	{
		if (impl.getString().isEmpty()) {
			retObject = this;
		}
		else
		{
			Value val = getProperty(impl);
			retObject = val.getObject();
		}
	}

	if ( NULL == retObject && NULL!=getPrototype() && NULL==retParentInterfaceObject )
	{
		// ask the parent
		retParentInterfaceObject = getPrototype()->queryInterface(name);
	}

	// if we couldn't find this interface in this prototype
	// but if the interface exists in one of the parent prototypes
	// then return 'this'
	if ( NULL == retObject && NULL!=retParentInterfaceObject )
	{
			retObject = this;
	}

	return retObject;
}

void
Object::setPrototype(Object* obj)
{
	if (obj == NULL) {
		return;
	}

	Args args(getEngine());
	if (myPrototype != 0) {
		args.unref(myPrototype);
	}
	args.push(obj);
	myPrototype = args.ref();
}

Object*
Object::getPrototype() const
{
	Args args(getEngine());
	args.pushRef(myPrototype);
	Object* obj = args.getObject(-1);
	args.pop();
	return obj;
}

Value
Object::callProperty(const Id& id) const
{
	Args args(getEngine());
	return callProperty(id, args, 0);
}

Value
Object::callProperty(const Id& id, const Value& val) const
{
	Args args(getEngine());
	args.push(val);
	return callProperty(id, args, 1);
}

Value
Object::callProperty(const Id& id, Args& args, int32_t nargs) const
{
	return Value(const_cast<Object*>(this)).callProperty(id, args, nargs);
}

ResultType
Object::toString(String& s) const
{
	s = "[ Fusion object:";
	s += String(getName());
	s += " (";
	s += String::format("%p", this);
	s += " )]";
	return OK;
}

Value
Object::valueOf() const
{
	Value val;
	if (isBoolean())
		val.setValue(getNumber() != 0);
	else if (isString())
		val.setValue(toString());
	else if (isNumber())
		val.setValue(getNumber());
	else
		val.setValue(this);
	return val;
}

bool
Object::isPrototypeOf(Object* obj) const
{
	Object* _obj = dynamic_cast<Object*>(obj);

	// return true if this object is the prototype of the passed object
	while (_obj != NULL) {
		if (_obj == this)
			return true;
		_obj = _obj->getPrototype();
	}
	return false;
}

ResultType
Object::setProperty(const Id& id, const Value& val)
{
	Args args(getEngine());

	bool needCall = args.getNum() != 0;

	if (needCall)
		args.push(__newindex);
	args.push(this);							// self
	if (id.isString()) {
		args.push(id.getBuffer());				// self,key
	}
	else {
		args.push(id.getInt());					// self,key
	}
	args.push(val);								// self,key,val
	int r;
	if (needCall) {
		r = args.call(3, 0);
	}
	else {
		r = setIndex(args.getState());
	}

	if (r > 0)
		args.pop(r);
	return OK;
}

Value
Object::getProperty(const Id& id) const
{
	Args args(getEngine());

	bool needCall = args.getNum() != 0;

	if (needCall)
		args.push(__index);
	args.push(this);					// self

	if (id.isString()) {
		args.push(id.getBuffer());		// self,val
	}
	else {
		args.push(id.getInt());			// self,val
	}

	int r;
	if (needCall) {
		if (args.call(2, 1) == 0) {
			r = 1;
		}
		else {
			r = 0;
		}
	}
	else {
		r = const_cast<Object*>(this)->getIndex(args.getState());
	}

	if (r > 0) {
		Value val = args[-1];
		args.pop(r);
		return val;
	}
	else {
		return Value();
	}
}

bool
Object::hasOwnProperty(const String& prop)
{
	Args args(getEngine());
	args.push(this);
	args.pushfenv(-1);
	args.remove(-2);
	args.pushProperty(prop.getString(), -1, true);
	bool result = !args.isNil(-1);
	args.pop(2);
	return result;
}

bool
Object::hasProperty(Args& args, bool& inProto)
{
	// stack: prop
	String s = args[-1].getString();
	
	//
	// default action is to try to get the value from this object and
	// if it does not exist here, get the value from the prototype
	// On return, return true if the property found. If true, the
	// stack contains prop,t,val. Otherwise it contains prop.
	args.push(this);			// prop,this
	args.pushfenv(-1);			// prop,this,t
	args.remove(-2);			// prop,t
	args.dup(-2);				// prop,t,prop
	args.pushTable(-2, true);	// prop,t,val
	if (!args.isNil(-1)) {
		inProto = false;
		return true;			// prop,t,val
	}

	args.pop(2);				// prop

	if (myPrototype <= 0) {
		// no prototype to use, can't find the property
		return false;
	}

	// loop through the prototype chain
	args.pushRef(myPrototype);

	// for each link in the chain we must check both the proto
	// of this object and the proto of the valueOf object
	// if they are different and valueOf has an object
	while(1) {						// prop,proto
		args.pushfenv(-1);			// prop,proto,t
		args.dup(-3);				// prop,proto,t,prop
		args.pushTable(-2,true);	// prop,proto,t,val
		if (!args.isNil(-1)) {
			inProto = true;
			args.remove(-3);		// prop,t,val
			return true;
		}

		args.pop(2);				// prop,proto

		Object* proto = args[-1].getObject();
		args.pop();					// prop
		if (proto == NULL) {
			break;
		}

		args.pushRef(proto->myPrototype);	// prop,proto
	}

	// not found
	return false;
}

int
Object::getIndex(lua_State* L)
{
	// Stack: obj,key
	// Return: value
	Args args(L);
	
	bool inProto;
	if (hasProperty(args, inProto)) {	// obj,key,t,val
		args.replace(-4);				// val,key,t
		args.pop(2);					// val
		return 1;
	}
	
	// if the property is "children" and we have an __children
	// property, use that
	if (args[-1].getString() == "children") {
		Value c = getProperty("__children");
		if (!c.isUndefined()) {
			args.push(c);
			return 1;
		}
	}
			
	return 0;
}

int
Object::setIndex(lua_State* L)
{
	// Stack: obj,key,value

	// default action is to place the value on TOS into the given key
	Args args(L);

	// see if we need to handle events
	if (myEventList != NULL) {
		int32_t i = myEventList->find(args[2].getString());
		if (i >= 0) {
			// we have something, execute it
			Value func = (*myEventList)[i];
			func.callValue(Value(this), args[3]);
		}
	}

	// object is actually userdata, we need the table
	args.pushfenv(-3);					// obj,key,value,t
	args.replace(-4);					// t,key,value
	args.setTable(-3, true);			// t
	args.pop();
	return 0;
}

int
Object::call(lua_State* L)
{
	// Stack: proto,args
	// Return: created object
	Args args(L);
	
	Object* obj = _createObject(newObject(), args[1].getObject(), args.getNum()-1);
	args.push(obj);

	// now we can toss the ref on the new object since it is in the stack
	if (obj != NULL) {
		obj->unref();
	}

	return 1;
}

void
Object::assimilate(Object* obj)
{
	Object* _obj = dynamic_cast<Object*>(obj);
	if (_obj == NULL) {
		return;
	}

	Args args(getEngine());

	// Associate the passed object
	// with our userdata. the new object
	// will contain our prototype, but
	// it will keep its own table. When
	// finished this will have no userdata
	// table or prototype But the new
	// object will have our prototype and
	// userdata and its own table.
	void** ud = _obj->myUserData;
	OBJ_UD_OBJ_PTR(ud) = NULL;
	ud = myUserData;
	myUserData = NULL;
	OBJ_UD_OBJ_PTR(ud) = _obj;
	_obj->myUserData = ud;
	_obj->myPrototype = myPrototype;
	myPrototype = 0;
}

void
Object::_printObjError(Args& args)
{
	args.pushWhere(1);
	const char* s = args.getString(-1);
	args.pop();
	Engine::getEngine()->log(L_ERROR,"engine","member function expects object, use ':' rather than '.'%hs%hs",
		(s && s[0] != '\0') ? ":" : "", s);
}

String
Object::getName() const
{
	Value val = getProperty("__name");
	return val.isUndefined() ? "***UNKNOWN***" : val.getString();
}

void*
Object::_getFuncUpvalue(lua_State* L)
{
	return lua_touserdata(L, lua_upvalueindex(1));
}

int
Object::push(Object* obj, Args& args)
{
	Value val = obj->getProperty("length");
	int32_t len = val.getInt32();
	if (len < 0)
		len = 0;
	int32_t newlen = args.getNum() - 1 + len;
	obj->setProperty("length", newlen);

	for (int32_t i = len; i < newlen; ++i) {
		args.get(i-len+2, val);
		obj->setProperty(i, val);
	}

	args.push(newlen);
	return 1;
}

String
Object::join(const String& sep) const
{
	Value val = getProperty("length");
	int32_t n = val.getInt32();
	String s;

	for (int32_t i = 0; i < n; ++i) {
		if (i != 0)
			s += sep;
		val = getProperty(i);
		if (val.isString()) {
			s += "\"";
		}
		s += val.getString();
		if (val.isString()) {
			s += "\"";
		}
	}
	return s;
}

int
Object::splice(Args& args)
{
	// arguments are: this,start,deleteCount,item0,item1,...
	// remove deleteCount items starting at start, and
	// then insert the passed items in the same place. If
	// start is negative, set start to length-start.
	Value src = create(0);
	int32_t n = (int32_t) args.getNum() - 3;
	if (n < 0) {
		return 0;
	}

	for (int32_t i = 0; i < n; ++i) {
		src.setProperty(i, args[i+4]);
	}

	int32_t start = args[2].getInt32();
	int32_t deleteCount = args[3].getInt32();

	shuffle(src, 0, n, 0, start, deleteCount, 0, 1);
	args.push(this);

	return 1;
}

void
Object::shuffle(const Value& src, int32_t srcStart, int32_t srcCount, int32_t srcSkip,
			   int32_t dstStart, int32_t dstDeleteCount, int32_t dstSkip, int32_t repeatCount)
{
	Value val;

	int32_t srcSize = src.getNum();
	bool isArray = true;
	if (srcSize == 1) {
		val = src.getProperty(0);
		if (val.isUndefined()) {
			isArray = false;
		}
	}

	val = getProperty("length");
	int32_t num = val.getInt32();

	// if dstDeleteCount < 0, we will make it equal to the remainder of the array
	if (dstDeleteCount < 0) {
		dstDeleteCount = num - dstStart;
	}

	// make sure dest array is big enough
	int32_t tailsize = num - ((dstDeleteCount+dstSkip) * repeatCount + dstStart);
	if (tailsize < 0) {
		tailsize = 0;
	}

	int32_t size = dstStart + (srcCount + dstSkip) * repeatCount + tailsize;

	// if the dstDeleteCount is the same as srcCount, we can do the operations in place
	if (dstDeleteCount == srcCount) {
		if (num < size) {
			setProperty("length", size);
		}

		// we will mod the source index with its size to avoid overflow
		for (int32_t i = 0; i < repeatCount; ++i) {
			for (int32_t j = 0; j < srcCount; ++j) {
				if (isArray) {
					val = src.getProperty(srcStart++);
				}
				else {
					val = src;
				}
				setProperty(dstStart++, val);
				if (srcSize > 0)
					srcStart %= srcSize;
			}

			srcStart += srcSkip;
			if (srcSize > 0)
				srcStart %= srcSize;
			dstStart += dstSkip;
		}
	}
	else {
		// create a new array and copy it over
		Value newvec = create(0);
		newvec.setNum(size);
		int32_t dsti = 0;

		// copy the initial dst items
		int32_t j;
		for (j = 0; j < dstStart; ++j) {
			val = getProperty(j);
			newvec.setProperty(dsti++, val);
		}

		for (int32_t i = 0; i < repeatCount; ++i) {
			// copy the src items
			for (j = 0; j < srcCount; ++j) {
				// add the items from source
				if (isArray) {
					val = src.getProperty(srcStart++);
				}
				else {
					val = src;
				}
				newvec.setProperty(dsti++, val);
				if (srcSize > 0)
					srcStart %= srcSize;
			}

			// skip the deleted items
			dstStart += dstDeleteCount;

			// add the remaining items in this group from dst
			for (j = 0; j < dstSkip; ++j) {
				val = getProperty(dstStart++);
				newvec.setProperty(dsti++, val);
			}

			srcStart += srcSkip;
			if (srcSize > 0)
				srcStart %= srcSize;
		}

		// copy any remaining items
		while (dsti < size) {
			val = getProperty(dstStart++);
			newvec.setProperty(dsti++, val);
		}

		// copy the new array over
		setValue(newvec);
	}
}

Value
Object::_find(const String& name, Object* lib)
{
	// look in this and then up the parent chain
	Value val = getProperty(name);
	if (val.isObject() || val.isFunction())
		return val;
		
	for (Value parent = getParent(); parent.isObject(); parent = parent.getObject()->getParent()) {
		val = parent.getProperty(name);
		if (val.isObject() || val.isFunction())
			return val;
	}
	
	// not found, look in lib
	if (lib) {
		val = lib->getProperty(name);
		if (val.isObject() || val.isFunction())
			return val;
	}
	
	// not found in the chain, look in global
	val = getEngine()->getGlobal().getProperty(name);
	
	if (val.isObject() || val.isFunction())
		return val;
		
	// construct a property object
	val = new Object();
	val.setProperty("__FusionPropertyName", name);
	return val;
}

void
Object::addChild(const Value& val)
{
	// default behavior is to add children to a hidden list. This
	// can be overridden
	Value c = getProperty("__children");
	if (c.isUndefined()) {
		c = getEngine()->createObject("Array");
		setProperty("__children", c);
	}
	
	c.callProperty("append", c, val);
}

uint32_t
Object::getNumChildren() const
{
	return getProperty("__children").getNum();
}

Value
Object::getChild(int32_t i)
{
	// default behavior is to get a child out of the __children list.
	// This can be overridden
	Value c = getProperty("__children");
	if (c.isUndefined())
		return Value();
		
	return c.getProperty(i);
}

void
Object::_addChild(const Value& obj)
{
	// see if this is a property
	Value prop = obj.getProperty("__FusionPropertyName");
	if (prop.isUndefined())
		addChild(obj);
	else {
		// it is a property object, add it as an attr
		Value val = obj.getProperty("value");
		if (val.isUndefined()) {
			// We can also accept a single child
			if (obj.isObject())
				val = obj.getObject()->getChild(0);
		}
		
		if (!val.isUndefined())
			setProperty(prop, val);
	}
}

void
Object::_addAttrs(const Value& attrs)
{
	if (attrs.isObject() || attrs.isTable()) {
		Value v;
		for (Value::Iterator i(attrs); !i.isDone(); i.next()) {
			String key = Value(i.key()).getString();
			if (key == "id") {
				// set the id in the parent
				Value parent = getParent();
				if (parent.isObject())
					parent.setProperty(i.value().getString(), Value(this));
				else
					getEngine()->log(L_WARNING,"fusion","Can't set id of '%s' on object: no parent", i.value().getString().getString());
				continue;
			}
			//if (!hasOwnProperty(key)) {
			//	Engine::getEngine()->log(L_ERROR, "engine", "property '%s' does not exist for this object", key.getString());
			//}
			//else {
				setProperty(key, i.value());
			//}
		}
	}
}

void
Object::_setfenv(const Value& f)
{
	// stack:func or index
	Value t = _getTable();
	getEngine()->getGlobal().callProperty("setfenv", f, t);
}

Value
Object::_getTable()
{
	// stack:func or index
	Args args(getEngine());
	args.push(this);			// this
	args.pushfenv(-1);			// this,t
	Value t = args[-1];
	args.pop(2);
	return t;
}

void
Object::ref()
{
	assert(myRefCount >= 0);
	if (myRefCount++ == 0) {
		if (getEngine()) {
			Args args(getEngine());
			args.push(this);
			myRef = args.ref();
		}
		else {
			Args args(Engine::getStaticState());
			args.push(this);
			myRef = args.ref();
		}
 	}
}

void
Object::unref()
{
	assert(myRefCount > 0);
	if (--myRefCount <= 0) {
		assert(myRef != 0);
		if (myRef != 0) {
			Args args(getEngine());
			args.unref(myRef);
			myRef = 0;
		}
	}
}

bool
Object::concat(const Value& val, Value& result, bool isop1) const
{
	// try to convert both sides to strings
	String s1, s2;
	toString(s1);
	s2 = val.getString();
	if (isop1) {
		s1 += s2;
		result = s1;
	}
	else {
		s2 += s1;
		result = s2;
	}
	return true;
}

Value
Object::eval(const String& s)
{
	Value val;
	Args args(getEngine());

	// We need to pass a self object to the evaluated expression or statement.
	// So we will wrap it in a function, eval that and get back that function.
	// Then we will call that function with the self pointer.
	String str = "return function(self) ";
	str += s;
	str += " end";

	if (getEngine()->eval(str, val, getautofenv(), this, "eval", false) != OK) {
		// try prepending "return" to see if it is an expr
		str = "return function(self) ";
		str += "return ";
		str += s;
		str += " end";

		if (getEngine()->eval(str.getString(), val, getautofenv(), this, "eval", true) != OK) {
			return 0;
		}
	}

	// now val has the function
	args.push(val);
	args.push(this);
	if (args.call(1,1) != 0) {
		Value err = args[-1];
		Engine::getEngine()->log(L_ERROR,"engine","eval error:%s", err.getString().getString());
		String line = args.getWhere(1);
		if (!line.isEmpty()) {
			Engine::getEngine()->log(L_ERROR,"lua   ","    called from:%s", line.getString());
		}
		return 0;
	}
	
	val = args[-1];
	args.pop();
	return val;
}

int
Object::_envindex(lua_State* L)
{
	// stack: env,prop

	// skip all this if accessing the global object
	if (lua_isstring(L,2)) {
		const char* prop = lua_tostring(L,2);
		if (prop[0] == '_' && prop[1] == 'G') {
			lua_pushvalue(L, LUA_GLOBALSINDEX);
			return 1;
		}
	}

	Args args(L);

	lua_Debug ar;
	if (lua_getstack(L, 1, &ar) != 0) {
		lua_getlocal(args.getState(), &ar, 1);	// env,prop,self
		Value selfval = args[-1];
		args.pop();
		Object* self = selfval.getObject();

		// see if the prop is in the self object
		bool inProto;

		if (self != NULL) {
			// obj is the self object
			// see if the prop is there
			if (self->hasProperty(args, inProto)) {	// env,prop,t,val
				// val is now TOS
				args.replace(-4);					// val,prop,t
				args.pop(2);						// val
				return 1;
			}
		}
	}

	// look in the global table
	lua_rawget(L, LUA_GLOBALSINDEX);
	lua_remove(L, -2);
	return 1;
}

int
Object::_envnewindex(lua_State* L)
{
	// stack: env,prop,value
	// see if the string is in the self object
	Args args(L);

	lua_Debug ar;
	if (lua_getstack(L, 1, &ar) != 0) {
		lua_getlocal(args.getState(), &ar, 1);	// env,prop,value,self
		Value selfval = args[-1];
		args.pop();								// env,prop,value
		Object* self = selfval.getObject();

		if (self == NULL) {
			// just put it in the global object
			args.setTable(LUA_GLOBALSINDEX);
			return 0;
		}
		else {
			// put the value into the self object
			args.push(self);		// env,prop,value,self
			args.replace(-4);		// self,prop,value
			return self->setIndex(L);
		}
	}
	return 0;
}

Value
Object::getautofenv()
{
	Args args(getEngine());
	Object::pushautofenv(args);
	Value val = args[-1];
	args.pop();
	return val;
}

int
Object::pushautofenv(Args& args)
{
	// Push the function environment to be used on all objects.
	// This is a table which is its own metatable. The MT contains
	// an __index function which allows it to resolve "global"
	// variable accesses
	args.pushProperty("__fusionfenv");

	if (!args.isTable(-1)) {
		// does not exist yet, create it
		args.pop(1);
		args.createTable();							// mt
		args.push(_envindex);						// mt,func
		args.setProperty("__index", -2, true);
		args.push(_envnewindex);					// mt,func
		args.setProperty("__newindex", -2, true);

		// point the table at itself
		args.dup(-1);								// mt,mt
		args.setMetatable(-2);						// mt

		// save the new table in the global list
		args.dup(-1);								// mt,mt
		args.setProperty("__fusionfenv");			// mt
	}

	return 1;
}

Value
Object::createEventFunction(const String& func)
{
	// wrap the passed string as a function that can be used as
	// an event function. The function created will have the
	// arguments (self, value) and the resulting function
	// will be given the parent's table as its fenv. If there
	// is no parent, it will be given the object's table.
	
	// get rid of any '\n' sequences
	Value f;
	Fusion::String s = "return function(self, value)\n";
	s += func;
	s += "\nend";
	f.setValue();
	f = eval(s);
	
	// set the fenv to the parent object so we can access node names
	if (f.isFunction()) {
		Value parent = getParent();
		if (!parent.isObject())
			parent = this;
		
		if (parent.isObject()) {
			Value t = parent.getObject()->_getTable();
			
			Args args(getEngine());
			args.push(f);
			args.push(t);
			args.setfenv(-2);
			args.pop();
		}
	}
	
	return f;
}

void
Object::setParent(Value parent)
{
	Args args(getEngine());
	args.push(parent);
	myParent = args.weakref();
}

Value
Object::getParent()
{
	Args args(getEngine());
	args.pushWeakRef(myParent);
	Value parent = args[-1];
	args.pop();
	return parent;
}

void
Object::addEventProperty(Fusion::Value& container, const Fusion::String& prop, Fusion::Value& func)
{
	if (myEventList == NULL)
		myEventList = new OrderedArray<Fusion::String, Fusion::Value>;
	
	// set the fenv of the function to the passed container
	if (container.isObject()) {
		Value t = container.getObject()->_getTable();
		Args args(getEngine());
		args.push(func);
		args.push(t);
		args.setfenv(-2);
		args.pop();
	}
	
	// Save the name so it doesn't get tossed
	Fusion::String internalName = "__";
	internalName += prop;
	setProperty(internalName, func);
	
	myEventList->insert(prop, func);
}

void
Object::removeEventProperty(const String& prop)
{
	if (myEventList == NULL)
		return;
		
	int32_t i = myEventList->find(prop);
	if (i < 0)
		return;
		
	String internalName = "__";
	internalName += prop;
	setProperty(internalName, Value());
	myEventList->removeIndex(i);
}

Value
Object::getValue(HintType type) const
{
	return (type == HINT_STRING) ? Value(toString()) : Value();
}

String
Object::getFileBase() const
{
	String s = getProperty("__fileBase").getString();
	if (s.isEmpty()) {
		if (getParent().isObject())
			s = getParent().getObject()->getProperty("__fileBase").getString();
		if (s.isEmpty())
			s = getEngine()->getGlobal().getProperty("__fileBase").getString();
	}
	return s;
}


