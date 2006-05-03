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
// lib/database/include/Inventor/projectors/SbSphereSheetProjector.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "EmmaSphereProjector.h"
#include "EmmaPlane.h"

namespace Emma {

	/**
	 * The SphereSheetProjector is projector that is a sphere with a
	 * hyperbolic sheet draped over it.  As the mouse moves away from the
	 * sphere, rotation gradually turns into pure roll.
	 *
	 * This projector is good for trackballs that want to do a continuous
	 * roll. It allows pure roll as you move away from the sphere.
	 *
	 *	Warning: This projector tends to become unstable when
	 *	the mouse position is beyond about 2*radius from the
	 *	center of the sphere. Therefore, it is best to use this
	 *	as a large, window-sized trackball.
	 */
	class SphereSheetProjector : public SphereProjector
	{
	public:
		/**
		 * Default constructor.
		 * The default view volume is undefined.
		 * The default working space is identity (world space).
		 * The default sphere to use has a radius of 1.0 and is centered at (0,0,0).
		 * The default eye orientation is TRUE.
		 */
		EMMA_EXPORT SphereSheetProjector(bool orientToEye = true);

		/**
		 * Constructor taking the sphere.
		 */
		EMMA_EXPORT SphereSheetProjector(const Sphere &sph,
										 bool orientToEye = true);

		/**
		 * Destructor
		 */
		EMMA_EXPORT ~SphereSheetProjector() {}
	    
		/**
		 * Apply the projector using the given point, returning the
		 * point in three dimensions that it projects to.
		 * The point should be normalized from 0-1, with (0,0) at the lower-left.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	project(const Fusion::Vec2f &point);
		   
		/**
		 * Computes a rotation based on two points on this projector.
		 */
		EMMA_EXPORT virtual Fusion::Rotation	getRotation(const Fusion::Vec3f &point1,
															const Fusion::Vec3f &point2);

		
	protected:
		// Sets up the plane use to project on to.
		void		setupPlane();

		// The projection point in working space.
		Fusion::Vec3f		workingProjPoint;
	    
		// Information about the plane used for intersection testing.
		Fusion::Vec3f	planePoint;		// point on plane
		Fusion::Vec3f	planeDir;		// normal direction
		float			planeDist;		// distance from sphere center
		Plane			tolPlane;		// the plane itself
	};

}
