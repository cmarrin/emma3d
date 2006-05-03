/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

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

#include "EmmaMFField.h"
#include "FusionValue.h"

using namespace Emma;
using namespace Fusion;

ResultType
MFField::initializeClass()
{
	registerFunction("join", &Object::join);
	registerFunction("push", &Object::push);
	registerFunction("append", &Object::push);
	registerFunction("splice", &Object::splice);
	registerFunction("shuffle", &Object::shuffle);
	registerFunction("insert", &Object::insert);
	registerFunction("remove", &Object::remove);
	return OK;
}

ResultType
MFField::finalizeClass()
{	
	return OK; 
}

ResultType
MFField::initialize()
{
	// stack: proto,arg0,...,argn
	Args args(getEngine());

	int32_t n = args.getNum()-1;
	Value val;
	setNum(n);

	if (n == 1) {
		args.get(2, val);
		setValue(val);
	}
	else if (n > 1) {
		for (int32_t i = 0; i < n; ++i) {
			args.get(i+2, val);
			set1Value(i, val);
		}
	}
	args.clear();
	return OK;
}

ResultType
MFField::toString(String& s) const
{
	s = "[ ";
	s += join(", ");
	s += " ]";
	return OK;
}

int
MFField::getIndex(lua_State* l)
{
	// Stack: self,key
	// Return: value
	Args args(l);
	bool isNumber;
	String prop;
	int32_t num;
	if (getDeref(args, -1, prop, num, isNumber)) {
		if (isNumber) {
			if ((int32_t) getNum() <= num) {
				// array is not within the current size, error (let Object handle it)
				return Object::getIndex(l);
			}

			args.pop(2);
			Value val;
			get1Value(num, val);
			args.push(val);
			return 1;
		}

		if (prop == "length") {
			// return the length of the array
			args.pop(2);
			args.push((double) getNum());
			return 1;
		}
	}
	
	return Object::getIndex(l);
}

int
MFField::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Args args(l);

	bool isNumber;
	String prop;
	int32_t num;
	if (getDeref(args, -2, prop, num, isNumber)) {
		if (isNumber) {
			Value val;
			args.get(-1, val);
			set1Value(num, val);
			args.pop(3);
			return 0;
		}
		else if (prop == "length") {
			// set the length of the array
			int32_t n = (int32_t) args.getNumber(-1);	
			if (n < 0)
				n = 0;
			setNum(n);
			args.pop(3);
			return 0;
		}
	}

	return Object::setIndex(l);
}

ResultType
MFField::getValue(Value& val, HintType hint) const
{
	if (hint == HINT_STRING) {
		String s;
		toString(s);
		val.setValue(s);
		return OK;
	}

	val.setValue(const_cast<MFField*>(this));
	return OK;
}

ResultType
MFField::setValue(const Value& _val)
{
	// There are lots of optimizations we can do here.
	// The val and this might just be the same object
	if (_val.getObject() == this)
		return OK;

	// if we are an MF scalar field and the value is a string
	// convert to a table first
	Value val = _val;

	if (isMFScalar() && val.isString()) {
		Args args(getEngine());
		args.parseString(val);
		val = args[-1];
		args.pop();
	}

	uint32_t nsrc = val.getNum();
	uint32_t ndst = nsrc;

	// If the source or destination can be represented by an 
	// array of floats or int32s (which many can) we can do some good
	// optimizations. For this sort of numeric copying we have 4 
	// cases, depending on the number of values in each element of
	// the array. For instance, an MFVec3f has 3 values per element,
	// so when it is represented as an array of floats, it has 3 floats
	// that make up the first element, followed by 3 for the next and
	// so on. This is represented by the getElementSize() method, which
	// returns 1 for scalars and >1 for vectors.
	uint32_t neltdst = getElementSize();
	uint32_t neltsrc = val.getElementSize();

	assert(neltsrc > 0 && neltdst > 0);
	if (neltsrc == 0 || neltdst == 0)
		return FAILED;

	// first determine the destination size
	bool isFast = true;

	if (neltsrc != neltdst) {
		if (neltsrc == 1)
			ndst /= neltdst;
		else if (neltdst == 1)
			ndst *= neltsrc;
		else {
			// both src and dst are vecs and don't have the same 
			// number of values per element. If there are more
			// src values than dst, leave off the extra values.
			// Otherwise, pad each value with zeroes. Either
			// way, ndst equals nsrc. But we can't do this
			// with any kind of fast copy
			isFast = false;
		}
	}
	setNum(ndst);

	if (isFast) {
		const float* srcf = val.getFloatV();
		if (srcf != NULL) {
			float* dstf = Value(this).getFloatV();
			if (dstf != NULL) {
				// float-to-float case
				assert(neltsrc*nsrc == neltdst*ndst);
				memcpy(dstf, srcf, neltdst*ndst*sizeof(float));
				return OK;
			}
		}
		else {
			const int32_t* srci = val.getInt32V();
			if (srci != NULL) {
				int32_t* dsti = Value(this).getInt32V();
				if (dsti != NULL) {
					// int-to-int case
					assert(neltsrc*nsrc == neltdst*ndst);
					memcpy(dsti, srci, neltdst*ndst*sizeof(float));
					return OK;
				}
			}
		}
	}

	// do the slow, element by element case
	if (nsrc == ndst) {
		for (uint32_t i = 0; i < ndst; ++i) {
			Value v;
			val.getProperty(i, v);
			set1Value(i, v);
		}
	}
	else if (nsrc > ndst) {
		// collect up multiple src elements into a single dst element
		assert(neltsrc == 1);
		Value v;

		for (uint32_t i = 0; i < ndst; ++i) {
			Value elt;
			get1Value(i, elt);

			for (uint32_t j = 0; j < neltdst; ++j) {
				val.getProperty(i*neltdst+j, v);
				elt.setProperty(j, v);
			}
			set1Value(i, elt);
		}
	}
	else {
		// split out components of src element and put in consecutive dst elements
		assert(neltdst == 1);
		Value v;

		for (uint32_t i = 0; i < nsrc; ++i) {
			Value elt;
			val.getProperty(i, elt);

			for (uint32_t j = 0; j < neltsrc; ++j) {
				elt.getProperty(j, v);
				set1Value(i*neltsrc+j, v);
			}
		}
	}

	return OK;
}

bool
MFField::getDeref(Args& args, int32_t i, String& string, int32_t& index, bool& isNumber)
{
	isNumber = false;

	if (args.isString(i)) {
		const char* prop = args.getString(i);

		if (String::toLegalInt32(prop, index)) {
			isNumber = true;
		}
		else {
			string = prop;
		}
		return true;
	}
	
	if (args.isNumber(i)) {
		index = (int32_t) args.getNumber(i);
		isNumber = true;
		return true;
	}

	Object* obj = args.getObject(i);
	if (obj != NULL) {
		if (obj->isNumber()) {
			index = (int32_t) obj->getNumber();
			isNumber = true;
			return true;
		}
		else if (obj->isString()) {
			String s;
			obj->toString(s);
			string = s;
			return true;
		}
	}

	return false;
}

