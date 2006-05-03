/*-------------------------------------------------------------------------
This source file is a part of 
(Extensible Multi Media Architecture)

For the latest info, see http://www.3d.org/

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
// lib/database/include/Inventor/projectors/SbSphereSectionProjector.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "EmmaSphereProjector.h"
#include "EmmaPlane.h"
#include "FusionVec3f.h"

namespace Emma {

	class Fusion::Rotation;
	class Fusion::Vec2f;
	
	/**
	 * This projector projects the mouse position onto the section of a sphere
	 * that has been sliced by a plane.  The tolerance slice can be specified
	 * as a fraction of the radius of the sphere. The projection point will not
	 * extend beyond the sliced portion of the sphere.
	 *
	 * This projector is good for trackballs that only do pure roll when the
	 * mouse is off the sliced portion of the sphere.
	 */
	class SphereSectionProjector : public SphereProjector
	{
	public:
		/**
		 * Default constructor.
		 * The default view volume is undefined.
		 * The default working space is identity (world space).
		 * The default sphere to use has a radius of 1.0 and is centered at (0,0,0).
		 * The default edge tolerance is .9.
		 * The default eye orientation is true.
		 */
		EMMA_EXPORT SphereSectionProjector(float  edgeTol = .9,
										   bool orientToEye = true);
		/**
		 * Constructor taking the sphere.
		 */
		EMMA_EXPORT SphereSectionProjector(const Sphere &sph,
										   float edgeTol = .9, 
										   bool orientToEye = true);
		/**
		 * Destructor
		 */
		EMMA_EXPORT ~SphereSectionProjector() {}

		/**
		 * Apply the projector using the given point, returning the
		 * point in three dimensions that it projects to.
		 * The point should be normalized from 0-1, with (0,0) at the
		 * lower-left.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	project(const Fusion::Vec2f &point);

		/**
		 * Computes a rotation based on two points on this projector.
		 */
		EMMA_EXPORT virtual Fusion::Rotation	getRotation(const Fusion::Vec3f &point1,
															const Fusion::Vec3f &point2);

		/**
		 * Set/get the edge tolerance as a fraction of the
		 * radius of the sphere. If this is 1.0, the projector is a
		 * hemisphere. If this is .1, the projector is a slice of
		 * the sphere with radius .1*radius.  Default is .9.
		 */
		EMMA_EXPORT void		setTolerance(float edgeTol);
		EMMA_EXPORT float		getTolerance() const		  { return tolerance; }

		/**
		 * Set/get the radial rotation factor.
		 * When the mouse is dragged off of the edge of the sphere, the mouse
		 * motion can be classified as either tangential (moving in a circle
		 * around the sphere) or radial (moving toward or away from the center).
		 * The tangential motion will always map to a rotation around the center, 
		 * (like the hands of a clock).
		 * The radial motion, by default, has no effect. But if you set the 
		 * radialFactor to be > 0.0, this motion will make the sphere rotate
		 * as if the mouse is pulling the top of the sphere out toward the
		 * mouse. 
		 * If radialFactor = 1.0, then pulling has a 'normal' feel. (that is, the
		 * mouse motion causes the same amount of rotation as if you had rotated
		 * by hitting the actual surface of the sphere, instead of moving off the
		 * Default is 0.0
		 */
		EMMA_EXPORT void		setRadialFactor(float rad = 0.0) { radialFactor = rad;}
		EMMA_EXPORT float		getRadialFactor() const	 { return radialFactor; }

		/**
		 * Find whether this point on the sphere or tolerance
		 * plane is within tolerance.
		 */
		EMMA_EXPORT bool		isWithinTolerance(const Fusion::Vec3f &point);
    
	protected:
  
		// Sets up the tolerance slice.
		virtual void	setupTolerance();

		// Information about the slice tolerance.
		float		tolerance;  // the edge tolerance
		float		tolDist;    // dist from planePoint to tolerance slice

		float               radialFactor;
    
		// Information about the plane used for intersection testing.
		Fusion::Vec3f	planePoint;		// point on plane
		Fusion::Vec3f	planeDir;		// normal direction
		float	planeDist;		// distance from sphere center
		Plane	tolPlane;		// the plane itself
	};
}
