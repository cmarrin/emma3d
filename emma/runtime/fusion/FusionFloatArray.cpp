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

#include "FusionFloatArray.h"
#include "FusionArgs.h"
#include "FusionEngine.h"

using namespace Fusion;

//
// Set value from a float *
//
void 
FloatArray::setValue(const float *a, uint32_t n)
{
	myArray.setNum(n);
    memcpy(&(myArray[0]), a, n*sizeof(float));
}

//========== Lua Support ==========

static int __index(lua_State* L)
{
	Args args(L);
	if (args.isNumber(-1)) {
		FloatArray* a = (FloatArray*) args.getUserData(-2);
		int32_t index = (int32_t) args.getNumber(-1);
		if (index < 0 || index >= (int32_t) a->getNum()) {
			args.push("index out of range for FloatArray");
			args.error();
			return 0;
		}
		
		args.push((*a)[index]);
	}
	else if (args.isString(-1)) {
		// look in the metatable
		args.pushProperty("__FloatArray_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	
	return 1;
}

static int __newindex(lua_State* L)
{
	// stack:obj,prop,val
	Args args(L);
	if (args.isNumber(-2)) {
		FloatArray* a = (FloatArray*) args.getUserData(-3);
		int32_t index = (int32_t) args.getNumber(-2);
		if (index < 0) {
			args.push("index out of range for FloatArray");
			args.error();
			return 0;
		}
		
		if (index >= (int32_t) a->getNum())
			a->setNum(index+1);
		
		(*a)[index] = (float) args[-1].getNumber();
		return 0;
	}
	else {
		args.push("invalid property for FloatArray");
		args.error();
		return 0;
	}
}

static int __call(lua_State* L) { Args args(L); FloatArray::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	FloatArray* a = (FloatArray*) args.getUserData(1);
	if (a == NULL)
		return 0;
		
	String s("[ ");
	for (uint32_t i = 0; i < a->getNum(); ++i) {
		if (i != 0)
			s += ", ";
		s += (*a)[i];
	}
	
	s += " ]";
	args.push(s);
	return 1;
}

static void
__setargs(Args& args, int32_t nargs)
{
	// stack: arg0,...,argn,obj
	//        arg,obj
	//
	// if there is only one arg and it
	// is a number, set the FloatArray length
	// to this number.
	if (nargs >= 2) {
		FloatArray* a = (FloatArray*) args.getUserData(-1);
		
		if (nargs == 2) {
			// passed in a size
			a->setNum((uint32_t) args[-2].getNumber());
			return;
		}
		
		uint32_t n = nargs - 1;
		a->setNum(n);

		for (uint32_t i = 0; i < n; ++i)
			(*a)[i] = (float) args[i-nargs].getNumber();
	}
	
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
FloatArray::create(Args& args, int32_t nargs)
{
	void* newa = args.createUserData(sizeof(FloatArray));
	
	// FloatArray is garbage
	FloatArray aa;
	memcpy(newa, &aa, sizeof(FloatArray));
	
	args.pushProperty("__FloatArray_mt");
	if (args.isNil(-1)) {
		// create the metatable
		args.pop();
		args.createTable();
		args.push(__index);
		args.setProperty("__index", -2);
		args.push(__newindex);
		args.setProperty("__newindex", -2);
		args.push(__call);
		args.setProperty("__call", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);

		// get the type from Value
		FloatArray a;
		args.push(Value((int32_t) Value::T_FLOATARRAY));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__FloatArray_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}

Value
FloatArray::create(const Vector<float>& a)
{
	Args args(Engine::getEngine());
	create(args,0);
	Value val = args[-1];
	args.pop();
	val.setNum(a.getNum());
	memcpy(val.getFloatV(), &a[0], a.getNum() * sizeof(float));
	return val;
}

Value
FloatArray::create()
{
	Args args(Engine::getEngine());
	create(args,0);
	Value val = args[-1];
	args.pop();
	return val;
}


