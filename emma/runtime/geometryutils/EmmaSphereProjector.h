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
// lib/database/include/Inventor/projectors/SbSphereProjector.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "EmmaProjector.h"
#include "EmmaSphere.h"
#include "FusionVec3f.h"

namespace Emma {	
	
/**
 * This is an abstract base class for projectors
 * that somehow use a sphere in their projection.
 */
	class SphereProjector : public Projector
	{
	public:
		/**
		 * Apply the projector using the given point, returning the
		 * point in three dimensions that it projects to.
		 * The point should be normalized from 0-1, with (0,0) at the lower-left.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	project(const Fusion::Vec2f &point) = 0;

		/**
		 * Same as above, but also get a rotation from the last
		 * projected point to this one.
		 */
		EMMA_EXPORT Fusion::Vec3f		projectAndGetRotation(const Fusion::Vec2f &point,
															  Fusion::Rotation &rot);

		/**
		 * Reset the last projected point from previous call to
		 * projectAndGetRotation
		 */
		EMMA_EXPORT void				resetLastPoint() { lastPoint = Fusion::Vec3f(); }
		
		/**
		 * Get a rotation given two points on this sphere projector.
		 */
		EMMA_EXPORT virtual Fusion::Rotation	getRotation(const Fusion::Vec3f &point1,
															const Fusion::Vec3f &point2) = 0;

		// Set/get the sphere to use.
		EMMA_EXPORT void		setSphere(const Sphere &sph);
		EMMA_EXPORT const Sphere &	getSphere() const		  { return sphere; }

		// Set/get whether the projector should always be oriented towards the eye.
		// Set to FALSE if the tolerance should be evaluated in working space.
		EMMA_EXPORT void		setOrientToEye(bool orientToEye);
		EMMA_EXPORT bool		isOrientToEye()	const		{ return orientToEye; }

		// Set/get whether the projector should intersect the half of the 
		// sphere that faces the eye.
		// Set to FALSE if the projector should intersect with the rear half.
		EMMA_EXPORT void		setFront(bool inFront);
		EMMA_EXPORT bool		isFront()	const	{ return intersectFront; }
		EMMA_EXPORT bool		isPointInFront( const Fusion::Vec3f &point ) const;

		// Set the transform space to work in.
		EMMA_EXPORT virtual void	    setWorkingSpace(const Matrix &space);

		
		// Destructor
		EMMA_EXPORT ~SphereProjector(){};
    
	protected:
		// Constructors
		// The default sphere to use has a radius of 1.0 and is centered at (0,0,0).
		SphereProjector(bool orientToEye);
		SphereProjector(const Sphere &s, bool orientToEye);

		// Are intersections done on the front half (if not, they're done on
		// the back half) of the sphere?
		bool      intersectFront;

		// Just like sphere::intersect, except always returns
		// the intersection that is in "front".
		bool	intersectSphereFront(const Line &l, Fusion::Vec3f &result);

		Sphere	sphere;			// The sphere being used.
		bool	orientToEye;		// TRUE if always oriented to eye.
		bool	needSetup;		// Set TRUE whenever sphere, work space
		// or orientation changes.

		// cached last point on this projector
		Fusion::Vec3f	lastPoint;
	};

}

