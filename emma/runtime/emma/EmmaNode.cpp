/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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

#include "EmmaNode.h"
#include "EmmaIInstance.h"
#include "FusionArgs.h"
#include "FusionValue.h"
#include "EmmaMFNode.h"
#include "EmmaStream.h"
#include "EmmaMFScalar.h"
#include "EmmaMFString.h"
#include "EmmaMFVec2f.h"
#include "EmmaMFVec3f.h"
#include "EmmaMFVec4f.h"
#include "EmmaMFRotation.h"
#include "EmmaMFColor3f.h"
#include "EmmaMFColor4f.h"
#include "EmmaSFURL.h"
#include "EmmaSFMatrix3D.h"
#include "FusionEngine.h"

extern "C" {
	#include "lua.h"
}

using namespace Emma;
using namespace Fusion;

ResultType
Node::initializeClass()
{
	registerFunction("getFileBase", &Node::getFileBase);
	registerFunction("registerField", &Node::registerField);
	registerFunction("addEvent", &Node::addEvent);
	registerFunction("removeEvent", &Node::removeEvent);

	return OK;
}

ResultType
Node::finalizeClass()
{
	return OK;
}

void
Node::_registerField(const String& name, const String& type)
{
	registerField(name, type, Value(), false);
}

int
Node::setIndex(lua_State* L)
{
	// Stack: self,prop,value
	Args args(L);

	_pushFieldIndicator(args, -3, -2);		// self,prop,value,field table,field ind

	if (args.isBoolean(-1)) {
		// not a field, handle normally
		args.pop(2);						// self,prop,value
		return Object::setIndex(L);
	}

	// this is a field
	// call the pre event
	const char* prop = args.getString(2);
	Fusion::Value val = args[3];
	beginFieldFiring(prop, val);

	// call the set function and events
	if (args.isFunction(-1)) {
		args.insert(1);				// func,self,prop,value,field table
		args.pop();					// func,self,prop,value
		if (args.call(3,0) != 0) {	// self,prop,value,field table,event table,err
			String err = args[-1].getString();
			args.pop();
		}
	}
	else if (args.isTable(-1)) {
		// set the value, then call the events
		args.pushProperty(0,-1);		// self,prop,value,field table,event table,func
		args.dup(1);					// self,prop,value,field table,event table,func,self
		args.dup(2);					// self,prop,value,field table,event table,func,self,prop
		args.dup(3);					// self,prop,value,field table,event table,func,self,prop,value
		if (args.call(3,0) != 0) {		// self,prop,value,field table,event table,err
			String err = args[-1].getString();
			args.pop();
		}

		args.pushProperty("n",-1,true);	// self,prop,value,field table,event table,n
		int32_t n = (int32_t) args.getNumber(-1);
		args.pop();						// self,prop,value,field table,event table

		for (int32_t i = 1; i <= n; ++i) {
			args.pushProperty(i, -1);	// self,prop,value,field table,event table,func
			if (args.isNil(-1)) {
				args.pop();				// self,prop,value,field table,event table
				continue;
			}
			args.dup(1);				// self,prop,value,field table,event table,func,self
			if (args.call(1,1) != 0) {	// self,prop,value,field table,event table,err or bool
				String err = args[-1].getString();
				args.pop();				// self,prop,value,field table,event table
				IInstance::log(L_ERROR,M_ENGINE,"DO script failed (disabled): %s", err.getString());
				args.push();			// self,prop,value,field table,event table,nil
				args.setProperty(i, -2);// self,prop,value,field table,event table
			}
			else {
				// return value is false if it failed
				if (!args[-1].getBoolean()) {
					args.push();			// self,prop,value,field table,event table,bool,nil
					args.setProperty(i, -3);// self,prop,value,field table,event table,bool
				}

				args.pop();				// self,prop,value,field table,event table
			}
		}
	}

	// do post
	endFieldFiring(prop, val);
	return 0;
}

ResultType
Node::toString(String& s) const
{
	s = "[ Emma node:";
	s += String(getName());
	s += " (";
	s += String::format("%p", this);
	s += " )]";
	return OK;
}

