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
	//  Class: Vec4f
	//
	//  4D vector used to represet points or directions. Each component of
	//  the vector is a float.
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Vec4f {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Vec4f()	    { myVec[0] = 0; myVec[1] = 0; myVec[2] = 0; myVec[3] = 0; }

		~Vec4f() { }

		// Constructor given an array of 4 components
		Vec4f(const float v[4])
		{ myVec[0] = v[0]; myVec[1] = v[1]; myVec[2] = v[2]; myVec[3] = v[3]; }

		// Constructor given 4 individual components
		Vec4f(float x, float y, float z, float w)
		{ myVec[0] = x; myVec[1] = y; myVec[2] = z; myVec[3] = w; }

		// Returns right-handed cross product of vector and another vector
		// treating the vector as (x/w, y/w, z/w)
		Vec3f	cross(const Vec4f &v) const;

		// Returns dot (inner) product of vector and another vector
		// treating the vector as (x/w, y/w, z/w)
		float	dot(const Vec4f &v) const;

		// divides x,y,z by w
		Vec3f	divideByW() const;

		// Returns pointer to array of 4 components
		const float	*getValue() const			{ return myVec; }

		// Returns 4 individual components
		void	getValue(float &x, float &y, float &z, float& w) const;

		// Returns geometric length of vector
		// treating the vector as (x/w, y/w, z/w)
		float	length() const;

		// Changes vector to be unit length
		float	normalize();

		// Negates each component of vector in place
		void	negate();

		// Sets value of vector from array of 4 components
		Vec4f &	setValue(const float v[4])
		{ myVec[0] = v[0]; myVec[1] = v[1]; myVec[2] = v[2]; myVec[3] = v[3]; return *this; }

		// Sets value of vector from 4 individual components
		Vec4f &	setValue(float x, float y, float z, float w)
		{ myVec[0] = x; myVec[1] = y; myVec[2] = z; myVec[3] = w; return *this; }


		// Accesses indexed component of vector
		float &	  operator [](int i) 		{ return (myVec[i]); }
		const float & operator [](int i) const	{ return (myVec[i]); }

		// Component-wise scalar multiplication and division operators
		Vec4f &	operator *=(float d);
		Vec4f &	operator /=(float d)
		{ return *this *= (float)(1.0 / d); }

		// Component-wise vector addition and subtraction operators
		Vec4f &	operator +=(Vec4f v);
		Vec4f &	operator -=(Vec4f v);

		// Nondestructive unary negation - returns a new vector
		Vec4f	operator -() const;

		// Component-wise binary scalar multiplication and division operators
		FUSION_EXPORT friend Vec4f	operator *(const Vec4f &v, float d)
		{
			return Vec4f(v.myVec[0] * d,
				v.myVec[1] * d,
				v.myVec[2] * d,
				v.myVec[3] * d);
		}

		FUSION_EXPORT friend Vec4f	operator *(float d, const Vec4f &v)
		{ return v * d; }
		FUSION_EXPORT friend Vec4f	operator /(const Vec4f &v, float d)
		{ return v * (1.0f / d); }

		// Component-wise binary vector addition and subtraction operators
		FUSION_EXPORT friend Vec4f	operator +(const Vec4f &v1, const Vec4f &v2)
		{
			return Vec4f(v1.myVec[0] + v2.myVec[0],
				v1.myVec[1] + v2.myVec[1],
				v1.myVec[2] + v2.myVec[2],
				v1.myVec[3] + v2.myVec[3]);
		}

		Vec4f	operator -(const Vec4f &v2) const
		{
			return Vec4f(myVec[0] - v2.myVec[0],
				myVec[1] - v2.myVec[1],
				myVec[2] - v2.myVec[2],
				myVec[3] - v2.myVec[3]);
		}

		// Equality comparison operator
		FUSION_EXPORT friend int		operator ==(const Vec4f &v1, const Vec4f &v2)
		{
			return (v1.myVec[0] == v2.myVec[0] &&
				v1.myVec[1] == v2.myVec[1] &&
				v1.myVec[2] == v2.myVec[2] &&
				v1.myVec[3] == v2.myVec[3]);
		}

		FUSION_EXPORT friend int		operator !=(const Vec4f &v1, const Vec4f &v2)
		{ return !(v1 == v2); }

		// need to define < for STL templates to work
		FUSION_EXPORT friend bool		operator <(const Vec4f &v1, const Vec4f &v2)
		{
			if (v1.myVec[0] != v2.myVec[0]) {
				return (v1.myVec[0] < v2.myVec[0]);
			}

			if (v1.myVec[1] != v2.myVec[1]) {
				return (v1.myVec[1] < v2.myVec[1]);
			}

			if (v1.myVec[2] != v2.myVec[2]) {
				return (v1.myVec[2] < v2.myVec[2]);
			}

			return (v1.myVec[3] < v2.myVec[3]);
		}

		// Equality comparison within given tolerance - the square of the
		// length of the maximum distance between the two vectors
		bool		equals(const Vec4f& v, float tolerance) const;

	protected:
		float	myVec[4];		// Storage for vector components
	};

}
