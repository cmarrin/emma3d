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
// lib/database/include/Inventor/projectors/SbPlaneProjector.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "EmmaProjector.h"
#include "EmmaPlane.h"


namespace Emma {

	/**
	 * This projects the mouse onto a plane in world space. 
	 * If orientToEye is set to true, the plane will be oriented to the eye. 
	 * Use setWorkingSpace() to give a matrix that transforms to local space.
	 */
	class PlaneProjector : public Projector
	{
	public:
  
		/**
		 * Constructor
		 * The default plane passes through the origin and is
		 * oriented toward the Z axis.
		 */
		EMMA_EXPORT PlaneProjector(bool orient = false);
    
		/**
		 * Constructor that takes a plane.
		 */
		EMMA_EXPORT PlaneProjector(const Plane &plane, bool orient = false);

		/**
		 * Destructor
		 */
		EMMA_EXPORT ~PlaneProjector(){};
    
		/**
		 * Apply the projector using the given point, returning the
		 * point in three dimensions that it projects to.
		 * The point should be normalized from 0-1, with (0,0) at
		 * the lower-left.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	    project(const Fusion::Vec2f &point);

		/**
		 * Set/get the plane to use.
		 */
		EMMA_EXPORT void		setPlane(const Plane &plane);

		EMMA_EXPORT const Plane &	getPlane() const	{ return plane; }

		/**
		 * Set/get whether the projector should be oriented towards
		 * the eye.
		 * If orient is set to TRUE, the given plane's direction
		 * is ignored, and the plane will be oriented to the eye. 
		 * It will pass through the same point from the origin defined
		 * by the original dir * dist;
		 * Set to false if the plane's direction should remain in working space.
		 */
		EMMA_EXPORT void		setOrientToEye(bool orientToEye);
		EMMA_EXPORT bool		isOrientToEye()	const		{ return orientToEye; }
		
		/**
		 * Get a vector on this plane given two normalized mouse points.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	getVector(const Fusion::Vec2f &mousePosition1,
													  const Fusion::Vec2f &mousePosition2);

		/**
		 * Get a vector given the current mouse point.
		 * Uses the last point on this projector from the previous
		 * call to getVector or setStartPostion. Do not use this
		 * if the working space transform is changing since
		 * the new point will be in a different space than
		 * the old one.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	getVector(const Fusion::Vec2f &mousePosition);

		/**
		 * Set the initial position from a mouse position.
		 */
		EMMA_EXPORT void		setStartPosition(const Fusion::Vec2f &mousePosition)
			{ lastPoint = project(mousePosition); }

		/**
		 * Set the initial position from a point on the projector.
		 */
		EMMA_EXPORT void		setStartPosition(const Fusion::Vec3f &point)
			{ lastPoint = point; }

	protected:
		
		Plane	plane;
		bool	orientToEye;	// true if plane should be oriented to eye.
		bool	needSetup;		// Set true when plane or orientToEye changes.
		Plane	nonOrientPlane;	// Non-EyeOriented plane.

		Fusion::Vec3f	lastPoint;	// Cached last point.

		void	setupPlane();	// Sets up plane orientation, if necessary.
	};
}

