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

#include "FusionVec3f.h"
#include "FusionArgs.h"

using namespace Fusion;

//////////////////////////////////////////////////////////////////////////////
//
// Vec3f class
//
//////////////////////////////////////////////////////////////////////////////


//
// Returns right-handed cross product of vector and another vector
//

Vec3f
Vec3f::cross(const Vec3f &v) const
{
    return Vec3f(myVec[1] * v.myVec[2] - myVec[2] * v.myVec[1],
		  myVec[2] * v.myVec[0] - myVec[0] * v.myVec[2],
		  myVec[0] * v.myVec[1] - myVec[1] * v.myVec[0]);
}

//
// Returns dot (inner) product of vector and another vector
//

float
Vec3f::dot(const Vec3f &v) const
{
    return (myVec[0] * v.myVec[0] +
	    myVec[1] * v.myVec[1] +
	    myVec[2] * v.myVec[2]);
}

//
// Returns 3 individual components
//

void
Vec3f::getValue(float &x, float &y, float &z) const
{
    x = myVec[0];
    y = myVec[1];
    z = myVec[2];
}

//
// Returns geometric length of vector
//

float
Vec3f::length() const
{
    return (float)sqrt(myVec[0] * myVec[0] + myVec[1] * myVec[1] + myVec[2] * myVec[2]);
}

//
// Negates each component of vector in place
//

void
Vec3f::negate()
{
    myVec[0] = -myVec[0];
    myVec[1] = -myVec[1];
    myVec[2] = -myVec[2];
}

//
// Changes vector to be unit length
//

float
Vec3f::normalize()
{
    float len = length();

    if (len != 0.0)
	(*this) *= (1.0f / len);

    else
		setValue(0.0f, 0.0f, 0.0f);

    return len;
}

Vec3f &
Vec3f::setValue(const Vec3f &barycentric,
		  const Vec3f &v0, const Vec3f &v1, const Vec3f &v2)
{
    *this = v0 * barycentric[0] + v1 * barycentric[1] + v2 * barycentric[2];
    return (*this);
}
    

//
// Component-wise scalar multiplication operator
//

Vec3f &
Vec3f::operator *=(float d)
{
    myVec[0] *= d;
    myVec[1] *= d;
    myVec[2] *= d;

    return *this;
}

//
// Component-wise vector addition operator
//

Vec3f &
Vec3f::operator +=(Vec3f v)
{
    myVec[0] += v.myVec[0];
    myVec[1] += v.myVec[1];
    myVec[2] += v.myVec[2];

    return *this;
}

//
// Component-wise vector subtraction operator
//

Vec3f &
Vec3f::operator -=(Vec3f v)
{
    myVec[0] -= v.myVec[0];
    myVec[1] -= v.myVec[1];
    myVec[2] -= v.myVec[2];

    return *this;
}

//
// < operator -- needed so STL templates of Vec3f can work
//

//
// Equality comparison operator within a tolerance.
//

bool
Vec3f::equals(const Vec3f v, float tolerance) const
{
	Vec3f	diff = *this - v;
    return diff.dot(diff) <= tolerance;
}

//
// Returns principal axis that is closest (based on maximum dot
// product) to this vector.
//

Vec3f
Vec3f::getClosestAxis() const
{
    Vec3f	axis(0.0f, 0.0f, 0.0f), bestAxis;
    float	d, max = -21.234f;

#define TEST_AXIS()							      \
    if ((d = dot(axis)) > max) {					      \
	max = d;							      \
	bestAxis = axis;						      \
    }

    axis[0] = 1.0f;	// +x axis
    TEST_AXIS();

    axis[0] = -1.0f;	// -x axis
    TEST_AXIS();
    axis[0] = 0.0f;

    axis[1] = 1.0f;	// +y axis
    TEST_AXIS();

    axis[1] = -1.0f;	// -y axis
    TEST_AXIS();
    axis[1] = 0.0f;

    axis[2] = 1.0f;	// +z axis
    TEST_AXIS();

    axis[2] = -1.0f;	// -z axis
    TEST_AXIS();

#undef TEST_AXIS

    return bestAxis;
}

