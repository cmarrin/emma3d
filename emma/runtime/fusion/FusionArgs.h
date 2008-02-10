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
#include "FusionValue.h"

struct lua_State;
typedef int (*lua_CFunction) (lua_State *L);

namespace Fusion {
	// callback to allow handling of push
	typedef bool (*ArgsPushHandler)(Args& args, const Value& val);

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Args
	//
	//  Wrapper around argv/argc
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_CW_EXPORT FUSION_EXPORT Args {
	public:
		Args()				{ myState = NULL; }
		Args(lua_State* l)	{ myState = l; }
		Args(Engine* e)		{ _initialize(e); }
		Args(IEngine* e)	{ _initialize((Engine*) e); }
		Args(const Args& a)	{ myState = a.getState(); }
		virtual ~Args()		{ }

		FUSION_CW_EXPORT void	open();
		FUSION_CW_EXPORT void	close();

		void	clear() { pop(getNum()); }

		FUSION_CW_EXPORT static int32_t upvalueindex(int32_t i);

		FUSION_CW_EXPORT void	push(const Value& val);
		FUSION_CW_EXPORT void	push(Object* obj);
		void					push(const Object* obj)		{ push(const_cast<Object*>(obj)); }

		FUSION_CW_EXPORT void	push(lua_CFunction f, int32_t nupvalues = 0);
		FUSION_CW_EXPORT void	pushProperty(const char* s);
		FUSION_CW_EXPORT void	pushProperty(int32_t index);
		FUSION_CW_EXPORT void	push(void* u);
		FUSION_CW_EXPORT void	push(bool b);
		FUSION_CW_EXPORT void	push(double d);
		void					push(float f)							{ push((double) f); }
		void					push(int32_t i)							{ push((double) i); }
		void					push(uint32_t i)						{ push((double) i); }
		FUSION_CW_EXPORT void	push(const String& s)				{ push(s.getString(), s.getLength()); }
		FUSION_CW_EXPORT void	push(const char* s, int32_t len=-1);
		FUSION_CW_EXPORT void	push();
		FUSION_CW_EXPORT void	pushProperty(const char*s, int32_t i, bool raw=false);
		FUSION_CW_EXPORT void	pushProperty(int32_t index, int32_t i);
		// key is on TOS
		void	pushTable(int32_t i, bool raw=false);

		// for these calls the value to set is on TOS
		FUSION_CW_EXPORT void	setProperty(const char* s);
		FUSION_CW_EXPORT void	setProperty(int32_t index);
		FUSION_CW_EXPORT void	setProperty(const char* s, int32_t i, bool raw=false);
		FUSION_CW_EXPORT void	setProperty(int32_t index, int32_t i);

		FUSION_CW_EXPORT void	setTable(int32_t i, bool raw=false);
		FUSION_CW_EXPORT void	setMetatable(int32_t i);
		FUSION_CW_EXPORT void	pushMetatable(int32_t i);
		FUSION_CW_EXPORT int32_t	getTableSize(int32_t i);

		FUSION_CW_EXPORT virtual void			get(int32_t i, Value& val) const;
		FUSION_CW_EXPORT virtual Object*		getObject(int32_t i) const;
		FUSION_CW_EXPORT virtual const char*	getString(int32_t i) const;
		FUSION_CW_EXPORT virtual const char*	getString(int32_t i, size_t& size) const;
		FUSION_CW_EXPORT virtual double			getNumber(int32_t i) const;
		FUSION_CW_EXPORT virtual void*			getUserData(int32_t i) const;

		Value operator[](int i) const
		{
			Value val;
			get(i, val);
			return val;
		}

		virtual int32_t getNum() const;

		FUSION_CW_EXPORT void	pop(uint32_t n=1);
		FUSION_CW_EXPORT void	dup(int32_t i);
		FUSION_CW_EXPORT void	remove(int32_t i);
		FUSION_CW_EXPORT void	replace(int32_t i);
		FUSION_CW_EXPORT void	insert(int32_t i);

		FUSION_CW_EXPORT bool	isNil(int32_t i) const;
		FUSION_CW_EXPORT bool	isTable(int32_t i) const;
		FUSION_CW_EXPORT bool	isLightUserData(int32_t i) const;
		FUSION_CW_EXPORT bool	isUserData(int32_t i) const;
		FUSION_CW_EXPORT bool	isFunction(int32_t i) const;
		FUSION_CW_EXPORT bool	isString(int32_t i) const;
		FUSION_CW_EXPORT bool	isNumber(int32_t i) const;
		FUSION_CW_EXPORT bool	isBoolean(int32_t i) const;

		FUSION_CW_EXPORT bool	isCallable(int32_t i);

		FUSION_CW_EXPORT void	createTable();
		FUSION_CW_EXPORT void*	createUserData(size_t size);
		FUSION_CW_EXPORT bool	loadString(const char* s, const char* name);
		FUSION_CW_EXPORT void	concat(int32_t n);
		FUSION_CW_EXPORT int32_t	next(int32_t i);
		FUSION_CW_EXPORT bool	isEqual(const char* s, int32_t i) const;
		FUSION_CW_EXPORT bool	isEqual(int32_t i1, int32_t i2, bool raw) const;
		FUSION_CW_EXPORT void	pushWhere(int32_t level) const;
		FUSION_CW_EXPORT int32_t	call(int32_t nargs, int32_t nresults, int32_t errfunc=0);
		FUSION_CW_EXPORT void	setfenv(int32_t i);
		FUSION_CW_EXPORT void	pushfenv(int32_t i);

		FUSION_CW_EXPORT int32_t ref();
		FUSION_CW_EXPORT void unref(int32_t r);
		FUSION_CW_EXPORT void pushRef(int32_t r);

		FUSION_CW_EXPORT int32_t weakref();
		FUSION_CW_EXPORT void weakunref(int32_t r);
		FUSION_CW_EXPORT void pushWeakRef(int32_t r);

		lua_State*	getState() const		{ return myState; }

		String	getWhere(int32_t level)
		{
			pushWhere(level);
			String s = getString(-1);
			pop();
			return s;
		}

		static int32_t getUpValueIndex(int32_t i);

		FUSION_CW_EXPORT void argerror (int32_t narg, const char *extramsg);
		FUSION_CW_EXPORT void error();

		// parse the passed string into numbers, strings and bools
		// placing the values into a table which is returned on TOS.
		// whitespace between values includes comma.
		void parseString(const String& str);

	private:
		void		_initialize(Engine* e);
		
		lua_State*	myState;
	};

} // end namespace Emma