String
Node::getFileBase() const
{
	// TODO-FB: CFM - we need to redo the whole filebase mechanism
	/*
	if (getTop() == NULL) {
		return String();
	}

	Value filebase;
	getTop()->getProperty("__filebase", filebase);
	return filebase.getString();
	*/
	return String();
}

void
Node::setEventsProcessed()
{
	if (!myHasEventsProcessed) {
		IInstance::getIInstance()->addEventsProcessed(this);
		myHasEventsProcessed = true;
	}
}

void
Node::setInitialize()
{
	if (!myHasInitialize) {
		IInstance::getIInstance()->addInitialize(this);
		myHasInitialize = true;
	}
}

void
Node::printSelf(uint32_t level)
{
	String name = getName();
	String indent;
	
	for (uint32_t i=0; i<level; i++)
	{
		indent += "  ";
	}
	IInstance::log(L_INFO,M_ENGINE, "%s%s {",
				   indent.getString(),
				   name.isEmpty() ? "Node" : name.getString());

	for ( Node::PropertyIter i(this); !i.isDone(); i.next() )
	{
		MFNode *mfnode = dynamic_cast<MFNode*>(i.value().getObject());
		Node *n = dynamic_cast<Node*>(i.value().getObject());
		if ( NULL != mfnode ) {
			IInstance::log(L_INFO,M_ENGINE, "%s  %s = ",
						   indent.getString(), i.key().getString().getString());
			for (uint32_t j=0; j < mfnode->getNum(); j++) {
				Node *n = dynamic_cast<Node*>(mfnode->get1Value(j));
				if ( NULL == n ) {
					IInstance::log(L_INFO,M_ENGINE, "%s  NULL",
								   indent.getString(), i.key().getString().getString());
				}
				else {
					n->printSelf(level+1);
				}
			}
		}
		else if ( NULL == n ) {
			IInstance::log(L_INFO,M_ENGINE, "%s  %s = NULL",
							indent.getString(), i.key().getString().getString());
		}
		else {
			IInstance::log(L_INFO,M_ENGINE, "%s  %s =",
							indent.getString(), i.key().getString().getString());
			n->printSelf(level+1);
		}
	}
	IInstance::log(L_INFO,M_ENGINE, "%s}", indent.getString());
}

static
bool _callTransformChangedOnNode(Node *This, Node *n)
{
	n->parentTransformChanged(This);
	return true;
}


// call parentTransformChanged on all the children of this Node
void
Node::_callParentTransformChangedOnChildren()
{
	callFunctionOnAllChildren(& ::_callTransformChangedOnNode);
}

void
Node::callFunctionOnAllChildren(typeSubsceneCallbackFunction fnCallbackFunction)
{
	for ( Node::PropertyIter i(this); !i.isDone(); i.next() )
	{
		MFNode *mfnode = dynamic_cast<MFNode*>(i.value().getObject());
		Node *n = dynamic_cast<Node*>(i.value().getObject());
		if ( NULL != n ) {
			if ( ! (*fnCallbackFunction)(this, n) ) {
				// do not continue, just return
				return;
			}
		}
		else if ( NULL != mfnode)
		{
			for (uint32_t i=0; i<mfnode->getNum(); i++) {
				Node *n = dynamic_cast<Node*>(mfnode->get1Value(i));
				if ( NULL != n ) {
					if ( ! (*fnCallbackFunction)(this, n) ) {
						// do not continue, just return
						return;
					}
				}
			}				
		}
	}
}

static int
_fireEventThunk(lua_State* L)
{
	// stack: self
	// upvalue(1) is the function to call
	// upvalue(2) is the object to use
	Args args(L);
	args.dup(Args::getUpValueIndex(1));
	args.dup(Args::getUpValueIndex(2));
	args.dup(-3);

	if (args.call(2,0) != 0) {
		String err = args[-1].getString();
		args.pop();
		IInstance::log(L_ERROR,M_ENGINE,"DO script failed: %s", err.getString());
		args.push(Value(false));
	}
	else {
		args.push(Value(true));
	}
	return 1;
}

