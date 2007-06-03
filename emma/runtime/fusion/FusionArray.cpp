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
