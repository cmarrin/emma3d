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
	//  Class: Vec2f
	//
	//  2D vector used to represet points or directions. Each component of
	//  the vector is a float.
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Vec2f {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Vec2f()	    { myVec[0] = 0; myVec[1] = 0; }

		~Vec2f() { }

		// Constructor given an array of 2 components
		Vec2f(const float v[2])				{ setValue(v); }

		// Constructor given 2 individual components
		Vec2f(float x, float y)				{ setValue(x, y); }

		// Returns dot (inner) product of vector and another vector
		float	dot(const Vec2f &v) const;

		// Returns pointer to array of 2 components
		const float	*getValue() const			{ return myVec; }

		// Returns 2 individual components
		void	getValue(float &x, float &y) const;

		// Returns geometric length of vector
		float	length() const;

		// Negates each component of vector in place
		void	negate();

		// Changes vector to be unit length
		float	normalize();

		// Sets value of vector from array of 2 components
		Vec2f &	setValue(const float v[2]);

		// Sets value of vector from 2 individual components
		Vec2f &	setValue(float x, float y);

		// Accesses indexed component of vector
		float &	  operator [](int i) 		{ return (myVec[i]); }
		const float & operator [](int i) const 	{ return (myVec[i]); }

		// Component-wise scalar multiplication and division operators
		Vec2f &	operator *=(float d);
		Vec2f &	operator /=(float d)
		{ return *this *= (1.0f / d); }

		// Component-wise vector addition and subtraction operators
		Vec2f &	operator +=(const Vec2f &u);
		Vec2f &	operator -=(const Vec2f &u);

		// Nondestructive unary negation - returns a new vector
		Vec2f	operator -() const;

		// Component-wise binary scalar multiplication and division operators
		FUSION_EXPORT friend Vec2f	operator *(const Vec2f &v, float d);
		FUSION_EXPORT friend Vec2f	operator *(float d, const Vec2f &v)
		{ return v * d; }
		FUSION_EXPORT friend Vec2f	operator /(const Vec2f &v, float d)
		{ return v * (1.0f / d); }

		// Component-wise binary vector addition and subtraction operators
		FUSION_EXPORT friend Vec2f	operator +(const Vec2f &v1, const Vec2f &v2);
		FUSION_EXPORT friend Vec2f	operator -(const Vec2f &v1, const Vec2f &v2);

		// Equality comparison operator
		FUSION_EXPORT friend int		operator ==(const Vec2f &v1, const Vec2f &v2);
		FUSION_EXPORT friend int		operator !=(const Vec2f &v1, const Vec2f &v2)
		{ return !(v1 == v2); }

		// need to define < for STL templates to work
		FUSION_EXPORT friend bool		operator <(const Vec2f &v1, const Vec2f &v2);

		// Equality comparison within given tolerance - the square of the
		// length of the maximum distance between the two vectors
		bool		equals(const Vec2f v, float tolerance) const;

	protected:
		float	myVec[2];		// Storage for vector components
	};

}
