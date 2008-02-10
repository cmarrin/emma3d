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

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Vec3f
	//
	//  3D vector used to represet points or directions. Each component of
	//  the vector is a float.
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Vec3f {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Vec3f()						{ myVec[0]=0; myVec[1]=0; myVec[2]=0; }

		~Vec3f() { }

		// Constructor given an array of 3 components
		Vec3f(const float v[3])
		{ myVec[0] = v[0]; myVec[1] = v[1]; myVec[2] = v[2]; }

		// Constructor given 3 individual components
		Vec3f(float x, float y, float z)
		{ myVec[0] = x; myVec[1] = y; myVec[2] = z; }

		// Returns right-handed cross product of vector and another vector
		Vec3f	cross(const Vec3f &v) const;

		// Returns dot (inner) product of vector and another vector
		float	dot(const Vec3f &v) const;

		// Returns pointer to array of 3 components
		const float	*getValue() const			{ return myVec; }

		// Returns 3 individual components
		void	getValue(float &x, float &y, float &z) const;

		// Returns geometric length of vector
		float	length() const;

		// Changes vector to be unit length
		float	normalize();

		// Negates each component of vector in place
		void	negate();

		// Sets value of vector from array of 3 components
		Vec3f &	setValue(const float v[3])
		{ myVec[0] = v[0]; myVec[1] = v[1]; myVec[2] = v[2]; return *this; }

		// Sets value of vector from 3 individual components
		Vec3f &	setValue(float x, float y, float z)
		{ myVec[0] = x; myVec[1] = y; myVec[2] = z; return *this; }

		// Sets value of vector to be convex combination of 3 other
		// vectors, using barycentic coordinates
		Vec3f &	setValue(const Vec3f &barycentic,
			const Vec3f &v0, const Vec3f &v1, const Vec3f &v2);

		// Accesses indexed component of vector
		float &	  operator [](int i) 		{ return (myVec[i]); }
		const float & operator [](int i) const	{ return (myVec[i]); }

		Vec3f	operator -() const
		{
			return Vec3f(-myVec[0], -myVec[1], -myVec[2]);
		}

		// Component-wise scalar multiplication and division operators
		Vec3f &	operator *=(float d);
		Vec3f &	operator /=(float d)
		{ return *this *= (float)(1.0 / d); }

		// Component-wise vector addition and subtraction operators
		Vec3f &	operator +=(Vec3f v);
		Vec3f &	operator -=(Vec3f v);

		// Component-wise binary scalar multiplication and division operators
		FUSION_EXPORT friend Vec3f	operator *(const Vec3f &v, float d)
		{
			return Vec3f(v.myVec[0] * d,
				v.myVec[1] * d,
				v.myVec[2] * d);
		}

		FUSION_EXPORT friend Vec3f	operator *(float d, const Vec3f &v)
		{ return v * d; }
		FUSION_EXPORT friend Vec3f	operator /(const Vec3f &v, float d)
		{ return v * (1.0f / d); }

		// Component-wise binary vector addition and subtraction operators
		FUSION_EXPORT friend Vec3f	operator +(const Vec3f &v1, const Vec3f &v2)
		{
			return Vec3f(v1.myVec[0] + v2.myVec[0],
				v1.myVec[1] + v2.myVec[1],
				v1.myVec[2] + v2.myVec[2]);
		}

		Vec3f	operator -(const Vec3f &v2) const
		{
			return Vec3f(myVec[0] - v2.myVec[0],
				myVec[1] - v2.myVec[1],
				myVec[2] - v2.myVec[2]);
		}

		// Equality comparison operator
		FUSION_EXPORT friend int		operator ==(const Vec3f &v1, const Vec3f &v2)
		{
			return (v1.myVec[0] == v2.myVec[0] &&
				v1.myVec[1] == v2.myVec[1] &&
				v1.myVec[2] == v2.myVec[2]);
		}

		FUSION_EXPORT friend int		operator !=(const Vec3f &v1, const Vec3f &v2)
		{ return !(v1 == v2); }

		// need to define < for STL templates to work
		FUSION_EXPORT friend bool		operator <(const Vec3f &v1, const Vec3f &v2)
		{
			if (v1.myVec[0] != v2.myVec[0]) {
				return (v1.myVec[0] < v2.myVec[0]);
			} 
			
			if (v1.myVec[1] != v2.myVec[1]) {
				return (v1.myVec[1] < v2.myVec[1]);
			} 

			return (v1.myVec[2] < v2.myVec[2]);
		}

		// Equality comparison within given tolerance - the square of the
		// length of the maximum distance between the two vectors
		bool		equals(const Vec3f v, float tolerance) const;

		// Returns principal axis that is closest (based on maximum dot
		// product) to this vector
		Vec3f		getClosestAxis() const;

	protected:
		float	myVec[3];		// Storage for vector components
	};

}
