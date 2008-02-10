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

#include "FusionVec2f.h"
#include "FusionArgs.h"

using namespace Fusion;

//////////////////////////////////////////////////////////////////////////////
//
// Vec2f class
//
//////////////////////////////////////////////////////////////////////////////

//
// Returns dot (inner) product of vector and another vector
//

float
Vec2f::dot(const Vec2f &v) const
{
    return myVec[0] * v.myVec[0] + myVec[1] * v.myVec[1];
}

//
// Returns 2 individual components
//

void
Vec2f::getValue(float &x, float &y) const
{
    x = myVec[0];
    y = myVec[1];
}

//
// Returns geometric length of vector
//

float
Vec2f::length() const
{
    return (float)sqrt(myVec[0] * myVec[0] + myVec[1] * myVec[1]);
}

//
// Negates each component of vector in place
//

void
Vec2f::negate()
{
    myVec[0] = -myVec[0];
    myVec[1] = -myVec[1];
}

//
// Changes vector to be unit length
//

float
Vec2f::normalize()
{
    float len = length();

    if (len != 0.0f)
	(*this) *= (1.0f / len);

    else setValue(0.0f, 0.0f);

    return len;
}

//
// Sets value of vector from array of 2 components
//

Vec2f &
Vec2f::setValue(const float v[2])	
{
    myVec[0] = v[0];
    myVec[1] = v[1];

    return (*this);
}

//
// Sets value of vector from 2 individual components
//

Vec2f &
Vec2f::setValue(float x, float y)	
{
    myVec[0] = x;
    myVec[1] = y;

    return (*this);
}

//
// Component-wise scalar multiplication operator
//

Vec2f &
Vec2f::operator *=(float d)
{
    myVec[0] *= d;
    myVec[1] *= d;

    return *this;
}

//
// Component-wise vector addition operator
//

Vec2f &
Vec2f::operator +=(const Vec2f &u)
{
    myVec[0] += u.myVec[0];
    myVec[1] += u.myVec[1];

    return *this;
}

//
// Component-wise vector subtraction operator
//

Vec2f &
Vec2f::operator -=(const Vec2f &u)
{
    myVec[0] -= u.myVec[0];
    myVec[1] -= u.myVec[1];

    return *this;
}

//
// Nondestructive unary negation - returns a new vector
//

Vec2f
Vec2f::operator -() const
{
    return Vec2f(-myVec[0], -myVec[1]);
}

//
// Component-wise binary scalar multiplication operator
//

Vec2f
Fusion::operator *(const Vec2f &v, float d)
{
    return Vec2f(v.myVec[0] * d, v.myVec[1] * d);
}

//
// Component-wise binary vector addition operator
//

Vec2f
Fusion::operator +(const Vec2f &v1, const Vec2f &v2)
{
    return Vec2f(v1.myVec[0] + v2.myVec[0],
		  v1.myVec[1] + v2.myVec[1]);
}

//
// Component-wise binary vector subtraction operator
//

Vec2f
Fusion::operator -(const Vec2f &v1, const Vec2f &v2)
{
    return Vec2f(v1.myVec[0] - v2.myVec[0],
		  v1.myVec[1] - v2.myVec[1]);
}

//
// Equality comparison operator. Componenents must match exactly.
//

int
Fusion::operator ==(const Vec2f &v1, const Vec2f &v2)
{
    return (v1.myVec[0] == v2.myVec[0] &&
	    v1.myVec[1] == v2.myVec[1]);
}

//
// < operator -- needed so STL templates of Vec2f can work
//

bool
Fusion::operator <(const Vec2f &v1, const Vec2f &v2)
{
	if (v1.myVec[0] != v2.myVec[0]) {
		return (v1.myVec[0] < v2.myVec[0]);
	} 
	
	return (v1.myVec[1] < v2.myVec[1]);
}

//
// Equality comparison operator within a tolerance.
//

bool
Vec2f::equals(const Vec2f v, float tolerance) const
{
    Vec2f	diff = *this - v;

    return diff.dot(diff) <= tolerance;
}

//========== Lua Support ==========

static int
__dot(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-2);
	Vec2f* v2 = (Vec2f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	args.push((double) v1->dot(*v2));
	return 1;
}

static int
__length(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	args.push((double) v1->length());
	return 1;
}

static int
__normalize(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	args.push((double) v1->normalize());
	return 1;
}

