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

#include "EmmaMFNode.h"
#include "EmmaMFField.h"

using namespace Emma;
using namespace Fusion;

ResultType
MFNode::initializeClass()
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
MFNode::finalizeClass()
{
	return OK;
}

ResultType
MFNode::initialize()
{
	// we can take a DO object, a single node, a list of nodes or a table of nodes
	Args args(getEngine());

	if (args.getNum() < 2) {
		return OK;
	}

	Value val;
	int32_t n = args.getNum();

	if (n == 2) {
		args.get(-1,val);
	}

	if (args.isTable(2)) {
		// don't use setNum here to avoid the unnecessary element setting
		myLength = args.getTableSize(2);

		for (int32_t i = 1; i <= myLength; ++i) {
			args.pushProperty(i,2);
			Object* obj = args.getObject(-1);
			set1Value(i-1, obj);
			args.pop();
		}
	}
	else {
		// don't use setNum here to avoid the unnecessary element setting
		myLength = n-1;

		for (int32_t i = 2; i <= n; ++i) {
			Object* obj = args.getObject(i);
			set1Value(i-2, obj);
		}
	}

	return OK;
}

ResultType
MFNode::toString(String& s) const
{
	s = "[ ";

	for (int32_t i = 0; i < myLength; ++i) {
		if (i != 0) {
			s += ", ";
		}
		Value val;
		getProperty(i, val);
		if (!val.isObject()) {
			s += "NULL";
		}
		else {
			String ss;
			val.getObject()->toString(ss);
			s += ss;
		}
	}

	s += " ]";

	return OK;
}

ResultType
MFNode::setValue(const Value& val)
{
	// we can take a single node, an MFNode field, or a table of nodes
	if (val.isTable()) {
		Args args(getEngine());
		args.push(val);						// table
		setNum(0);							// clear out the existing items
		setNum(args.getTableSize(-1));

		Value v;

		for (int32_t i = 1; i <= myLength; ++i) {
			args.pushProperty(i, -1);		// table,val

			args.get(-1, v);
			args.pop();

			if (v.isObject()) {
				IObject* obj = v.getObject();
				set1Value(i-1, obj);
			}
		}

		args.pop();
		return OK;
	}

	if (val.isObject()) {
		// see if it is an MFNode object. If so, extract the values from it
		MFNode* mfnode = dynamic_cast<MFNode*>(val.getObject());
		if (mfnode != NULL) {
			uint32_t n = mfnode->getNum();
			setNum(0);							// clear out the existing items
			setNum(n);

			Value v;
			for (uint32_t i = 0; i < n; ++i) {
				mfnode->get1Value(i, v);
				set1Value(i, v);
			}
			return OK;
		}

		// otherwise, just store the object
		setNum(0);							// clear out the existing items
		setNum(1);
		set1Value(0, val.getObject());
		return OK;
	}

	setNum(0);
	return OK;
}

ResultType
MFNode::getValue(Value& s, HintType) const
{
	return FAILED;
}

void
MFNode::setNum(uint32_t n)
{
	if (myLength > (int32_t) n) {
		// remove values that are going away
		for (int32_t i = (int32_t) n; i < myLength; ++i) {
			set1Value(i, Value());
		}
	}

	// now init the new values to NULL, if any
	if (myLength < (int32_t) n) {
		// remove values that are going away
		Args args(getEngine());
		args.push(this);
		args.pushfenv(-1);
		args.remove(-2);					// t

		for (uint32_t i = myLength; i < n; ++i) {
			args.push();					// t,v
			args.setProperty(i+1, -2);		// t
		}

		args.pop(1);
	}

	myLength = n;
}

int
MFNode::getIndex(lua_State* l)
{
	// Stack: self,key
	// Return: value
	Args args(l);
	bool isNumber;
	String prop;
	int32_t num;
	if (MFField::getDeref(args, -1, prop, num, isNumber)) {
		if (isNumber) {
			if (myLength <= num) {
				// array is not within the current size, error (let Object handle it)
				return Object::getIndex(l);
			}

			args.pushfenv(1);;
			args.pushProperty(num+1, -1);
			return 1;
		}

		if (prop == "length") {
			args.pop(2);
			args.push((double) myLength);
			return 1;
		}
	}
	
	return Object::getIndex(l);
}

int
MFNode::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Args args(l);
	bool isNumber;
	String prop;
	int32_t num;
	if (MFField::getDeref(args, -2, prop, num, isNumber)) {
		if (isNumber) {
			Object* obj = args.getObject(-1);
			set1Value(num, obj);
			args.pop(3);
			return 0;
		}
		
		if (prop == "length") {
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
	
	return Object::setIndex(l);
}

bool
MFNode::set1Value(int32_t i, Fusion::IObject* obj)
{
	return set1Value(i, Value(obj));
}

bool
MFNode::set1Value(int32_t i, const Value& val)
{
	IObject* v = val.getObject();

	uint32_t n = getNum();
	if (i < 0)
		return false;

	if ((uint32_t) i >= n) {
		n = i+1;
		setNum(n);
	}

	Args args(getEngine());
	args.push(this);
	args.pushfenv(-1);
	args.remove(-2);					// t
	args.pushProperty(i+1, -1);			// t,val
	args.pop();							// t

	// the passed object can be a Node
	// first element)
	if (dynamic_cast<MFNode*>(v) != NULL) {
		getEngine()->log(L_ERROR,"emma  ","can't put an MFNode into an MFNode element");
		return false;
	}

	args.push(v);						// t,v
	args.setProperty(i+1, -2);			// t
	args.pop(1);
	return true;
}

IObject*
MFNode::get1Value(int32_t i) const
{
	Args args(getEngine());
	return get1Value(args, i);
}