//========== Lua Support ==========

static int
__cross(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-2);
	Vec3f* v2 = (Vec3f*) args.getUserData(-1);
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
	Vec3f* v1 = (Vec3f*) args.getUserData(-2);
	Vec3f* v2 = (Vec3f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	args.push((double) v1->dot(*v2));
	return 1;
}

static int
__length(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	args.push((double) v1->length());
	return 1;
}

static int
__normalize(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	args.push((double) v1->normalize());
	return 1;
}

static int
__equals(lua_State* L)
{
	Args args(L);
	Vec3f v1,v2;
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
	Vec3f* v1 = (Vec3f*) args.getUserData(-1);
	if (v1 == NULL)
		return 0;
	Vec3f v2 = -(*v1);
	args.push(v2[0]);
	args.push(v2[1]);
	args.push(v2[2]);
	Vec3f::create(args, 3);
	return 1;
}

static int __mul(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-2);
	float d = (float) args.getNumber(-1);
	if (v1 == NULL)
		return 0;
	Vec3f v2 = *v1 * d;
	args.push(v2[0]);
	args.push(v2[1]);
	args.push(v2[2]);
	Vec3f::create(args, 3);
	return 1;
}

static int __div(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-2);
	float d = (float) args.getNumber(-1);
	if (v1 == NULL)
		return 0;
	Vec3f v2 = *v1 / d;
	args.push(v2[0]);
	args.push(v2[1]);
	args.push(v2[2]);
	Vec3f::create(args, 3);
	return 1;
}

static int __add(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-2);
	Vec3f* v2 = (Vec3f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec3f v3 = *v1 + *v2;
	args.push(v3[0]);
	args.push(v3[1]);
	args.push(v3[2]);
	Vec3f::create(args, 3);
	return 1;
}

static int __sub(lua_State* L)
{
	Args args(L);
	Vec3f* v1 = (Vec3f*) args.getUserData(-2);
	Vec3f* v2 = (Vec3f*) args.getUserData(-1);
	if (v1 == NULL || v2 == NULL)
		return 0;
	Vec3f v3 = *v1 - *v2;
	args.push(v3[0]);
	args.push(v3[1]);
	args.push(v3[2]);
	Vec3f::create(args, 3);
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
	}
	else if (args.isNumber(-1))
		i = (int) args.getNumber(-1);

	if (i > 2) {
		args.push("index out of range for Vec3f");
		args.error();
		return 0;
	}

	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Vec3f_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Vec3f* v = (Vec3f*) args.getUserData(-2);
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
	}
	else if (args.isNumber(-2))
		i = (int) args.getNumber(-2);

	if (i > 2) {
		args.push("index out of range for Vec3f");
		args.error();
		return 0;
	}

	if (i < 0) {
		args.push("invalid property for Vec3f");
		args.error();
	}
	else {
		Vec3f* v = (Vec3f*) args.getUserData(-3);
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

static int __call(lua_State* L) { Args args(L); Vec3f::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Vec3f* v = (Vec3f*) args.getUserData(1);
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
		if (nargs >= 4)
			val.setValue(Vec3f((float) args[-4].getNumber(), (float) args[-3].getNumber(), (float) args[-2].getNumber()));
		else if (nargs == 2)
			val = args[-2];
		else
			return;

		Vec3f* v = (Vec3f*) args.getUserData(-1);
		if (v != NULL)
			val.getValue(*v);
	}
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Vec3f::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Vec3f));
	args.pushProperty("__Vec3f_mt");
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
		args.push(__div);
		args.setProperty("__div", -2);
		args.push(__add);
		args.setProperty("__add", -2);
		args.push(__sub);
		args.setProperty("__sub", -2);
		args.push(__concat);
		args.setProperty("__concat", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);

		// get the type from Value
		Vec3f v;
		Value val(v);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Vec3f_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}

