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
#pragma once

#include <cstdarg>

#include "Fusion.h"
#include "FusionArgs.h"
#include "FusionOrderedArray.h"

namespace Fusion {

// we put the object metatable at a numeric index in the global table for efficiency
#define OBJ_MT_INDEX	0xfeed

// Signature for Emma objects in the Lua userdata. A userdata contains this signature
// followed by a pointer to the C++ instance.
#define OBJ_UD_SIG			0x454d4d41
#define OBJ_UD_SIG_PTR(ud)	(*ud)
#define OBJ_UD_OBJ_PTR(ud)	(*(Object**)(ud+1))

#define DECLARE_CLASS(type,parent) \
public: \
	virtual Fusion::ResultType			initializeClass(); \
	virtual Fusion::ResultType			finalizeClass(); \
	static Fusion::Object*				getClassObject()			{ return _getClassObject(_newObject, #type, parent::getClassObject(), (void*) &create); } \
	static const char*					getTypeName()				{ return #type; } \
	static type*						create(int32_t nargs)		{ return (type*) _createObject(new type(), getClassObject(), nargs); } \
protected: \
	virtual Fusion::Object*				newObject()					{ return new type(); } \
private: \
	static Fusion::Object*				_newObject()				{ return new type(); } \
public:

#define DECLARE_CLASS_LINKAGE(linkage, type,parent) \
public: \
	linkage virtual Fusion::ResultType			initializeClass(); \
	linkage virtual Fusion::ResultType			finalizeClass(); \
	linkage static Fusion::Object*				getClassObject()			{ return _getClassObject(_newObject, #type, parent::getClassObject(), (void*) &create); } \
	linkage static const char*					getTypeName()				{ return #type; } \
	linkage static type*						create(int32_t nargs)		{ return (type*) _createObject(new type(), getClassObject(), nargs); } \
protected: \
	linkage virtual Fusion::Object*				newObject()					{ return new type(); } \
private: \
	linkage static Fusion::Object*				_newObject()				{ return new type(); } \
public:

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Object
//
//  Base type for all Fusion objects and wrapper for Fusion Lua objects.
//
//	All classes derived from Object has a Lua aspect. This means that
//	they are accessible from both Lua and C++. C++ functions can be
//	registered for access in Lua. Any C++ member function, virtual or
//	not, can be made accessible by calling registerFunction() in
//	the initializeClass() method. See Object for an example. The only
//	restriction is that the function must have a return type other than
//	void and can have from 0 to 7 parameters. Almost any primitive parameter
//	type can be used and any structured parameter type that is supported
//	in the Value class.
//
//	Similarly, registerProperty() can be used to create a property that
//	is accessible to both Lua and C++. From C++ the property can be accessed
//	with the getProperty() and setProperty() methods. These are Lua
//	dynamically typed properties, so setting a property to a value of a
//	different type changes the type of that property. For an exception to
//	this, see Node.
//
//	The Lua aspect of the object is a userdata with a single pointer to the
//	C++ instance. This instance contains a pointer back to the userdata.
//	It also contains a Lua reference to the userdata of its prototype and
//	to a Lua table which holds all the property values for the object. The
//	userdatas all point to a common metatable which has C metamethods for
//	index and newindex, as well as gc and others.
//
//	Common Metatable
//	+---------------------------+
//	| Lua Table                 |
//  |                           |
//	| __index                   |
//	| __newindex                | <-----------------------------------+
//	| __call                    |                                     |
//	| __luagc                   |                                     |
//  | __concat                  | <--+                                |
//  | __tostring                |    |                                |
//	| etc.                      |    |                                |
//	+---------------------------+    |                                |
//                                   |                                |
//	Prototype                        |                                |
//	+---------------------------+    |                                |
//	| Lua userdata  | metatable |----+                                |
//	|               +-----------+ <--------------------------+        |
//  |                           | <----+                     |        |
//  |                           |----+ |                     |        |
//  +---------------------------+    | |     to parent       |        |
//                                   | |     prototype       |        |
//  +---------------------------+    | |         ^           |        |
//	| C++ instance              |    | |         |           |        |
//  |                           | <--+ |         |           |        |
//  |    myUserData             |------+         |           |        |
//	|    myPrototype            |----------------+           |        |
//  |                           |                            |        |
//	|    fenv                   |----> +--------------+      |        |
//	|                           |      | Lua table    |      |        |
//	|                           |      |              |      |        |
//  |                           |      |              |      |        |
//  |                           |      +--------------+      |        |
//	|                           |                            |        |
//	|                           |                            |        |
//	+---------------------------+                            |        |
//                                                           |        |
//	Instance                                                 |        |
//	+---------------------------+                            |        |
//	| Lua userdata  | metatable |-------------------------------------+
//	|               +-----------+                            |
//  |                           | <----+                     |
//  |                           |----+ |                     |
//  +---------------------------+    | |                     |
//                                   | |                     |
//  +---------------------------+    | |                     |
//	| C++ instance              |    | |                     |
//  |                           | <--+ |                     |
//  |    myUserData             |------+                     |
//	|    myPrototype            |----------------------------+
//  |                           |
//	|    fenv                   |----> +--------------+
//	|                           |      | Lua table    |
//	|                           |      |              |
//  |                           |      |              |
//  |                           |      +--------------+
//	|                           |
//	|                           |
//	+---------------------------+
//
//////////////////////////////////////////////////////////////////////////////


	#ifdef CDK
	/// Object is the base for every other class used in Fusion content.
	/// It contains string-named properties which can hold values of any type.
	#endif //CDK

	#ifdef SDK
	/// Object is the base for every other class used in Fusion content.
	/// It contains string-named properties which can hold values of any type.
	/// @remarks Base class <i>none</i>
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK

	class Object {
		friend class Args;
		
	protected:
		FUSION_EXPORT Object();
		FUSION_EXPORT virtual ~Object();

	public:
		FUSION_EXPORT static Object*			getClassObject()			{ return _getClassObject(_newObject, "Object", NULL, (void*) &create); } \
		FUSION_EXPORT virtual Object*			newObject()					{ return new Object(); }
		FUSION_EXPORT static Object*			create(int32_t nargs)		{ return _createObject(new Object(), getClassObject(), nargs); }
		
	private:
		static Object* _newObject()	{ return new Object(); }
		
	public:

		// EVERY object subclass must define an initializeClass() method which at least
		// simply returns OK. This is to prevent the base class method from running
		// and defining unnecessary properties of the subclasses
		FUSION_EXPORT virtual ResultType		initializeClass();
		FUSION_EXPORT virtual ResultType		finalizeClass();
		FUSION_EXPORT virtual ResultType		initialize(int32_t nargs);
		FUSION_EXPORT virtual Value				getProperty(const Id& id) const;
		FUSION_EXPORT virtual ResultType		setProperty(const Id& id, const Value& val);
		FUSION_EXPORT virtual Value				callProperty(const Id& id) const;
		FUSION_EXPORT virtual Value				callProperty(const Id& id, const Value& val) const;
		FUSION_EXPORT virtual Value				callProperty(const Id& id, Args& args, int32_t nargs) const;

		FUSION_EXPORT virtual Fusion::ResultType	preInitialize() { return OK; }

		FUSION_EXPORT virtual Value				getValue(HintType=HINT_NONE) const;
		FUSION_EXPORT virtual ResultType		setValue(const Value& val)	{ return OK; }
		FUSION_EXPORT virtual ResultType		toString(String& s) const;
		FUSION_EXPORT virtual double			getNumber() const									{ return M_NAN; }
		FUSION_EXPORT virtual String			getName() const;
		FUSION_EXPORT virtual uint32_t			getElementSize() const								{ return 1; }

		FUSION_EXPORT virtual float*			getFloatV()				{ return NULL; }
		FUSION_EXPORT virtual const float*	getFloatV() const		{ return const_cast<Object*>(this)->getFloatV(); }
		FUSION_EXPORT virtual int32_t*		getInt32V()				{ return NULL; }
		FUSION_EXPORT virtual const int32_t*	getInt32V() const		{ return const_cast<Object*>(this)->getInt32V(); }

		FUSION_EXPORT static bool				isObject(Args& args, int32_t i)
		{
			// see if value at the passed index in the Lua stack
			// is one of our objects.
			if (!args.isUserData(i))
				return false;

			void** ud = (void**) args.getUserData(i);
			return *ud == (void*) OBJ_UD_SIG;
		}

		FUSION_EXPORT virtual Value			valueOf() const;

		FUSION_EXPORT virtual bool			isPrototypeOf(Object* obj) const;

		FUSION_EXPORT virtual String		toString() const
		{
			String s;
			toString(s);
			return s;
		}

		// virtual methods indicating useful things about classes
		FUSION_EXPORT virtual bool			isBoolean() const					{ return false; }
		FUSION_EXPORT virtual bool			isNumber() const					{ return false; }
		FUSION_EXPORT virtual bool			isString() const					{ return false; }
		FUSION_EXPORT virtual bool			isNode() const						{ return false; }
		FUSION_EXPORT virtual bool			isProtoNode() const					{ return false; }

		FUSION_EXPORT bool					isProto() const						{ return myIsProto; }
		FUSION_EXPORT void					setProto(bool b)					{ myIsProto = b; }

		FUSION_EXPORT String				getFileBase() const;

		FUSION_EXPORT virtual void		ref();
		FUSION_EXPORT virtual void		unref();
		FUSION_EXPORT virtual int32_t	getRefCount() const	{ return myRefCount; }
		
		FUSION_EXPORT void				setParent(Value parent);
		FUSION_EXPORT Value				getParent();
		FUSION_EXPORT const Value		getParent() const	{ return (const_cast<Object*>(this))->getParent(); }
		FUSION_EXPORT void				setPrototype(Object* obj);
		FUSION_EXPORT Object*			getPrototype() const;

		// Interface methods
		FUSION_EXPORT virtual void			registerInterface(const String& name, const Value& iface, const String& imp);
		FUSION_EXPORT virtual Object*	queryInterface(const String& name);

		// This method will replace the the C++ instance and table
		// with the ones in the passed object.
		FUSION_EXPORT void assimilate(Object* obj);
		
		FUSION_EXPORT virtual void		addChild(const Value& val);
		FUSION_EXPORT virtual Value		getChild(int32_t i);
		FUSION_EXPORT virtual uint32_t	getNumChildren() const;

		// These methods are called when the corresponding metamethods are called.
		// They use the Lua signature and pass values in and out on the Lua stack for
		// efficiency.
		FUSION_EXPORT virtual int		getIndex(lua_State* l);
		FUSION_EXPORT virtual int		setIndex(lua_State* l);
		FUSION_EXPORT virtual int		call(lua_State* l);
		FUSION_EXPORT virtual bool		hasProperty(Args& args, bool& inProto);
		FUSION_EXPORT virtual bool		hasOwnProperty(const String& prop);

		// methods for installing fenv which allows 'self' to be omitted from member
		// property references.
		FUSION_EXPORT static int		pushautofenv(Args& args);
		FUSION_EXPORT Value				getautofenv();
		
		FUSION_EXPORT Value				createEventFunction(const String& func);

		/// <b>eval(expression)</b><br>
		/// Returns the value of the string <i>expression</i> evaluated as a lua expression.</p>
		FUSION_EXPORT Value				eval(const String& s);

		/// join all elements in an array from 0 to length-1. If sep is passed it is placed
		/// between each element. Otherwise, a comma is used as the separator. If an element
		/// is a string, it is surrounded by double quotes.
		FUSION_EXPORT virtual Fusion::String	join(const Fusion::String& sep) const;

		/// place all passed arguments at the end of an array, starting at length.
		FUSION_EXPORT virtual int			push(Args& args)
		{
			return Object::push(this, args);
		}

		/// insert the passed items before the item at the passed index.
		FUSION_EXPORT virtual void		insert(const Value& src, int32_t at)
		{
			shuffle(src, 0, src.getNum(), 0, at, 0, 0, 1);
		}

		/// remove num items at the passed index.
		///
		/// Note: both numbers are passed as doubles so we can determine if they were set or not
		/// If at is not set, we remove from the end of the array. If num is not set, we remove
		/// one element
		FUSION_EXPORT virtual void		remove(double at, double num)
		{
			int32_t inum = 1;
			if (!IS_NAN(num))
				inum = (int32_t) num;
			
			int32_t iat = IS_NAN(at) ? -inum : ((int32_t) at);
			
			shuffle(Value(), 0, 0, 0, iat, inum, 0, 1);
		}

		/// Insert the passed items before the item at start after deleting
		/// deleteCount items from start.
		FUSION_EXPORT virtual int			splice(Args& args);

		/// shuffle the passed src elements into the current array:
		///
		///		srcStart       - first element of src to use
		///		srcCount       - number of source elements to use in each group
		///		srcSkip        - number of source elements to skip after each group
		///		dstStart       - first location of dst array to start inserting src elements
		///		dstDeleteCount - number of elements in dst to delete in each group
		///		dstSkip        - number of dst elements to skip after each group
		///		repeatCount    - number of times to perform operations on groups
		///
		///	This function combines elements in the src array with the current array. Algorithm
		/// starts by deleting dstDeleteCount elements in the current array starting at dstStart.
		/// Then srcCount elements from src and starting at srcStart are inserted at dstStart.
		/// Then srcStart is updated to be srcCount+srcSkip and dstStart is updated to be
		/// dstDeleteCount+dstSkip. Then the process is repeated repeatCount-1 times.
		///
		/// If src is too short it wraps, but it must contain at least one element.
		/// If srcStart or dstStart are negative, they are considered to be offsets from the end of
		/// their respective arrays rather than from the start. The actual start is obtained from
		/// start' = length + start, so a start of -1 means to start at the last item in the array.
		/// If these values are beyond the end of the array, a value of 0 is used. If any of the
		/// other values are out of range, the algorithm aborts where it left off and the result
		/// is returned.
		FUSION_EXPORT void shuffle(const Value& src, int32_t srcStart, int32_t srcCount, int32_t srcSkip,
								int32_t dstStart, int32_t dstDeleteCount, int32_t dstSkip, 
								int32_t repeatCount);
		
		/// find is used to locate objects with the passed name.
		///
		/// The name is first searched for in the object. If not found, it is searched for in
		/// the object's parent (as set in setParent()). This continues up the parent chain
		/// until the object is found or the parent in NULL. If no object is found, it is
		/// searched for in the global object. The result is returned.
		FUSION_EXPORT Value _find(const String& name, Object* lib);

		/// add the passed object as a child of this object
		FUSION_EXPORT void _addChild(const Value& obj);

		/// add the passed object as a child of this object
		FUSION_EXPORT void _addAttrs(const Value& attrs);

		/// make this the fenv for the passed function
		FUSION_EXPORT void _setfenv(const Value& f);

		/// make this the fenv for the passed function
		FUSION_EXPORT Value _getTable();
		
		/// add the passed function to be called when the passed property is set
		FUSION_EXPORT void	addEventProperty(Value& container, const String& prop, Value& func);

		/// remove the passsed property from the event list
		FUSION_EXPORT void removeEventProperty(const Fusion::String& prop);

	public:
		FUSION_EXPORT Engine* getEngine() const	{ return myEngine; }

	protected:
		FUSION_EXPORT void	setEngine(Engine* engine)		{ myEngine = engine; }
		
		// For all these functions, the this pointer is a passed object
		// and (for all but unm) the other param is passed on the Lua stack.
		// If isop1 is true, this is the left operand and the right operand is
		// at index 2 of the stack. Otherwise this is the right operand and
		// the left operand is at index 1 of the stack.
		FUSION_EXPORT virtual bool		concat(const Value& val, Value& result, bool isop1) const;
		FUSION_EXPORT virtual bool		add(const Value& val, Value& result, bool isop1) const		{ return false; }
		FUSION_EXPORT virtual bool		sub(const Value& val, Value& result, bool isop1) const		{ return false; }
		FUSION_EXPORT virtual bool		mul(const Value& val, Value& result, bool isop1) const		{ return false; }
		FUSION_EXPORT virtual bool		div(const Value& val, Value& result, bool isop1) const		{ return false; }
		FUSION_EXPORT virtual bool		pow(const Value& val, Value& result, bool isop1) const		{ return false; }
		FUSION_EXPORT virtual bool		unm(Value& result) const									{ return false; }
		FUSION_EXPORT virtual bool		lt(const Value& val, bool isop1) const						{ return false; }
		FUSION_EXPORT virtual bool		le(const Value& val, bool isop1) const						{ return false; }
		FUSION_EXPORT virtual bool		eq(const Value& val, bool isop1) const						{ return false; }

		FUSION_EXPORT static Object* _createObject(Object* obj, Object* proto, int32_t nargs);
		FUSION_EXPORT static Object* _getClassObject(Object* (*objfunc)(), const char* name, Object* parent, void* id);
		FUSION_EXPORT static void reportNotFusionObjectError();

		// Virtual function registration

		// register a generic function which takes args and returns its value(s) on the stack,
		// returning the number of results on the stack.
		template<typename Callee>
			FUSION_EXPORT void registerFunction(const char* name, int (Callee::*func)(Args& args))
		{
			Args args(getEngine());
			_registerSetup(name, *((BaseFunc*) (void**) &func), args);
			args.push(thunk<Callee>, 1);
			_registerFinish(args);
		}

		template<typename Callee>
			FUSION_EXPORT void registerFunction(const char* name, int (Callee::*func)(Args& args) const)
		{
			Args args(getEngine());
			_registerSetup(name, *((BaseFunc*) (void**) &func), args);
			args.push(constthunk<Callee>, 1);
			_registerFinish(args);
		}

		FUSION_EXPORT void registerStaticFunction(const char* name, int (*func)(Args& args));

		// These first two thunks expect a function signature of:
		//
		//		int Callee::func(Args& args)
		//				or
		//		int Callee::func(Args& args) const
		template<typename Callee>
		static int thunk(lua_State* s)
		{
			typedef int (Callee::*F)(Args& args);
			union { F f; void* p; } u;
			u.f = NULL;
			u.p = _getFuncUpvalue(s);
			Args args(s);
			Callee *obj = _getCallee<Callee>(args, 1);
			if (!_checkObj(obj,args)) {
				args.clear();
				return 0;
			}
			return (obj->*(u.f))(args);
		}
		
		template<typename Callee>
		static int constthunk(lua_State* s)
		{
			typedef int (Callee::*F)(Args& args) const;
			union { F f; void* p; } u;
			Args args(s);
			u.f = NULL;
			u.p = args.getUserData(Args::getUpValueIndex(1));
			Callee *obj = _getCallee<Callee>(args, 1);
			if (!_checkObj(obj,args)) {
				args.clear();
				return 0;
			}
			return (obj->*(u.f))(&args);
		}

		static int staticargsthunk(lua_State* s);

	private:
		typedef void (Object::*BaseFunc)();

		FUSION_EXPORT void _registerSetup(const char* name, BaseFunc func, Args& args)
		{
			union { BaseFunc f; void* p; } u;
			u.f = func;
			args.push(this);
			args.push(name);
			args.push(u.p);
		}

		FUSION_EXPORT void _registerFinish(Args& args) {
			// on entry the stack has: this,name,data
			// set the entry with name as the key and
			// data as the value on the table associated
			// with this, then pop this
			args.pushfenv(-3);
			args.replace(-4);
			args.setTable(-3, true);
			args.pop(1);
		}

		template<typename Callee>
		static Callee* _getCallee(Args& args, int32_t i)
		{
			Object* obj = args.getObject(i);
			if (obj == NULL)
				return NULL;
			Callee* c = dynamic_cast<Callee*>(obj);
			if (c == NULL) {
				// try valueOf
				c = dynamic_cast<Callee*>(obj->valueOf().getObject());
			}
			return c;
		}

		FUSION_EXPORT static void* _getFuncUpvalue(lua_State* s);

		// include the remainder of the registration functions and thunks
#include "thunks.h"

	protected:
		FUSION_EXPORT void pushPrototype(Args& args) const		{ args.pushRef(myPrototype); }
		FUSION_EXPORT void* getUserData() const					{ return myUserData; }

		// common array access methods
		FUSION_EXPORT static int push(Object* obj, Args& args);

		// Lua metamethods
		FUSION_EXPORT static int __index(lua_State* l)
		{
			Args args(l);
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				args.clear();
				return 0;
			}
			return self->getIndex(l);
		}

		FUSION_EXPORT static int __newindex(lua_State* l)
		{
			Args args(l);
			
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				args.clear();
				return 0;
			}
			return self->setIndex(l);
		}

		FUSION_EXPORT static int __call(lua_State* l)
		{
			Args args(l);
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				args.clear();
				return 0;
			}
			return self->call(l);
		}

		FUSION_EXPORT static int __luagc(lua_State* l);
		
		FUSION_EXPORT static int __tostring(lua_State* l)
		{
			Args args(l);
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}

			String s;
			self->toString(s);
			args.clear();
			args.push(s);
			return 1;
		}

		FUSION_EXPORT static int __concat(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}

			Value result;
			if (!self->concat(args[isop1?2:1], result, isop1))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __add(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			Value result;
			if (!self->add(args[isop1?2:1], result, isop1))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __sub(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			Value result;
			if (!self->sub(args[isop1?2:1], result, isop1))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __mul(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			Value result;
			if (!self->mul(args[isop1?2:1], result, isop1))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __div(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			Value result;
			if (!self->div(args[isop1?2:1], result, isop1))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __pow(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			Value result;
			if (!self->pow(args[isop1?2:1], result, isop1))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __unm(lua_State* l)
		{
			Args args(l);
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				args.clear();
				return 0;
			}
			Value result;
			if (!self->unm(result))
				return 0;
			args.push(result);
			return 1;
		}

		FUSION_EXPORT static int __eq(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}

			args.push(self->eq(args[isop1?2:1], isop1));
			return 1;
		}

		FUSION_EXPORT static int __lt(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			args.push(self->lt(args[isop1?2:1], isop1));
			return 1;
		}

		FUSION_EXPORT static int __le(lua_State* l)
		{
			Args args(l);
			bool isop1 = true;
			Object* self = dynamic_cast<Object*>(args.getObject(1));
			if (self == NULL) {
				isop1 = false;
				self = dynamic_cast<Object*>(args.getObject(2));;
				if (self == NULL) {
					args.clear();
					return 0;
				}
			}
			args.push(self->le(args[isop1?2:1], isop1));
			return 1;
		}

	private:
		// ref counting
		int32_t		myRef;
		int32_t		myRefCount;
		int32_t		myPrototype;
		void**		myUserData;
		Engine*		myEngine;
		int32_t		myParent;
		
		OrderedArray<String,Value>*	myEventList;

		// bit flags
		bool		myIsProto : 1;
		bool		myIsDeleted : 1;

		// see if obj is null, if so print an error and return false
		FUSION_EXPORT static void _printObjError(Args& args);
		FUSION_EXPORT static bool _checkObj(void* obj, Args& args)
		{
			if (obj == NULL) {
				_printObjError(args);
				return false;
			}
			return true;
		}

		static int		_envindex(lua_State* L);
		static int		_envnewindex(lua_State* L);

	};

} // end namespace Fusion
