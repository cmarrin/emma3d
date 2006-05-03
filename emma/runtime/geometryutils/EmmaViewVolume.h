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

#include <FusionVec3f.h>
	
namespace Emma {

	class Matrix;
	class Fusion::Vec2f;
	class Line;
	class Plane;
	class Fusion::Rotation;
	class Box3f;

	/**
	 *  Defines a 3D view volume. For perspective projection, the view
	 *  volume is a frustum. For orthographic (parallel) projection, the
	 *  view volume is a rectangular prism.
	 */
	class ViewVolume {
	public:

		/**
		 * Default constructor
		 */
		ViewVolume();
		~ViewVolume()			       {}

		/**
		 * Returns two matrices corresponding to the view volume.  The
		 * first is a viewing matrix, which is guaranteed to be an affine
		 * transformation.  The second is suitable for use as a projection
		 * matrix in GL.
		 */
		void		getMatrices(Matrix &affine, Matrix &proj) const;

		/**
		 * Like the method above, but returns the affine and projection parts
		 * together in one matrix (i.e. affine.multRight( proj ) ).
		 */
		Matrix		getMatrix() const;

		/**
		 * Returns a matrix that transforms the view volume into camera
		 * space: it translates the view volume so the view point is at
		 * the origin, and rotates it so the view direction is along the
		 * negative z axis.
		 */
		Matrix		getCameraSpaceMatrix() const;

		/**
		 * Maps a 2d point (in 0 <= x,y <= 1) to a 3d line.
		 */
		void		projectPointToLine(const Fusion::Vec2f &pt,
									   Line &line) const;
		void		projectPointToLine(const Fusion::Vec2f &pt,
									   Fusion::Vec3f &line0, Fusion::Vec3f &line1) const;

		/**
		 * Maps the 3d point in world coordinates to a 2d point in
		 * normalized screen coordinates (0 <= x,y,z <= 1, 0 <= z <= 1).
		 * The z-screen coordinate represents the homogonized z coordinate
		 * which goes (non-linearly) from 0 at the near clipping plane to
		 * 1 at the far clipping plane.
		 */
		void		projectToScreen(const Fusion::Vec3f &src,
									Fusion::Vec3f &dst) const;

		/**
		 * Returns a plane parallel to the near (or far) plane of the view
		 * volume at a given distance from the projection point (eye)
		 */
		Plane		getPlane(float distFromEye) const;

		/**
		 * Returns the point along the line of sight at the given distance
		 * from the projection point (eye)
		 */
		Fusion::Vec3f		getSightPoint(float distFromEye) const;

		/**
		 * Returns the projection of a given point in normalized screen
		 * coords (see projectToScreen()) onto the plane parallel to the
		 * near plane that is at distFromEye units from the eye
		 */
		Fusion::Vec3f		getPlanePoint(float distFromEye,
										  const Fusion::Vec2f &normPoint) const;

		/**
		 * Returns a rotation that would align a viewed object so that
		 * its positive x-axis (of its object space) is to the right in
		 * the view and it's positive y-axis is up. If rightAngleOnly is
		 * TRUE, it will come as close as it can to this goal by using
		 * only 90 degree rotations.
		 */
		Fusion::Rotation	getAlignRotation(bool rightAngleOnly = false) const;

		/**
		 * Returns a scale factor that would scale a unit sphere centered
		 * at worldCenter so that it would appear to have the given radius
		 * in normalized screen coordinates when projected onto the near plane
		 */
		float		getWorldToScreenScale(const Fusion::Vec3f &worldCenter,
										  float normRadius) const;

		/**
		 * Projects the given 3D bounding box onto the near plane and
		 * returns the size (in normalized screen coords) of the
		 * rectangular region that encloses it
		 */
		Fusion::Vec2f		projectBox(const Box3f &box) const;

		/**
		 * Given a view volume, this narrows the view to the given sub-rectangle
		 * of the near plane. The coordinates of the rectangle are between
		 * 0 and 1, where (0,0) is the lower-left corner of the near plane
		 * and (1,1) is the upper-right corner.
		 */
		ViewVolume	narrow(float left,  float bottom,
						   float right, float top) const;

		/**
		 * Narrow a view volume by the given box.  The box must lie inside
		 * the unit cube, and the view will be shrunk according to the
		 * size of the box.
		 */
		ViewVolume	narrow(const Box3f &box) const;

