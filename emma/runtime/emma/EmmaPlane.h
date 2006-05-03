/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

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

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This uses code extracted from SGI's OpenInventor code, from the file:
// lib/database/include/Inventor/SbLinear.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "FusionVec3f.h"

namespace Emma {

	class Matrix;
	class Line;

	/**
	 *  Holds a vector that represents the normal to the plane plus a
	 *	float that corresponds to D in the plane equation Ax + By + Cz + D = 0
	 *	where (A,B,C) is the normal
	 */
	class Plane {
	public:

		/**
		 * Default constructor
		 */
		EMMA_EXPORT Plane() : myNormal(1.0f,0.0f,0.0f), myD(0.0f) { }
		virtual ~Plane() { };

		/**
		 * Construct a plane given normal and distance from origin along normal.
		 * Orientation is given by the normal vector n.
		 */
		EMMA_EXPORT Plane(const Fusion::Vec3f& n, float D) { setValue(n, D); }
		EMMA_EXPORT Plane(float a, float b, float c, float d) { setValue(a,b,c,d); }

		/**
		 * Construct a plane given 3 points.
		 * Orientation is computed by taking (p1 - p0) x (p2 - p0) and
		 * pointing the normal in that direction.
		 */
		EMMA_EXPORT Plane(const Fusion::Vec3f &p0, const Fusion::Vec3f &p1, const Fusion::Vec3f &p2);

		/**
		 * Construct a plane given normal and a point to pass through
		 * Orientation is given by the normal vector n.
		 */
		EMMA_EXPORT Plane(const Fusion::Vec3f &n, const Fusion::Vec3f &p);

		/**
		 * Returns the normal vector and distance from origin
		 */
		void					getValue(Fusion::Vec3f& normal, float& D) const;
		const Fusion::Vec3f&	getNormal() const { return myNormal; }
		float					getDistanceFromOrigin() const { return myD; }

		/**
		 * Sets the normal and D
		 */
		EMMA_EXPORT void	setValue(const Fusion::Vec3f& normal, float D);

		EMMA_EXPORT void	setValue(float a, float b, float c, float d) { myNormal.setValue(a,b,c); myD = d; }

		/**
		 * transforms plane by the given matrix
		 * if matIsInvTranspose is true, then the inverse transpose matrix has already
		 * been computed and should be used
		 */
		void	transform(const Matrix& mat, bool matIsInvTranspose);

		/**
		 * Returns TRUE if the given point is within the half-space
		 * defined by the plane
		 */
		EMMA_EXPORT bool	isInHalfSpace(const Fusion::Vec3f &point) const;
		
		
		/**
		 * Returns the distance from the plane to the passed point as measured
		 * along the normal vector
		 */
		EMMA_EXPORT float	distFromPlane(const Fusion::Vec3f& point);

		/**
		 * offset a plane by a given distance
		 */
		EMMA_EXPORT void	    offset(float d) { myD += d; }

		/**
		 * Intersect line and plane.
		 * @param l line to intersect with plane.
		 * @param intersection the returned intersection point
		 * @return true if there is an intersection, false if line is parallel
		 * to plane 
		 */
		EMMA_EXPORT bool		intersect(const Line &l, 
										  Fusion::Vec3f &intersection) const;

	private:
		Fusion::Vec3f	myNormal;
		float	myD;
	};

}
