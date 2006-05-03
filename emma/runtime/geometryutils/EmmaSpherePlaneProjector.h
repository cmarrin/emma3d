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
// lib/database/include/Inventor/projectors/SbSpherePlaneProjector.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "EmmaSphereSectionProjector.h"

namespace Emma {

	/**
	 * This projector projects the mouse position onto a sphere with a plane
	 * cutting through it.  When the mouse position projects on to the plane,
	 * the rotations will be as if the plane is being dragged, causing the
	 * sphere to rotate beneath it. 
	 */
	class SpherePlaneProjector : public SphereSectionProjector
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
		SpherePlaneProjector(float edgeTol = 0.9, bool orientToEye = true);

		/**
		 * Constructor taking the sphere.
		 */
		SpherePlaneProjector( const  Sphere &sph,
							  float  edgeTol = 0.9,
							  bool orientToEye = true);

		/**
		 * Destructor
		 */
		~SpherePlaneProjector() {}

		/**
		 * Apply the projector using the given point, returning the
		 * point in three dimensions that it projects to.
		 * The point should be normalized from 0-1, with (0,0) at the
		 * lower-left.
		 */
		virtual Fusion::Vec3f	project(const Fusion::Vec2f &point);

		/**
		 * Computes a rotation based on two points on this projector.
		 */
		virtual Fusion::Rotation	getRotation(const Fusion::Vec3f &point1,
										const Fusion::Vec3f &point2);
			    
	protected:
		Fusion::Rotation		getRotation(const Fusion::Vec3f &point1, bool tol1, 
											const Fusion::Vec3f &point2, bool tol2);
	};

}
