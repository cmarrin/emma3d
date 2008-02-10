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

#include "FusionRotation.h"
#include "FusionArgs.h"

using namespace Fusion;

////////////////////////////////////////////////////////////////////////
//
// Description:
//     Returns pointer to array of 4 components defining quaternion
//
// Use: public

void 
Rotation::getQuaternion(float quat[4]) const
//
////////////////////////////////////////////////////////////////////////
{
    toQuaternion(quat);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Returns 4 individual components of rotation quaternion.
//
// Use: public

void
Rotation::getQuaternion(float &q0, float &q1, float &q2, float &q3) const
//
////////////////////////////////////////////////////////////////////////
{
    float quat[4];
    
    toQuaternion(quat);
    
    q0 = quat[0];
    q1 = quat[1];
    q2 = quat[2];
    q3 = quat[3];
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Returns corresponding 3D rotation axis vector and angle in radians.
//
// Use: public

void
Rotation::getValue(Vec3f &axis, float &radians) const
//
////////////////////////////////////////////////////////////////////////
{
    axis = myAxis;
    radians = myAngle;
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Changes a rotation to be its inverse.
//
// Use: public

Rotation &
Rotation::invert()
//
////////////////////////////////////////////////////////////////////////
{
    // simple way is to flip the sign of the angle
    myAngle = -myAngle;
    
    return *this;
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Sets value of rotation from array of 4 components of a
//    quaternion.
//
// Use: public

Rotation &
Rotation::setQuaternion(const float quat[4])
//
////////////////////////////////////////////////////////////////////////
{
    float quat2[4];
    float	len;
    
    normalize(quat, quat2);
    
    myAxis[0] = quat2[0];
    myAxis[1] = quat2[1];
    myAxis[2] = quat2[2];
    
    if ((len = myAxis.length()) > 0.00001f) {
	myAxis	= myAxis * (1.0f / len);
	myAngle	= (2.0f * acosf(quat2[3]));
    } else {
	myAxis.setValue(0.0f, 0.0f, 1.0f);
	myAngle = 0.0f;
    }
    
    return (*this);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Sets value of rotation from 4 individual components of a
//    quaternion.
//
// Use: public

Rotation &
Rotation::setQuaternion(float q0, float q1, float q2, float q3)
//
////////////////////////////////////////////////////////////////////////
{
    float quat[4];
    
    quat[0] = q0;
    quat[1] = q1;
    quat[2] = q2;
    quat[3] = q3;
    
    setQuaternion(quat);
    
    return (*this);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Sets value of rotation from 3D rotation axis vector and angle in
//    radians.
//
// Use: public

Rotation &
Rotation::setValue(const Vec3f &axis, float radians)
//
////////////////////////////////////////////////////////////////////////
{
    myAxis = axis;
    myAxis.normalize();
    
    myAngle = radians;
    
    return(*this);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Sets rotation to rotate one direction vector to another.
//
// Use: public

Rotation &
Rotation::setValue(const Vec3f &rotateFrom, const Vec3f &rotateTo)
//
////////////////////////////////////////////////////////////////////////
{
    Vec3f	from = rotateFrom;
    Vec3f	to = rotateTo;
    Vec3f	axis;
    float	cost;
    
    float quat[4];
    
    from.normalize();
    to.normalize();
    cost = from.dot(to);
    
    // check for degeneracies
    if (cost > 0.99999f) {		// vectors are parallel
	quat[0] = quat[1] = quat[2] = 0.0f;
	quat[3] = 1.0f;
	setQuaternion(quat);
	return *this;
    }
    else if (cost < -0.99999f) {		// vectors are opposite
	// find an axis to rotate around, which should be
	// perpendicular to the original axis
	// Try cross product with (1,0,0) first, if that's one of our
	// original vectors then try  (0,1,0).
	Vec3f tmp = from.cross(Vec3f(1.0f, 0.0f, 0.0f));
	if (tmp.length() < 0.00001f)
	    tmp = from.cross(Vec3f(0.0f, 1.0f, 0.0f));
	
	tmp.normalize();
	setQuaternion(tmp[0], tmp[1], tmp[2], 0.0f);
	return *this;
    }
    
    axis = rotateFrom.cross(rotateTo);
    axis.normalize();
    
    // use half-angle formulae
    // sin^2 t = ( 1 - cos (2t) ) / 2
    axis *= sqrtf(0.5f * (1.0f - cost));
    
    // scale the axis by the sine of half the rotation angle to get
    // the normalized quaternion
    quat[0] = axis[0];
    quat[1] = axis[1];
    quat[2] = axis[2];
    
    // cos^2 t = ( 1 + cos (2t) ) / 2
    // w part is cosine of half the rotation angle
    quat[3] = sqrtf(0.5f * (1.0f + cost));
    
    setQuaternion(quat);
    
    return (*this);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Sets rotation assuming from and to points are projections from unit sphere.
//
// Use: public

Rotation &
Rotation::setValue(const Vec2f &rotateFrom, const Vec2f &rotateTo)
//
////////////////////////////////////////////////////////////////////////
{
    Vec3f	from;
    Vec3f	to;
    
    from.setValue(rotateFrom[0], rotateFrom[1], sqrtf(1.0f - rotateFrom.length()));
    to.setValue(rotateTo[0], rotateTo[1], sqrtf(1.0f - rotateTo.length()));
    
    setValue(from,to);
    
    return (*this);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Multiplies by another rotation.
//
// Use: public

Rotation &
Rotation::operator *=(const Rotation &q)
//
////////////////////////////////////////////////////////////////////////
{
    float prodQuat[4];
    
    float pQuat[4];
    float qQuat[4];
    
    toQuaternion(pQuat);
    q.toQuaternion(qQuat);
    
    prodQuat[0] = (qQuat[3] * pQuat[0] + qQuat[0] * pQuat[3] +
	qQuat[1] * pQuat[2] - qQuat[2] * pQuat[1]);
    prodQuat[1] = (qQuat[3] * pQuat[1] + qQuat[1] * pQuat[3] +
	qQuat[2] * pQuat[0] - qQuat[0] * pQuat[2]);
    prodQuat[2] = (qQuat[3] * pQuat[2] + qQuat[2] * pQuat[3] +
	qQuat[0] * pQuat[1] - qQuat[1] * pQuat[0]);
    prodQuat[3] = (qQuat[3] * pQuat[3] - qQuat[0] * pQuat[0] -
	qQuat[1] * pQuat[1] - qQuat[2] * pQuat[2]);
    
    setQuaternion(prodQuat);
    
    return(*this);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Equality comparison operator.
//
// Use: public

int
Fusion::operator ==(const Rotation &q1, const Rotation &q2)
//
////////////////////////////////////////////////////////////////////////
{
    float quat1[4];
    float quat2[4];
    
    q1.toQuaternion(quat1);
    q2.toQuaternion(quat2);
    
    return (quat1[0] == quat2[0] &&
	quat1[1] == quat2[1] &&
	quat1[2] == quat2[2] &&
	quat1[3] == quat2[3]);
}

//
// < operator -- needed so STL templates of Rotation can work
//
// this is a stupid comparision method, but it will provide
// a complete ordering, which is all that is required
bool
Fusion::operator <(const Rotation &q1, const Rotation &q2)
{
    if (q1.myAngle != q2.myAngle) {
	return (q1.myAngle < q2.myAngle);
    }
    
    return (q1.myAxis < q2.myAxis);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Equality comparison operator within given tolerance - the square
//    of the length of the maximum distance between the two vectors.
//
// Use: public

bool
Rotation::equals(const Rotation &r, float tolerance) const
//
////////////////////////////////////////////////////////////////////////
{
    float quat[4];
    float rQuat[4];
    
    toQuaternion(quat);
    r.toQuaternion(rQuat);
    
    float sum = 0.0f;
    for (int i = 0; i < 4; i++) {
	float diff = quat[i]-rQuat[i];
	sum += diff*diff;
    }
    return (sum <= tolerance);
}

static void
multQuat(const float q1Quat[4], const float q2Quat[4], float prodQuat[4])
{
    prodQuat[0] = q2Quat[3] * q1Quat[0] + q2Quat[0] * q1Quat[3] +
	q2Quat[1] * q1Quat[2] - q2Quat[2] * q1Quat[1];
    
    prodQuat[1] = q2Quat[3] * q1Quat[1] + q2Quat[1] * q1Quat[3] +
	q2Quat[2] * q1Quat[0] - q2Quat[0] * q1Quat[2];
    
    prodQuat[2] = q2Quat[3] * q1Quat[2] + q2Quat[2] * q1Quat[3] +
	q2Quat[0] * q1Quat[1] - q2Quat[1] * q1Quat[0];
    
    prodQuat[3] = q2Quat[3] * q1Quat[3] - q2Quat[0] * q1Quat[0] -
	q2Quat[1] * q1Quat[1] - q2Quat[2] * q1Quat[2];
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Binary multiplication operator.
//
// Use: public

Rotation
Fusion::operator *(const Rotation &q1, const Rotation &q2)
//
////////////////////////////////////////////////////////////////////////
{
    float q1Quat[4];
    float q2Quat[4];
    
    float prodQuat[4];
    
    q1.toQuaternion(q1Quat);
    q2.toQuaternion(q2Quat);

	multQuat(q1Quat, q2Quat, prodQuat);

	Rotation q;
	q.setQuaternion(prodQuat);
    
    return (q);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Keep the axis the same. Multiply the angle of rotation by
//    the amount 'scaleFactor'
//
// Use: public

void
Rotation::scaleAngle(float scaleFactor )
//
////////////////////////////////////////////////////////////////////////
{
    setValue( myAxis, (myAngle * scaleFactor) );
}

//
// 
//
////////////////////////////////////////////////////////////////////////
//
// Description:
//    Spherical linear interpolation: as t goes from 0 to 1, returned
//    value goes from rot0 to rot1.
//
// Use: public

Rotation
Rotation::slerp(const Rotation &rot0, const Rotation &rot1, float t)
//
////////////////////////////////////////////////////////////////////////
{
    Rotation  rot;
    float	omega, cosom, sinom;
    float	scalerot0, scalerot1;
    int         i;
    
    float rot0Quat[4];
    float rot1Quat[4];
    
    rot0.toQuaternion(rot0Quat);
    rot1.toQuaternion(rot1Quat);
    
    // Calculate the cosine
    cosom = rot0Quat[0]*rot1Quat[0] + rot0Quat[1]*rot1Quat[1]
	+ rot0Quat[2]*rot1Quat[2] + rot0Quat[3]*rot1Quat[3];
    
    // adjust signs if necessary
    if ( cosom < 0.0f ) {
	cosom = -cosom;
	for ( int j = 0; j < 4; j++ )
	    rot1Quat[j] = -rot1Quat[j];
    } 
    
    // calculate interpolating coeffs
    if ( (1.0f - cosom) > 0.00001f ) {
	// standard case
	omega = acosf(cosom);
	sinom = sinf(omega);
	scalerot0 = sinf((1.0f - t) * omega) / sinom;
	scalerot1 = sinf(t * omega) / sinom;
    } else {	
	// rot0 and rot1 very close - just do linear interp.
	scalerot0 = 1.0f - t;
	scalerot1 = t;
    }
    
    // build the new quarternion
    float slerpQuat[4];
    for (i = 0; i <4; i++)
	slerpQuat[i] = (float)(scalerot0 * rot0Quat[i] + scalerot1 * rot1Quat[i]);
    
    rot.setQuaternion(slerpQuat);
    
    return rot;
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Returns the norm (square of the 4D length) of the quaternion
//    defining the rotation.
//
// Use: private

float
Rotation::norm(const float quat[4]) const
//
////////////////////////////////////////////////////////////////////////
{
    return (quat[0] * quat[0] +
	quat[1] * quat[1] +
	quat[2] * quat[2] +
	quat[3] * quat[3]);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Normalizes a rotation quaternion to unit 4D length.
//
// Use: private

void
Rotation::normalize(const float quat[4], float normQuat[4])
//
////////////////////////////////////////////////////////////////////////
{
    float	dist = (1.0f / sqrtf(norm(quat)));
    
    normQuat[0] = quat[0] * dist;
    normQuat[1] = quat[1] * dist;
    normQuat[2] = quat[2] * dist;
    normQuat[3] = quat[3] * dist;
}


////////////////////////////////////////////////////////////////////////
//
// Description:
//    Converts the axis/angle into an equivalent quaternion
//
// Use: private
void
Rotation::toQuaternion(float quat[4]) const
{
    Vec3f	q;
    
    q = myAxis;
    
    q *= sinf(myAngle / 2.0f);
    
    quat[0] = q[0];
    quat[1] = q[1];
    quat[2] = q[2];
    
    quat[3] = cosf(myAngle / 2.0f);
}

void	
Rotation::multVec(const Vec3f &src, Vec3f &dst) const
{
	float q[4];
	toQuaternion(q);


	float vectorQuat[4], inverseQuat[4], tmpQuat[4], resultQuat[4];

	vectorQuat[0] = src[0];
	vectorQuat[1] = src[1];
	vectorQuat[2] = src[2];
	vectorQuat[3] = 0.0f;

	inverse().toQuaternion(inverseQuat);
	multQuat(vectorQuat, inverseQuat, tmpQuat);
	multQuat(q, tmpQuat, resultQuat);

	dst[0] = resultQuat[0];
	dst[1] = resultQuat[1];
	dst[2] = resultQuat[2];
}

//========== Lua Support ==========

static int
__inverse(lua_State* L)
{
	Args args(L);
	Rotation* r = (Rotation*) args.getUserData(-1);
	if (r == NULL)
		return 0;
	Rotation r1 = r->inverse();
	args.push(r1[0]);
	args.push(r1[1]);
	args.push(r1[2]);
	args.push(r1[3]);
	Rotation::create(args, 4);
	return 1;
}

static int
__slerp(lua_State* L)
{
	// stack: obj,destrot,t
	Args args(L);
	Rotation* r = (Rotation*) args.getUserData(-3);
	Rotation* r1 = (Rotation*) args.getUserData(-2);
	float t = (float) args.getNumber(-1);
	if (r == NULL || r1 == NULL) {
		args.push("invalid arguments to slerp");
		args.error();
		return 0;
	}

	Rotation r2 = Rotation::slerp(*r, *r1, t);
	args.push(r2[0]);
	args.push(r2[1]);
	args.push(r2[2]);
	args.push(r2[3]);
	Rotation::create(args, 4);
	return 1;
}

static int __mul(lua_State* L)
{
	// stack: r1,r2 or vec3f
	Args args(L);

	Rotation* r1 = (Rotation*) args.getUserData(-2);
	if (r1 == NULL)
		return 0;

	Value val = args[-1];
	Rotation r2;
	if (val.getValue(r2)) {
		r2 = *r1 * r2;
		args.push(r2[0]);
		args.push(r2[1]);
		args.push(r2[2]);
		args.push(r2[3]);
		Rotation::create(args, 4);
		return 1;
	}
	else {
		Vec3f v1, v2;
		if (val.getValue(v1)) {
			r1->multVec(v1, v2);
			args.push(v2[0]);
			args.push(v2[1]);
			args.push(v2[2]);
			Vec3f::create(args, 3);
			return 1;
		}
		else {
			args.push("invalid right operand for Rotation multiply");
			args.error();
			return 0;
		}
	}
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
		else if (prop[0] == 'a' && prop[1] == 'n' && prop[2] == 'g' && prop[3] == 'l' && prop[4] == 'e' && prop[5] == '\0')
			i = 3;
	}
	else if (args.isNumber(-1))
		i = (int) args.getNumber(-1);

	if (i > 3) {
		args.push("index out of range for Rotation");
		args.error();
		return 0;
	}

	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Rotation_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Rotation* r = (Rotation*) args.getUserData(-2);
		args.push((*r)[i]);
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
		else if (prop[0] == 'a' && prop[1] == 'n' && prop[2] == 'g' && prop[3] == 'l' && prop[4] == 'e' && prop[5] == '\0')
			i = 3;
	}
	else if (args.isNumber(-2))
		i = (int) args.getNumber(-2);

	if (i > 3) {
		args.push("index out of range for Rotation");
		args.error();
		return 0;
	}

	if (i < 0) {
		args.push("invalid property for Rotation");
		args.error();
	}
	else {
		Rotation* r = (Rotation*) args.getUserData(-3);
		(*r)[i] = (float) args[-1].getNumber();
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

static int __call(lua_State* L) { Args args(L); Rotation::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Rotation* r = (Rotation*) args.getUserData(1);
	if (r == NULL)
		return 0;
	args.push(Value(*r).getString());
	return 1;
}

static void
__setargs(Args& args, int32_t nargs)
{
	// stack:	obj
	//			rotation,obj
	//			vec3f,number,obj
	//			vec3f,vec3f,obj
	//			number,number,number,number,obj
	Vec3f v1, v2;
	Rotation r;

	switch(nargs) {
		case 0:
		case 1: return;
		case 2:
			args[-2].getValue(r);
			break;
		case 3:
			if (args[-3].getValue(v1)) {
				if (args[-2].getValue(v2)) {
					r.setValue(v1, v2);
				}
				else {
					r.setValue(v1, (float) args[-2].getNumber());
				}
			}
			else {
				args.push("invalid initializer for Rotation");
				args.error();
			}
			break;
		default:
			if (nargs <= 1 || nargs == 4) {
				args.push("invalid number of initializers for Rotation");
				args.error();
			}
			else {
				r.setValue(Vec3f((float) args[-5].getNumber(), (float) args[-4].getNumber(), (float) args[-3].getNumber()),
							(float) args[-2].getNumber());
			}
			break;
	}

	Rotation* rr = (Rotation*) args.getUserData(-1);
	if (rr != NULL)
		*rr = r;
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Rotation::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Rotation));
	args.pushProperty("__Rotation_mt");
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
		args.push(__inverse);
		args.setProperty("inverse", -2);
		args.push(__slerp);
		args.setProperty("slerp", -2);
		args.push(__mul);
		args.setProperty("__mul", -2);
		args.push(__concat);
		args.setProperty("__concat", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);

		// get the type from Value
		Rotation v;
		Value val(v);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Rotation_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}