		/**
		 * Sets up an orthographic view volume with the given sides.
		 * The parameters are the same as for the GL ortho() routine.
		 */
		void		ortho(float left,   float right,
						  float bottom, float top,
						  float near,   float far);

		/**
		 * Sets up a perspective view volume with the given field of view
		 * and aspect ratio. The parameters are the same as for the GL
		 * perspective() routine, except that the field of view angle is
		 * specified in radians.
		 */
		void		perspective(float fovy, float aspect,
								float near, float far);

		/**
		 * Rotate the camera view direction.  Note that this accomplishes
		 * the reverse of doing a GL rotate() command after defining a
		 * camera, which rotates the scene viewed by the camera.
		 */
		void		rotateCamera(const Fusion::Rotation &q);

		/**
		 * Translate the camera viewpoint.  Note that this accomplishes
		 * the reverse of doing a GL translate() command after defining a
		 * camera, which translates the scene viewed by the camera.
		 */
		void		translateCamera(const Fusion::Vec3f &v);

		/**
		 * Returns the positive z axis in eye space.  In this coordinate
		 * system, the z value of the near plane should be GREATER than the
		 * z value of the far plane.
		 */
		Fusion::Vec3f		zVector() const;

		/**
		 * Returns a narrowed view volume which contains as tightly as
		 * possible the given interval on the z axis (in eye space).  The
		 * returned view volume will never be larger than the current volume,
		 * however.  Near and far are given in terms of zVector(): this
		 * means that near > far must hold.
		 */
		ViewVolume	zNarrow(float near, float far) const;

		/**
		 * Scales width and height of view volume by given factor
		 */
		void		scale(float factor);

		/**
		 * Scales view volume to be the given ratio of its current width
		 * or height, leaving the resulting view volume centered about the
		 * same point (in the near plane) as the current one.
		 */
		void		scaleWidth(float ratio);
		void		scaleHeight(float ratio);

		enum ProjectionType	{ 
			ORTHOGRAPHIC, 
			PERSPECTIVE 
		};

		/**
		 * Get projection type
		 */
		ProjectionType	getProjectionType() const  { return type; }

		/**
		 * Get projection point
		 */
		const Fusion::Vec3f &	getProjectionPoint() const { return projPoint; }

		/**
		 * Get projection direction
		 */
		const Fusion::Vec3f &	getProjectionDirection() const   { return projDir; }

		/**
		 * Returns distance from projection point to near plane
		 */
		float		getNearDist() const	   { return nearDist; }

		/**
		 * return bounds of viewing frustum
		 */
		float		getWidth() const      { return (lrfO-llfO).length(); }
		float		getHeight() const     { return (ulfO-llfO).length(); }
		float		getDepth() const      { return nearToFar; }

	private:
		// Transforms the view volume by the given matrix. NOTE: if the
		// matrix performs a scale and a rotation, angles between the
		// transformed projection direction and the sides of the view
		// volume may not be preserved.
		void	transform(const Matrix &matrix);

		// Returns TRUE if view volume contains point
		bool	intersect(const Fusion::Vec3f &point) const;

		// Returns TRUE if line segment between 2 points may intersect
		// volume. Returns closest point on line to center ray of volume
		// if intersection is found.
		bool	intersect(const Fusion::Vec3f &p0, const Fusion::Vec3f &p1,
						  Fusion::Vec3f &closestPoint) const;

		// Returns TRUE if bounding box may intersect volume
		bool	intersect(const Box3f &box) const;

		// Returns TRUE if the bounding box defined by min,max is totally
		// outside plane p.
		bool	outsideTest(const Plane &p,
							const Fusion::Vec3f &min, const Fusion::Vec3f &max) const;

		ProjectionType type;

		// Note that there is redundant info in this data structure and its
		// elements should not be changed by hand.  
		Fusion::Vec3f	projPoint;		// must be (0,0,0) for ortho
		Fusion::Vec3f	projDir;
		float	nearDist;		// distance to near plane
		float	nearToFar;		// distance between z clips
		Fusion::Vec3f	llf;
		Fusion::Vec3f	lrf;
		Fusion::Vec3f	ulf;
		
		// Points on the near clipping plane.  Add in the projPoint to
		// figure out where they are in world space:
		Fusion::Vec3f	llfO;			// x = -w, y = -w, z = -w
		Fusion::Vec3f	lrfO;			// x =  w, y = -w, z = -w
		Fusion::Vec3f	ulfO;			// x = -w, y =  w, z = -w
	};
};