int32_t
Node::addEvent(IObject* self, const String& prop, const Value& func)
{
	if (!func.isFunction()) {
		return -1;
	}

	Args args(getEngine());

	args.push(this);
	args.push(prop);
	_pushFieldIndicator(args,-2,-1);		// field table,field ind

	Value events = args[-1];
	Value fieldtable = args[-2];
	args.pop(2);

	// make sure this is a field
	if (events.isBoolean()) {
		IInstance::log(L_ERROR,M_ENGINE,"cannot addEvent, property '%s' is not a field", 
						prop.getString());
		return -1;
	}

	// set the fenv for this function
	args.push(func);				// func
	Object::pushautofenv(args);		// func,fenv
	args.setfenv(-2);				// func

	// wrap this function in a closure so we can pass the self pointer
	args.push(self);				// func,self
	args.push(_fireEventThunk, 2);	// thunk
	Value thunk = args[-1];
	args.pop();

	if (!events.isTable()) {
		// we don't have an events table yet
		assert(events.isFunction());
		if (!events.isFunction()) {
			return -1;
		}

		args.createTable();			// t
		Value val = args[-1];
		args.pop();
		val.setProperty(-1, events);
		events = val;
		fieldtable.setProperty(prop, events);
	}

	// the size of the table is in the 'n' element
	Value val;
	events.getProperty("n", val);
	int32_t n = val.getInt32();

	// first scan for an empty slot
	int32_t i;
	for (i = 1; i <= n; ++i) {
		events.getProperty(i-1, val);
		if (val.isNil()) {
			break;
		}
	}

	if (i > n) {
		n = i;
	}
	
	events.setProperty("n", n);
	events.setProperty(i-1, thunk);
	
	return i;
}

bool
Node::removeEvent(const String& prop, int32_t i)
{
	Args args(getEngine());

	args.push(this);
	args.push(prop);
	_pushFieldIndicator(args,-2,-1);		// field table,field ind
	Value events = args[-1];
	args.pop(2);

	Value val;
	events.getProperty(i-1, val);
	if (val.isFunction()) {
		events.setProperty(i-1, Value());
		return true;
	}

	return false;
}

//////////////////// Event firing support //////////////////////////////

// template for setting vector types
static inline const char*	_getTypeString(const Fusion::Vec2f&)		{ return "Vec2f"; }
static inline const char*	_getTypeString(const Fusion::Vec3f&)		{ return "Vec3f"; }
static inline const char*	_getTypeString(const Fusion::Vec4f&)		{ return "Vec4f"; }
static inline const char*	_getTypeString(const Fusion::Rotation&)		{ return "Rotation"; }
static inline const char*	_getTypeString(const Fusion::Color3f&)		{ return "Color3f"; }
static inline const char*	_getTypeString(const Fusion::Color4f&)		{ return "Color4f"; }
static inline bool			_isType(Fusion::Args& args, bool)			{ return args.isBoolean(-1); }
static inline bool			_isType(Fusion::Args& args, int32_t)		{ return args.isNumber(-1); }
static inline bool			_isType(Fusion::Args& args, double)			{ return args.isNumber(-1); }
static inline bool			_isType(Fusion::Args& args, float)			{ return args.isNumber(-1); }
static inline bool			_isType(Fusion::Args& args, Fusion::String&)
{
	return args.isString(-1);
}

template<class t> static inline void _castVector(Fusion::Args& args)
{
	// stack: self,value
	// upvalue(1) = prop
	t v;
	bool needCast = true;

	if (args.isUserData(2)) {
		args.pushMetatable(2);
		args.pushProperty("__vtype", -1, true);
		if (strcmp(args.getString(-1), _getTypeString(v)) == 0) {
			needCast = false;
		}
		args.pop(2);
	}

	if (needCast) {
		if (!args.isNil(-1)) {
			args[-1].getValue(v);
		}
		args.pop();
		args.push(v);
	}
}

template<class t> static inline void _castScalar(Fusion::Args& args)
{
	// type cast, if needed
	t s = t();
	if (!_isType(args, s)) {
		if (!args.isNil(-1)) {
			args[-1].getValue(s);
		}
		args.pop();
		args.push(s);
	}
}

