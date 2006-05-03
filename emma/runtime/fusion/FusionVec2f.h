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
