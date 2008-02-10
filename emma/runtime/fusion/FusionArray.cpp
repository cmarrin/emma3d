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

#include "FusionArray.h"

using namespace Fusion;

ResultType
Array::initializeClass()
{
	registerFunction("join", &Object::join);
	registerFunction("push", &Object::push);
	registerFunction("append", &Object::push);
	registerFunction("splice", &Object::splice);
	registerFunction("shuffle", &Object::shuffle);
	registerFunction("insert", &Object::insert);
	registerFunction("pop", &Object::remove);
	registerFunction("remove", &Object::remove);
	return OK;
}

ResultType
Array::finalizeClass()
{
	return OK;
}

ResultType
Array::initialize(int32_t nargs)
{
	// stack: arg0,...,argn
	// if there is only one arg and it
	// is a number, set the Array length
	// to this number
	Args args(getEngine());

	args.push(this);			// args,this
	args.pushfenv(-1);			// args,fenv
	if (nargs == 1 && args.isNumber(-2)) {
		// passed in a size
		myLength = (int32_t) args.getNumber(-2);
	}
	else {
		myLength = nargs;

		for (int32_t i = 0; i < nargs; ++i) {
			args.dup(i-nargs-1);
			args.setProperty(i, -2);
		}
	}

	args.pop(nargs+1);
	
	return OK;
}

ResultType
Array::toString(String& s) const
{
	s = join(", ");
	return OK;
}

void
Array::setNum(uint32_t n)
{
	if ((int32_t) n < myLength) {
		// trim the array if needed
		for (int32_t i = myLength; i < (int32_t) n; ++i) {
			setProperty(i, Value());
		}
	}

	myLength = n;
}

ResultType
Array::setValue(const Value& val)
{
	uint32_t n = val.getNum();
	setNum(n);
	Value v;
	for (uint32_t i = 0; i < n; ++i) {
		v = val.getProperty(i);
		setProperty(i, v);
	}
	return OK;
}

int
Array::getIndex(lua_State* l)
{
	// Stack: self,key
	// Return: value
	Args args(l);
	bool isNumber = false;
	int32_t num;
	Object* obj = args.getObject(-1);

	if (args.isString(-1) || (obj != NULL && obj->isString())) {
		const char* prop = args.getString(-1);

		if (String::toLegalInt32(prop, num)) {
			isNumber = true;
		}
		else if (strcmp(prop, "length") == 0) {
			// return the length of the array in terms
			// of a 0 first index.
			args.pop(2);
			args.push((double) myLength);
			return 1;
		}
	}
	
	if (!isNumber) {
		if (args.isNumber(-1) || (obj != NULL && obj->isNumber())) {
			num = (int32_t) args.getNumber(-1);
			isNumber = true;
		}
	}

	if (isNumber) {
		if (myLength <=num) {
			// array is not within the current size, error (let Object handle it)
			return Object::getIndex(l);
		}

		args.pushfenv(-2);
		args.pushProperty(num, -1);
		return 1;
	}

	return Object::getIndex(l);
}

int
Array::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Args args(l);

	bool isNumber = false;
	int32_t num;
	Object* obj = args.getObject(-2);

	if (args.isString(-2) || (obj != NULL && obj->isString())) {
		const char* prop = args.getString(-2);

		if (String::toLegalInt32(prop, num)) {
			isNumber = true;
		}
		else if (strcmp(prop, "length") == 0) {
			// set the length of the array in terms
			// of a 0 first index.
			int32_t n = (int32_t) args.getNumber(-1);	
			if (n < 0)
				n = 0;
			setNum(n);
			args.pop(3);
			return 0;
		}
	}
	
	if (!isNumber) {
		if (args.isNumber(-2) || (obj != NULL && obj->isNumber())) {
			num = (int32_t) args.getNumber(-2);
			isNumber = true;
		}
	}

	if (isNumber) {
		args.pushfenv(-3);								// self,key,value,t
		args.replace(-4);								// t,key,value	
		if (myLength <=num)
			setNum(num+1);
		args.setProperty(num, -3);						// t,key
		args.pop(2);
		return 0;
	}

	return Object::setIndex(l);
}