static int
__equals(lua_State* L)
{
	Args args(L);
	Vec2f v1,v2;
	args[1].getValue(v1);
	args[2].getValue(v2);
	double tol = args.getNumber(3);
	if (IS_NAN(tol)) {
		tol = 1e-6;
	}
	args.push(Value(v1.equals(v2, (float) tol)));
	return 1;
}

static int __unm(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	Vec2f v2 = -(*v1);
	args.push(v2[0]);
	args.push(v2[1]);
	Vec2f::create(args, 2);
	return 1;
}

static int __mul(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-2);
	float d = (float) args.getNumber(-1);
	if (v1 == NULL)
		return 0;
	Vec2f v2 = *v1 * d;
	args.push(v2[0]);
	args.push(v2[1]);
	Vec2f::create(args, 2);
	return 1;
}

static int __add(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-2);
	Vec2f* v2 = (Vec2f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec2f v3 = *v1 + *v2;
	args.push(v3[0]);
	args.push(v3[1]);
	Vec2f::create(args, 2);
	return 1;
}

static int __sub(lua_State* L)
{
	Args args(L);
	Vec2f* v1 = (Vec2f*) args.getUserData(-2);
	Vec2f* v2 = (Vec2f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec2f v3 = *v1 - *v2;
	args.push(v3[0]);
	args.push(v3[1]);
	Vec2f::create(args, 2);
	return 1;
}

static int __index(lua_State* L)
{
	Args args(L);
	int i = -1;

	if (args.isString(-1)) {
		const char* prop = args.getString(-1);
		if (prop[0] == 'x' && prop[1] == '\0')
			i = 0;
		else if (prop[0] == 'y' && prop[1] == '\0')
			i = 1;
	}
	else if (args.isNumber(-1))
		i = (int) args.getNumber(-1);

	if (i > 1) {
		args.push("index out of range for Vec2f");
		args.error();
		return 0;
	}

	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Vec2f_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Vec2f* v = (Vec2f*) args.getUserData(-2);
		args.push((*v)[i]);
	}
	return 1;
}

static int __newindex(lua_State* L)
{
	Args args(L);
	int i = -1;

	if (args.isString(-2)) {
		const char* prop = args.getString(-2);
		if (prop[0] == 'x' && prop[1] == '\0')
			i = 0;
		else if (prop[0] == 'y' && prop[1] == '\0')
			i = 1;
	}
	else if (args.isNumber(-2))
		i = (int) args.getNumber(-2);

	if (i > 1) {
		args.push("index out of range for Vec2f");
		args.error();
		return 0;
	}

	if (i < 0) {
		args.push("invalid property for Vec2f");
		args.error();
	}
	else {
		Vec2f* v = (Vec2f*) args.getUserData(-3);
		(*v)[i] = (float) args[-1].getNumber();
	}
	return 0;
}

static int
__concat(lua_State* L)
{
	// convert both sides to strings
	Args args(L);
	String s = args[1].getString();
	s += args[2].getString();
	args.push(s);
	return 1;
}

static int __call(lua_State* L) { Args args(L); Vec2f::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Vec2f* v = (Vec2f*) args.getUserData(1);
	if (v == NULL)
		return 0;
	args.push(Value(*v).getString());
	return 1;
}

static void
__setargs(Args& args, int32_t nargs)
{
	// stack: ..., obj
	if (nargs >= 2) {
		Value val;
		if (nargs >= 3)
			val.setValue(Vec2f((float) args[-3].getNumber(), (float) args[-2].getNumber()));
		else 
			val = args[-2];

		Vec2f* v = (Vec2f*) args.getUserData(-1);
		if (v != NULL)
			val.getValue(*v);
	}
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Vec2f::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Vec2f));
	args.pushProperty("__Vec2f_mt");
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
		args.push(__dot);
		args.setProperty("dot", -2);
		args.push(__length);
		args.setProperty("length", -2);
		args.push(__normalize);
		args.setProperty("normalize", -2);
		args.push(__equals);
		args.setProperty("equals", -2);
		args.push(__unm);
		args.setProperty("__unm", -2);
		args.push(__mul);
		args.setProperty("__mul", -2);
		args.push(__add);
		args.setProperty("__add", -2);
		args.push(__sub);
		args.setProperty("__sub", -2);
		args.push(__concat);
		args.setProperty("__concat", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);

		// get the type from Value
		Vec2f v;
		Value val(v);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Vec2f_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}
