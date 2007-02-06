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
	  
	- The names of the contributors may not be used to endorse or promote 
	  products derived from this software without specific prior written 
	  permission.
	  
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
#include "FusionVec3f.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Rotation
	//
	//  Rotation specfication. It is stored internally as an axis/angle 
	//	pair
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Rotation {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Rotation() : myAxis(0,0,1), myAngle(0) { }

		// Constructor given 3D rotation axis vector and angle in radians
		Rotation(const Vec3f &axis, float radians)
		{ setValue(axis, radians); }

		// Constructor for rotation that rotates one direction vector to another
		Rotation(const Vec3f &rotateFrom, const Vec3f &rotateTo)
		{ setValue(rotateFrom, rotateTo); }
		
		// Constructor assuming from and to points are projections from unit sphere.
		Rotation(const Vec2f &rotateFrom, const Vec2f &rotateTo)
		{ setValue(rotateFrom, rotateTo); }
		
		static Rotation fromQuaternion(float q0, float q1, float q2, float q3)
		{ Rotation r; r.setQuaternion(q0, q1, q2, q3); return r; }
		
		// Returns pointer to array of 4 components defining quaternion
		void		getQuaternion(float quat[4]) const;

		// Returns 4 individual components of rotation quaternion 
		void		getQuaternion(float &q0, float &q1,
					float &q2, float &q3) const;

		// Returns corresponding 3D rotation axis vector and angle in radians
		void		getValue(Vec3f &axis, float &radians) const;

		// Returns the axis
		const Vec3f& getAxis() const { return myAxis; }

		// Returns the angle, in radians
		float getAngle() const { return myAngle; }

		// Changes a rotation to be its inverse
		Rotation &	invert();

		// Returns the inverse of a rotation
		Rotation		inverse() const
		{ Rotation q = *this; return q.invert(); }

		// Sets value of rotation from array of 4 components of a quaternion
		Rotation &	setQuaternion(const float q[4]);

		// Sets value of rotation from 4 individual components of a quaternion 
		Rotation &	setQuaternion(float q0, float q1, float q2, float q3);

		// Sets value of vector from 3D rotation axis vector and angle in radians
		Rotation &	setValue(const Vec3f &axis, float radians);

		// Sets rotation to rotate one direction vector to another
		Rotation &	setValue(const Vec3f &rotateFrom,
					const Vec3f &rotateTo);

		// Sets rotation to rotate one direction vector to another,
		//	assumes the from and to are projections from unit sphere
		//	onto the x,y plane.
		Rotation &	setValue(const Vec2f &rotateFrom, const Vec2f &rotateTo);

		// Accesses indexed component of rotation
		float &	  operator [](int i) 		
		{ return (i <= 0) ? (myAxis[0]) : ((i >= 3) ? myAngle : (myAxis[i])); }
		const float & operator [](int i) const
		{
		if (i <= 0)
			return myAxis[0];
		else if (i >= 3)
			return myAngle;
		else return myAxis[i];
		}
			
		// Multiplies by another rotation; results in product of rotations
		Rotation &	 operator *=(const Rotation &q);

		// Equality comparison operator
		FUSION_EXPORT friend int	operator ==(const Rotation &q1, const Rotation &q2);
		FUSION_EXPORT friend int	operator !=(const Rotation &q1, const Rotation &q2)
		{ return !(q1 == q2); }

		// need to define < for STL templates to work
		FUSION_EXPORT friend bool		operator <(const Rotation &q1, const Rotation &q2);

		// Equality comparison within given tolerance - the square of the
		// length of the maximum distance between the two quaternion vectors
		bool		equals(const Rotation &r, float tolerance) const;

		// Multiplication of two rotations; results in product of rotations
		FUSION_EXPORT friend Rotation	operator *(const Rotation &q1, const Rotation &q2);

		void multVec(const Vec3f &src, Vec3f &dst) const;

		// Keep the axis the same. Multiply the angle of rotation by 
		// the amount 'scaleFactor'
		void scaleAngle( float scaleFactor );

		// Spherical linear interpolation: as t goes from 0 to 1, returned
		// value goes from rot0 to rot1
		static Rotation	slerp(const Rotation &rot0,
					const Rotation &rot1, float t);

		// Null rotation
		static Rotation	identity()
		{ return Rotation(Vec3f(0.0f, 0.0f, 1.0f), 0.0f); }

	private:
		Vec3f	myAxis;
		float	myAngle;

		void	toQuaternion(float quat[4]) const;

		// Returns the norm (square of the 4D length) of a rotation's quaterion
		float	norm(const float quat[4]) const;

		// Normalizes a rotation quaternion to unit 4D length
		void	normalize(const float quat[4], float normQuat[4]);
	};
}
