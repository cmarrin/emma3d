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

#include "FusionVec4f.h"
#include "FusionVec3f.h"
#include "FusionArgs.h"

using namespace Fusion;

//////////////////////////////////////////////////////////////////////////////
//
// Vec4f class
//
//////////////////////////////////////////////////////////////////////////////

// 
// Returns vector divided by w
//
Vec3f
Vec4f::divideByW() const
{
    float oneOverW = 1.0f / myVec[3];

    if (oneOverW == 0) 
	oneOverW = 1;	// ??? this just keeps divide by zero from happening

    return Vec3f(myVec[0] * oneOverW, myVec[1] * oneOverW, myVec[2] * oneOverW);
}

//
// Returns right-handed cross product of vector and another vector
//

Vec3f
Vec4f::cross(const Vec4f &v) const
{
    Vec3f v1 = divideByW();

    Vec3f v2 = v.divideByW();

    return v1.cross(v2);
}

//
// Returns dot (inner) product of vector and another vector
//

float
Vec4f::dot(const Vec4f &v) const
{
    Vec3f v1 = divideByW();

    Vec3f v2 = v.divideByW();

    return v1.dot(v2);
}

//
// Returns 3 individual components
//

void
Vec4f::getValue(float &x, float &y, float &z, float &w) const
{
    x = myVec[0];
    y = myVec[1];
    z = myVec[2];
    w = myVec[3];
}

//
// Returns geometric length of vector
//

float
Vec4f::length() const
{
    Vec3f v1 = divideByW();

    return v1.length();
}

//
// Negates each component of vector in place
//

void
Vec4f::negate()
{
    myVec[0] = -myVec[0];
    myVec[1] = -myVec[1];
    myVec[2] = -myVec[2];
    myVec[3] = -myVec[3];
}

//
// Changes vector to be unit length
//

float
Vec4f::normalize()
{
    Vec3f v1 = divideByW();

    float len = v1.length();

    if (len != 0.0) {
	v1 *= (1.0f / len);

	setValue(v1[0], v1[1], v1[2], 1.0f);	// make w = 1
    } else {
	setValue(0.0f, 0.0f, 0.0f, 1.0f);
    }

    return len;
} 

//
// Component-wise scalar multiplication operator
//

Vec4f &
Vec4f::operator *=(float d)
{
    myVec[0] *= d;
    myVec[1] *= d;
    myVec[2] *= d;
    myVec[3] *= d;

    return *this;
}

//
// Component-wise vector addition operator
//

Vec4f &
Vec4f::operator +=(Vec4f v)
{
    myVec[0] += v.myVec[0];
    myVec[1] += v.myVec[1];
    myVec[2] += v.myVec[2];
    myVec[3] += v.myVec[3];

    return *this;
}

//
// Component-wise vector subtraction operator
//

Vec4f &
Vec4f::operator -=(Vec4f v)
{
    myVec[0] -= v.myVec[0];
    myVec[1] -= v.myVec[1];
    myVec[2] -= v.myVec[2];
    myVec[3] -= v.myVec[3];

    return *this;
}

//
// Nondestructive unary negation - returns a new vector
//

Vec4f
Vec4f::operator -() const
{
    return Vec4f(-myVec[0], -myVec[1], -myVec[2], -myVec[3]);
}

//
// Equality comparison operator within a tolerance.
//

bool
Vec4f::equals(const Vec4f& v, float tolerance) const
{
    Vec4f diff = *this - v;

    return diff.dot(diff) <= tolerance;
}

//========== Lua Support ==========

static int
__cross(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-2);
	Vec4f* v2 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec3f v3 = v1->cross(*v2);
	args.push(v3[0]);
	args.push(v3[1]);
	args.push(v3[2]);
	Vec3f::create(args, 3);

	return 1;
}

static int
__dot(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-2);
	Vec4f* v2 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	args.push((double) v1->dot(*v2));
	return 1;
}

static int
__length(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	args.push((double) v1->length());
	return 1;
}

static int
__normalize(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	args.push((double) v1->normalize());
	return 1;
}

static int
__equals(lua_State* L)
{
	Args args(L);
	Vec4f v1,v2;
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
	Vec4f* v1 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	Vec4f v2 = -(*v1);
	args.push(v2[0]);
	args.push(v2[1]);
	args.push(v2[2]);
	args.push(v2[3]);
	Vec4f::create(args, 4);
	return 1;
}

static int __mul(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-2);
	float d = (float) args.getNumber(-1);
	if (v1 == NULL)
		return 0;
	Vec4f v2 = *v1 * d;
	args.push(v2[0]);
	args.push(v2[1]);
	args.push(v2[2]);
	args.push(v2[3]);
	Vec4f::create(args, 4);
	return 1;
}

static int __add(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-2);
	Vec4f* v2 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec4f v3 = *v1 + *v2;
	args.push(v3[0]);
	args.push(v3[1]);
	args.push(v3[2]);
	args.push(v3[3]);
	Vec4f::create(args, 4);
	return 1;
}

static int __sub(lua_State* L)
{
	Args args(L);
	Vec4f* v1 = (Vec4f*) args.getUserData(-2);
	Vec4f* v2 = (Vec4f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec4f v3 = *v1 - *v2;
	args.push(v3[0]);
	args.push(v3[1]);
	args.push(v3[2]);
	args.push(v3[3]);
	Vec4f::create(args, 4);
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
		else if (prop[0] == 'z' && prop[1] == '\0')
			i = 2;
		else if (prop[0] == 'w' && prop[1] == '\0')
			i = 3;
	}
	else if (args.isNumber(-1))
		i = (int) args.getNumber(-1);

	if (i > 3) {
		args.push("index out of range for Vec4f");
		args.error();
		return 0;
	}

	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Vec4f_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Vec4f* v = (Vec4f*) args.getUserData(-2);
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
		else if (prop[0] == 'z' && prop[1] == '\0')
			i = 2;
		else if (prop[0] == 'w' && prop[1] == '\0')
			i = 3;
	}
	else if (args.isNumber(-2))
		i = (int) args.getNumber(-2);

	if (i > 3) {
		args.push("index out of range for Vec4f");
		args.error();
		return 0;
	}

	if (i < 0) {
		args.push("invalid property for Vec4f");
		args.error();
	}
	else {
		Vec4f* v = (Vec4f*) args.getUserData(-3);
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

static int __call(lua_State* L) { Args args(L); Vec4f::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Vec4f* v = (Vec4f*) args.getUserData(1);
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
		if (nargs >= 5)
			val.setValue(Vec4f((float) args[-5].getNumber(), (float) args[-4].getNumber(), (float) args[-3].getNumber(), (float) args[-2].getNumber()));
		else if (nargs == 2)
			val = args[-2];
		else
			return;

		Vec4f* v = (Vec4f*) args.getUserData(-1);
		if (v != NULL)
			val.getValue(*v);
	}
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Vec4f::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Vec4f));
	args.pushProperty("__Vec4f_mt");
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
		args.push(__cross);
		args.setProperty("cross", -2);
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
		Vec4f v;
		Value val(v);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Vec4f_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}