static inline void _castSFURL(Fusion::Args& args)
{
	// type cast, if needed
	SFURL* url = dynamic_cast<SFURL*>(args[3].getObject());
	if (url == NULL) {
		// we need to convert
		Object* obj = args[1].getObject();
		if (obj != NULL) {
			url = dynamic_cast<SFURL*>(obj->getEngine()->createObject("SFURL"));
			if (!args.isNil(3)) {
				url->setValue(args[3]);
			}
			args.pop();
			args.push(url);
		}
	}
}

static inline void _castSFMatrix3D(Fusion::Args& args)
{
	// type cast, if needed
	SFMatrix3D* mat = dynamic_cast<SFMatrix3D*>(args[3].getObject());
	if (mat == NULL) {
		// we need to convert
		Object* obj = args[1].getObject();
		if (obj != NULL) {
			mat = dynamic_cast<SFMatrix3D*>(obj->getEngine()->createObject("SFMatrix3D"));
			if (!args.isNil(3)) {
				mat->setValue(args[3]);
			}
			args.pop();
			args.push(mat);
		}
	}
}

template<class t> static inline void _castMF(Fusion::Args& args)
{
	// type cast, if needed
	t* mf = dynamic_cast<t*>(args[3].getObject());
	if (mf == NULL) {
		// we need to convert
		Object* obj = args[1].getObject();
		if (obj != NULL) {
			mf = dynamic_cast<t*>(obj->getEngine()->createObject(t::getTypeName()));
			if (!args.isNil(3)) {
				mf->setValue(args[3]);
			}
			args.pop();
			args.push(mf);
		}
	}
}

static inline void _storeValue(Fusion::Args& args)
{
	// stack: self,prop,value
	args.pushfenv(-3);								// self,prop,value,t
	args.replace(-4);								// t,prop,value
	args.setTable(-3, true);						// t
}

// this template is for simple vector field setting, without any event firing
template<class t> static int _setVector(lua_State* L)
{
	// stack: self,prop,value
	Args args(L);

	args.pushfenv(1);						// self,prop,value,t
	args.dup(2);							// self,prop,value,t,prop
	args.dup(-1);							// self,prop,value,t,prop,prop
	args.pushTable(-3, true);				// self,prop,value,t,prop,curval
	if (args.isNil(-1)) {
		// value has never been set, cast value to this type and store it
		args.pop();							// self,prop,value,t,prop

		t v;
		if (!args.isNil(-3)) {
			args[-3].getValue(v);
		}
		args.push(v);						// self,prop,value,t,prop,newval
		args.setTable(-3, true);			// self,prop,value,t
	}
	else {
		// assume it is the correct type
		t* curval = (t*) args.getUserData(-1);
		if (curval != NULL) {
			args[3].getValue(*curval);
		}
	}
	return 0;
}

// this template is for simple scalar field setting, without any event firing
template<class t> static int _setScalar(lua_State* L)
{
	// stack: self,prop,value
	Args args(L);

	_castScalar<t>(args);
	_storeValue(args);
	return 0;
}

// this template is for SFNode field setting, without any event firing
static int _setSFNode(lua_State* L)
{
	// stack: self,prop,value
	Fusion::Args args(L);

	// only accept Object values
	if (!args.isNil(3) && !args[3].isObject()) {
		if ((args.isString(3) && strcmp(args.getString(3), "NULL") == 0) ||
			(args.isNumber(3) && args.getNumber(3) == 0)) {
			args.pop();
			args.push();
		}
		else {
			args.push("SFNode can only hold Object values or NULL");
			args.error();
			return 0;
		}
	}

	_storeValue(args);
	return 0;
}

// this template is for SFURL field setting, without any event firing
static int _setSFURL(lua_State* L)
{
	// stack: self,prop,value
	Fusion::Args args(L);
	_castSFURL(args);
	_storeValue(args);
	return 0;
}

// this template is for SFURL field setting, without any event firing
static int _setSFMatrix3D(lua_State* L)
{
	// stack: self,prop,value
	Fusion::Args args(L);
	_castSFMatrix3D(args);
	_storeValue(args);
	return 0;
}

// this template is for SFValue field setting, without any event firing
static int _setSFValue(lua_State* L)
{
	// stack: self,prop,value
	Fusion::Args args(L);
	_storeValue(args);
	return 0;
}

