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
