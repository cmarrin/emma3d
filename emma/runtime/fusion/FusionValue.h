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

#include "Fusion.h"
#include "FusionString.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
#include "FusionVec4f.h"
#include "FusionMatrix.h"
#include "FusionRotation.h"
#include "FusionColor3f.h"
#include "FusionColor4f.h"

struct lua_State;
typedef int (*lua_CFunction) (lua_State *L);

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Id
	//
	//  Holds a string or numeric identifier
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Id {
	public:
		Id()		
		{
			myIsInt = true;
			myValue.i = 0; 
		}

		Id(int32_t i)
		{ 
			myIsInt = true;
			myValue.i = 0; 
			setValue(i); 
		}

		Id(uint32_t i)
		{ 
			myIsInt = true;
			myValue.i = 0; 
			setValue(i); 
		}

		Id(const String& s)	
		{
			myIsInt = true;
			myValue.i = 0; 
			setValue(s.getString()); 
		}

		Id(const char* s)
		{ 
			myIsInt = true;
			myValue.i = 0; 
			setValue(s); 
		}

		Id(const Id& id)
		{
			myIsInt = true;
			setValue(id);
		}

		virtual ~Id()		{ if (!myIsInt && myValue.s != NULL) delete myValue.s; } 

		Id &		operator =(const Id& v)
		{
			setValue(v);
			return *this;
		}

		void setValue(int32_t i)		{ myValue.i = i; }
		void setValue(const char* s)
		{
			if (!myIsInt && myValue.s != NULL) {
				delete myValue.s;
			}

			// duplicate the string
			size_t len = strlen(s)+1;
			myValue.s = new char[len];
			memcpy(myValue.s, s, len);
			myIsInt = false;
		}

		void setValue(const Id& id)
		{
			if (id.isInt()) {
				setValue(id.getInt());
			}
			else {
				setValue(id.getBuffer());
			}
		}

		bool isInt() const			{ return myIsInt; }
		bool isString() const		{ return !isInt(); }

		FUSION_CW_EXPORT int32_t			getInt() const;
		const char*		getBuffer() const	{ return myIsInt ? NULL : myValue.s; }

		FUSION_EXPORT friend bool operator ==(const Id& id1, const Id& id2)
		{
			if (id1.myIsInt) {
				if (id2.myIsInt) {
					return id1.myValue.i == id2.myValue.i;
				}
				return String(id1.myValue.i).getString() == id2.myValue.s;
			}
			if (id2.myIsInt) {
				return id1.myValue.s == String(id2.myValue.i).getString();
			}
			return strcmp(id1.myValue.s, id2.myValue.s) == 0;
		}

		FUSION_EXPORT friend bool operator ==(const Id& id1, const String& id2)
		{ return id1 == id2.getString(); }

		FUSION_EXPORT friend bool operator ==(const Id& id1, const char* id2)
		{
			if (id1.myIsInt) {
				return String(id1.myValue.i) == id2;
			}
			return strcmp(id1.myValue.s, id2) == 0;
		}

		FUSION_EXPORT friend bool operator ==(const String& id1, const Id& id2)
		{ return id1.getString() == id2; }

		FUSION_EXPORT friend bool operator ==(const char* id1, const Id& id2)
		{
			if (id2.myIsInt) {
				return String(id2.myValue.i) == id1;
			}
			return strcmp(id2.myValue.s, id1) == 0;
		}

		FUSION_EXPORT friend bool operator !=(const Id& id1, const Id& id2)
		{ return !(id1 == id2); }

		FUSION_EXPORT friend bool operator !=(const Id& id1, const String& id2)
		{ return !(id1 == id2); }

		FUSION_EXPORT friend bool operator !=(const Id& id1, const char* id2)
		{ return !(id1 == id2); }

		FUSION_EXPORT friend bool operator !=(const String& id1, const Id& id2)
		{ return !(id1 == id2); }

		FUSION_EXPORT friend bool operator !=(const char* id1, const Id& id2)
		{ return !(id1 == id2); }

	private:
		bool myIsInt;
		union {
			int32_t		i;
			char*	s;
		} myValue;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Value
	//
	//  Wrapper around a Lua objects, with Fusion specific operations
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_CW_EXPORT FUSION_EXPORT Value {
		friend class Args;

	public:
		// Note: T_FLOATARRAY and T_INT32ARRAY never appear in the type field. They
		// always appears as a userdata. But this is used to determine if
		// the userdata is a FloatArray or Int32Array so it can be converted to and 
		// from a vector
		enum ValueType { T_BOOLEAN, T_INT32, T_INT64, T_NUMBER, T_UTF8STRING, 
						 T_OBJECT, T_TABLE, T_FUNCTION, T_ID_S, T_ID_I, 
						 T_VEC2F, T_VEC3F, T_VEC4F, T_ROTATION, T_COLOR3F, T_COLOR4F, 
						 T_MATRIX, T_USERDATA, T_LIGHTUSERDATA, 
						 T_FLOATARRAY, T_INT32ARRAY, T_NIL, T_UNDEFINED };

		Value()						 : myState(NULL), myType(T_INT32)	  { setValue(); }
		Value(double v)				 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(int32_t v)			 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(int64_t v)			 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Id& v)			 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const String& s)		 : myState(NULL), myType(T_INT32)	  { setValue(s); }
		Value(const char* s)		 : myState(NULL), myType(T_INT32)	  { setValue(s); }
		Value(bool v)				 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(Object* obj)			 : myState(NULL), myType(T_INT32)	  { setValue(obj); }
		Value(void* v)				 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Value& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Vec2f& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Vec3f& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Vec4f& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Rotation& v)	 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Color3f& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Color4f& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(const Matrix& v)		 : myState(NULL), myType(T_INT32)	  { setValue(v); }
		Value(lua_CFunction f)		 : myState(NULL), myType(T_INT32)	  { setValue(f); }

		virtual ~Value()	{ _clearValue(); }

		// type conversion
		Value(int8_t v)				{ myState = NULL; myType = T_INT32; setValue((int32_t) v); }
		Value(uint8_t v)			{ myState = NULL; myType = T_INT32; setValue((int32_t) v); }
		Value(int16_t v)			{ myState = NULL; myType = T_INT32; setValue((int32_t) v); }
		Value(uint16_t v)			{ myState = NULL; myType = T_INT32; setValue((int32_t) v); }
		Value(uint32_t v)			{ myState = NULL; myType = T_INT32; setValue((int32_t) v); }
		Value(uint64_t v)			{ myState = NULL; myType = T_INT32; setValue((int64_t) v); }
		Value(float v)				{ myState = NULL; myType = T_INT32; setValue(v); }

		operator Object*() const		{ return getObject(); }
		operator bool() const			{ return getBoolean(); }
		operator int8_t() const			{ return (int8_t) getInt32(); }
		operator uint8_t() const		{ return (uint8_t) getInt32(); }
		operator int16_t() const		{ return (int16_t) getInt32(); }
		operator uint16_t() const		{ return (uint16_t) getInt32(); }
		operator int32_t() const		{ return (int32_t) getInt32(); }
		operator uint32_t() const		{ return (uint32_t) getInt32(); }
		operator int64_t() const		{ return (int64_t) getInt64(); }
		operator uint64_t() const		{ return (uint64_t) getInt64(); }
		operator float() const			{ return (float) getNumber(); }
		operator double() const			{ return getNumber(); }
		operator String() const		{ return getString(); }
		operator void*() const			{ return getUserData(); }
		operator Id() const				{ return getId(); }
		operator ResultType() const		{ return (ResultType) getInt32(); }
		operator Vec2f() const			{ Vec2f v; getValue(v); return v; }
		operator Vec3f() const			{ Vec3f v; getValue(v); return v; }
		operator Vec4f() const			{ Vec4f v; getValue(v); return v; }
		operator Rotation() const		{ Rotation v; getValue(v); return v; }
		operator Color3f() const		{ Color3f v; getValue(v); return v; }
		operator Color4f() const		{ Color4f v; getValue(v); return v; }
		operator Matrix() const			{ Matrix m; getValue(m); return m; }

		Value &		operator =(const Value& v)
		{
			setValue(v);
			return *this;
		}

		bool	isNil() const			{ return myType == T_NIL; }
		bool	isUndefined() const		{ return myType == T_UNDEFINED; }
		bool	isBoolean() const		{ return myType == T_BOOLEAN; }
		bool	isInt32() const			{ return myType == T_INT32; }
		bool	isInt64() const			{ return myType == T_INT64; }
		bool	isId() const			{ return myType == T_ID_S || myType == T_ID_I; }
		bool	isNumber() const		{ return myType == T_NUMBER; }
		bool	isObject() const		{ return myType == T_OBJECT; }
		bool	isLightUserData() const	{ return myType == T_LIGHTUSERDATA; }
		bool	isUserData() const		{ return myType == T_USERDATA; }
		bool	isString() const		{ return myType == T_UTF8STRING || myType == T_ID_S; }
		bool	isTable() const			{ return myType == T_TABLE; }
		bool	isFunction() const		{ return myType == T_FUNCTION; }
		bool	isVec2f() const			{ return getType() == T_VEC2F; }
		bool	isVec3f() const			{ return getType() == T_VEC3F; }
		bool	isVec4f() const			{ return getType() == T_VEC4F; }
		bool	isRotation() const		{ return getType() == T_ROTATION; }
		bool	isColor3f() const		{ return getType() == T_COLOR3F; }
		bool	isColor4f() const		{ return getType() == T_COLOR4F; }
		bool	isMatrix() const		{ return getType() == T_MATRIX; }

		FUSION_CW_EXPORT virtual uint32_t		getElementSize() const;
		FUSION_CW_EXPORT virtual uint32_t		getNum() const;
		FUSION_CW_EXPORT virtual void			setNum(uint32_t n);
		FUSION_CW_EXPORT virtual Value			getProperty(const Id& id) const;
		FUSION_CW_EXPORT virtual ResultType		setProperty(const Id&, const Value&);
		FUSION_CW_EXPORT virtual bool			hasProperty(const Id& id) const;
		
		FUSION_CW_EXPORT virtual bool			isCallable() const;
		FUSION_CW_EXPORT virtual bool			isPropertyCallable(const Id& id) const
		{
			Value val = getProperty(id);
			return val.isCallable();
		}
		
		FUSION_CW_EXPORT bool					isPrototypeOf(Object* obj) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1, const Value& val2) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
															const Value& val5) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
															const Value& val5, const Value& val6) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
															const Value& val5, const Value& val6, const Value& val7) const;
		FUSION_CW_EXPORT virtual Value			callProperty(const Id& id, Args& args, int32_t nargs) const;
		
		FUSION_CW_EXPORT virtual Value			callValue() const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1) const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1, const Value& val2) const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1, const Value& val2, const Value& val3) const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4) const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
															const Value& val5) const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
															const Value& val5, const Value& val6) const;
		FUSION_CW_EXPORT virtual Value			callValue(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
															const Value& val5, const Value& val6, const Value& val7) const;
		FUSION_CW_EXPORT virtual Value			callValue(Args& args, int32_t nargs) const;
		
		FUSION_CW_EXPORT virtual Object*		create() const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1) const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1, const Value& val2) const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1, const Value& val2, const Value& val3) const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1, const Value& val2, const Value& val3, const Value& val4) const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
														const Value& val5) const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
														const Value& val5, const Value& val6) const;
		FUSION_CW_EXPORT virtual Object*		create(const Value& val1, const Value& val2, const Value& val3, const Value& val4, 
														const Value& val5, const Value& val6, const Value& val7) const;
		FUSION_CW_EXPORT virtual Object*		create(Args& args, int32_t nargs) const;
		
		virtual void			setValue()						{ _clearValue(); myType = T_UNDEFINED; }

		virtual void	setValue(double v)
		{
			_clearValue();
			myType = T_NUMBER;
			myValue.d = v;
		}

		virtual void	setValue(int32_t v)
		{
			_clearValue();
			myType = T_INT32;
			myValue.i = v;
		}

		virtual void	setValue(int64_t v)
		{
			_clearValue();
			myType = T_INT64;
			myValue.i64 = v;
		}

		virtual void	setValue(const Id& id)
		{
			_clearValue();
			if (id.isInt()) {
				myType = T_ID_I;
				myValue.i = id.getInt();
			}
			else {
				myType = T_ID_S;

				// duplicate the string
				size_t len = strlen(id.getBuffer())+1;
				myValue.us = new char[len];
				memcpy(myValue.us, id.getBuffer(), len);
			}
		}

		virtual void	setValue(const String& s)		{ setValue(s.getString()); }

		virtual void	setValue(const char* s)
		{
			_clearValue();
			myType = T_UTF8STRING;

			// duplicate the string
			size_t len = strlen(s)+1;
			myValue.us = new char[len];
			memcpy(myValue.us, s, len);
		}

		virtual void	setValue(bool v)
		{
			_clearValue();
			myType = T_BOOLEAN;
			myValue.i = v ? 1 : 0;
		}

		virtual void	setValue(const Object* obj)		{ setValue(reinterpret_cast<Object*>(const_cast<Object*>(obj))); }
		virtual void	setValue(Object* obj);
		virtual void	setValue(lua_CFunction f);
		
		virtual void	setValue(void* p)
		{
			_clearValue();
			if (p == NULL) {
				myType = T_NIL;
			}
			else {
				myType = T_LIGHTUSERDATA;
				myValue.ptr = p;
			}
		}
		
		virtual void	setValue(const Vec2f& v)
		{
			_clearValue();
			setType(T_VEC2F);
			myValue.vec[0] = v[0];
			myValue.vec[1] = v[1];
		}

		virtual void	setValue(const Vec3f& v)
		{
			_clearValue();
			setType(T_VEC3F);
			myValue.vec[0] = v[0];
			myValue.vec[1] = v[1];
			myValue.vec[2] = v[2];
		}

		virtual void	setValue(const Vec4f& v)
		{
			_clearValue();
			setType(T_VEC4F);
			myValue.vec[0] = v[0];
			myValue.vec[1] = v[1];
			myValue.vec[2] = v[2];
			myValue.vec[3] = v[3];
		}

		virtual void	setValue(const Rotation& v)
		{
			_clearValue();
			setType(T_ROTATION);
			myValue.vec[0] = v[0];
			myValue.vec[1] = v[1];
			myValue.vec[2] = v[2];
			myValue.vec[3] = v[3];
		}

		virtual void	setValue(const Color3f& v)
		{
			_clearValue();
			setType(T_COLOR3F);
			myValue.vec[0] = v[0];
			myValue.vec[1] = v[1];
			myValue.vec[2] = v[2];
		}

		virtual void	setValue(const Color4f& v)
		{
			_clearValue();
			setType(T_COLOR4F);
			myValue.vec[0] = v[0];
			myValue.vec[1] = v[1];
			myValue.vec[2] = v[2];
			myValue.vec[3] = v[3];
		}

		virtual void	setValue(const Matrix& m)
		{
			// optimization
			if (getType() == T_MATRIX) {
				*(myValue.mat) = m;
			}
			else {
				_clearValue();
				setType(T_MATRIX);
				myValue.mat = new Matrix(m);
			}
		}
		
		FUSION_CW_EXPORT virtual void			setValue(Args& args, int32_t i);
		FUSION_CW_EXPORT virtual void			setValue(const Value& v);
		
		FUSION_CW_EXPORT virtual Id				getId() const;
		FUSION_CW_EXPORT virtual bool			getBoolean() const;
		FUSION_CW_EXPORT virtual double			getNumber() const;
		FUSION_CW_EXPORT virtual int32_t		getInt32() const;
		FUSION_CW_EXPORT virtual int64_t		getInt64() const;
		FUSION_CW_EXPORT virtual bool			getString(String& s) const;
		FUSION_CW_EXPORT virtual String			getString() const;
		FUSION_CW_EXPORT virtual void			getString(const char*&);
		FUSION_CW_EXPORT virtual Object*		getObject() const;
		FUSION_CW_EXPORT virtual void*			getUserData() const;
		FUSION_CW_EXPORT virtual float*			getFloatV();
		virtual const float*					getFloatV() const			{ return const_cast<Value*>(this)->getFloatV(); }
		FUSION_CW_EXPORT virtual int32_t*		getInt32V();
		virtual const int32_t*					getInt32V() const			{ return const_cast<Value*>(this)->getInt32V(); }
		FUSION_CW_EXPORT virtual bool			getValue(bool& v) const		{ v = getBoolean(); return true; }
		FUSION_CW_EXPORT virtual bool			getValue(int32_t& v) const	{ v = getInt32(); return true; }
		FUSION_CW_EXPORT virtual bool			getValue(float& v) const	{ v = (float) getNumber(); return true; }
		FUSION_CW_EXPORT virtual bool			getValue(double& v) const	{ v = getNumber(); return true; }
		FUSION_CW_EXPORT virtual bool			getValue(String& v) const { getString(v); return true; }

		FUSION_CW_EXPORT virtual bool			getValue(Vec2f& v) const;
		FUSION_CW_EXPORT virtual bool			getValue(Vec3f& v) const;
		FUSION_CW_EXPORT virtual bool			getValue(Vec4f& v) const;
		FUSION_CW_EXPORT virtual bool			getValue(Rotation& v) const;
		FUSION_CW_EXPORT virtual bool			getValue(Color3f& v) const;
		FUSION_CW_EXPORT virtual bool			getValue(Color4f& v) const;
		FUSION_CW_EXPORT virtual bool			getValue(Matrix& m) const;
		
		ValueType				getType() const			{ return myType; }
		void					setType(ValueType t)	{ myType = t; }

		lua_State*				getState()				{ return myState; }
		int32_t					getRef() const
		{
			return (myType == T_TABLE || myType == T_USERDATA || myType == T_FUNCTION) ? myValue.i : 0;
		}

		FUSION_CW_EXPORT	virtual ResultType		_callValue(Args& args, int32_t nargs, Value& retval) const;
		static ResultType	doCall(const Id& id, Args& args, int32_t nargs, Value& retval);
		
		static Value		createTable();
		
		void				insert(int32_t i, const Value& val);
		void				insert(const Value& val)				{ insert(-1, val); }
		
		Value				remove(int32_t i);
		Value				remove()						{ return remove(-1); }
		
		void				copyArray(const Value& _val);
		
		Value				parse()
		{
			Value val;
			_parseString(getString(), val);
			return val;
		}

		class Iterator;

	protected:
		int32_t		_copyTable(int32_t t);
		void		_clearTable(int32_t t);
		void		_setTableProperty(int32_t t, const Id& id, const Value& val);
		void		_getTableProperty(int32_t t, const Id& id, Value& val) const;

		uint32_t	_getTableSize(int32_t t) const; 

		Value		_makeVector(ValueType t) const;
		bool		_setVectorProperty(int32_t i, double v);
		float*		_getVectorFloatV();
		static void	_parseString(const char* str, Value& val);

		void _clearValue()
		{
			switch(myType) {
				case T_MATRIX:
					delete myValue.mat;
					myValue.mat = NULL;
					break;
				case T_ID_S:
				case T_UTF8STRING:
					if (myValue.us != NULL) {
						delete myValue.us;
						myValue.us = NULL;
					}
					break;
				case T_TABLE:
				case T_FUNCTION:
				case T_USERDATA:
					_clearTable(myValue.i);
					myValue.i = 0;
					break;
			}
		}

	private:
		ValueType	myType;
		union {
			int32_t			i;
			double			d;
			int64_t			i64;
			Object*			obj;
			void*			ptr;
			char*			us;
			Matrix*			mat;
			float			vec[4];
		} myValue;

		lua_State* myState;
	};
	
	/**
	 * Property iterator class
	 * Handy class for iterating over all of the properties of an object.
	 * Example usage:
	 *   for ( Object::Iterator i(this); !i.isDone(); i.next() ) {
	 *       Value key = i.key();
	 *       Value val = i.value();
	 *       ... do something with key and val ...
	 *   }
	 */		
	class Value::Iterator {
	public:
		Iterator(const Value& val);		~Iterator() { }
		
		bool isDone() { return myCurProp.isUndefined(); }
		void next();
		Value key() { return myCurProp; }
		Value value() { return myCurVal; }
			
	private:
		Value		myTable;
		Value		myCurProp, myCurVal;
	};

} // end namespace Fusion