// this is for MF field setting, without any event firing
template<class t> static int _setMF(lua_State* L)
{
	// stack: self,prop,value
	Fusion::Args args(L);
	_castMF<t>(args);
	_storeValue(args);
	return 0;
}

void
Node::registerField(const String& name, const String& type, const Value& val, bool hasFieldFiring)
{
	Args args(getEngine());
	
	// put the table from this object on TOS for later
	args.push(this);								// this
	args.pushfenv(-1);								// this,t

	// Put the name of the function on TOS for later
	String s = "__field_";
	s += name;
	args.push(s);									// this,t,fname

	// get the appropriate function
	int (*f)(lua_State*) = NULL;
	
	if (type == "SFBoolean")		f = _setScalar<bool>;
	else if (type == "SFInt32")		f = _setScalar<int32_t>;
	else if (type == "SFFloat")		f = _setScalar<float>;
	else if (type == "SFDouble")	f = _setScalar<double>;
	else if (type == "SFString")	f = _setScalar<String>;
	else if (type == "SFVec2f")		f = _setVector<Vec2f>;
	else if (type == "SFVec3f")		f = _setVector<Vec3f>;
	else if (type == "SFVec4f")		f = _setVector<Vec4f>;
	else if (type == "SFRotation")	f = _setVector<Rotation>;
	else if (type == "SFColor3f")	f = _setVector<Color3f>;
	else if (type == "SFColor4f")	f = _setVector<Color4f>;
	else if (type == "SFNode")		f = _setSFNode;
	else if (type == "SFURL")		f = _setSFURL;
	else if (type == "SFMatrix3D")	f = _setSFMatrix3D;
	else if (type == "SFValue")		f = _setSFValue;

	else if (type == "MFBoolean")	f = _setMF<MFBoolean>;
	else if (type == "MFInt32")		f = _setMF<MFInt32>;
	else if (type == "MFFloat")		f = _setMF<MFFloat>;
	else if (type == "MFDouble")	f = _setMF<MFDouble>;
	else if (type == "MFString")	f = _setMF<MFString>;
	else if (type == "MFVec2f")		f = _setMF<MFVec2f>;
	else if (type == "MFVec3f")		f = _setMF<MFVec3f>;
	else if (type == "MFVec4f")		f = _setMF<MFVec4f>;
	else if (type == "MFRotation")	f = _setMF<MFRotation>;
	else if (type == "MFColor3f")	f = _setMF<MFColor3f>;
	else if (type == "MFColor4f")	f = _setMF<MFColor4f>;
	else if (type == "MFNode")		f = _setMF<MFNode>;
	else if (type == "MFURL")		f = _setMF<MFURL>;

	if (f == NULL) {
		// assume it is a SFNode or MFNode
		if (type[0] == 'S' && type[1] == 'F') {
			f = _setSFNode;
		}
		else if (type[0] == 'M' && type[1] == 'F') {
			f = _setMF<MFNode>;
		}
		else {
			IInstance::log(L_ERROR,M_ENGINE,String::format("Field type '%s' not supported", type.getString()));
			return;
		}
	}

	// create the closure
	args.push(name);						// this,t,fname,name
	args.push(f,1);							// this,t,fname,func

	// save the function
	args.setTable(-3, true);				// this,t

	// Set the initial value to create an initial property in the
	// prototype. We use the non-field firing version
	// of the setter function. This makes sure we don't fire events
	// And makes sure that we get a proper initial value even if
	// val is undefined.
	//
	// If val is undefined, use a default appropriate for the type.
	// An undefined value is appropriate for everything except
	// SFInt32, SFFloat and SFDouble.
	Value _val = val;
	if (_val.isNil() && (type == "SFInt32" || type == "SFFloat" || type == "SFDouble")) {
		_val = 0;
	}

	args.push(name);						// this,t,name
	args.push(f,1);							// this,t,func
	Object::pushautofenv(args);				// this,t,func,fenv
	args.setfenv(-2);						// this,t,func
	args.push(this);						// this,t,func,this
	args.push(name);						// this,t,func,this,name
	args.push(_val);						// this,t,func,this,name,val
	if (args.call(3,0) != 0) {				// this,t,err
		String err = args[-1].getString();
		args.pop();
	}

	args.pop(2);
}

