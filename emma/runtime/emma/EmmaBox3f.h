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

#include "Emma.h"
#include "FusionVec3f.h"
#include "EmmaMatrix.h"

namespace Emma {

	class Box3f {
	public:
		/**
		 * Default constructor - leaves box totally empty
		 */
		EMMA_EXPORT Box3f()						{ makeEmpty(); }

		/**
		 * Constructor given bounds 
		 */
		EMMA_EXPORT Box3f(float xmin, float ymin, float zmin,
			float xmax, float ymax, float zmax)
		{ min.setValue(xmin, ymin, zmin); max.setValue(xmax, ymax, zmax); }

		/**
		 * Constructor given minimum and maximum points 
		 */
		EMMA_EXPORT Box3f(const Fusion::Vec3f &_min, const Fusion::Vec3f &_max)
		{ min = _min; max = _max; }

		EMMA_EXPORT ~Box3f()						{ }

		/**
		 * Returns the min and max points
		 */
		EMMA_EXPORT const Fusion::Vec3f &	getMin() const { return min; }
		EMMA_EXPORT const Fusion::Vec3f &	getMax() const { return max; }
		EMMA_EXPORT Fusion::Vec3f &	        getMin()       { return min; }
		EMMA_EXPORT Fusion::Vec3f &	        getMax()       { return max; }

		/**
		 * Returns the center of a box
		 */
		EMMA_EXPORT Fusion::Vec3f	getCenter() const;

		/**
		 * Extends Box3f (if necessary) to contain given 3D point
		 */
		EMMA_EXPORT void	extendBy(const Fusion::Vec3f &pt);

		/**
		 * Extends Box3f (if necessary) to contain given Box3f
		 */
		EMMA_EXPORT void	extendBy(const Box3f &bb);

		/**
		 * Returns TRUE if intersection of given point and Box3f is not empty
		 */
		EMMA_EXPORT bool	intersect(const Fusion::Vec3f &pt) const;

		/**
		 * Returns TRUE if intersection of given Box3f and Box3f is not empty
		 */
		EMMA_EXPORT bool	intersect(const Box3f &bb) const;

		/**
		 * Returns TRUE if bounding box is completely outside the
		 * view-volume defined by the model+view+projection matrix given.
		 * "cullBits" keeps track of which view-volume clipping planes the
		 * box is completely inside of; if a 'parent' bounding box of this
		 * bounding box was found to be completely inside the left/right
		 * clipping planes, the low bit of cullBits will be set to zero,
		 * and this routine will not test this box against those planes.
		 * When cullBits is zero, it is a waste of time to call this
		 * function!  Before calling this the first time, set cullBits to
		 * 7 
		 */
		EMMA_EXPORT bool	outside(const Matrix &MVP, int &cullBits) const;

		/**
		 * Common get and set functions
		 */
		EMMA_EXPORT void	setBounds(float xmin, float ymin, float zmin,
				float xmax, float ymax, float zmax)
		{ min.setValue(xmin, ymin, zmin); max.setValue(xmax, ymax, zmax); }

		EMMA_EXPORT void	setBounds(const Fusion::Vec3f &_min, const Fusion::Vec3f &_max)
		{ min = _min; max = _max; }

		EMMA_EXPORT void	getBounds(float &xmin, float &ymin, float &zmin,
				float &xmax, float &ymax, float &zmax) const
		{ min.getValue(xmin, ymin, zmin); max.getValue(xmax, ymax, zmax); }

		EMMA_EXPORT void	getBounds(Fusion::Vec3f &_min, Fusion::Vec3f &_max) const
		{ _min = min; _max = max; }

		/**
		 * Returns the closest point on the box to the given point.
		 * (Returns the point on the center of the Z face if passed the
		 * center.)
		 */
		EMMA_EXPORT Fusion::Vec3f	getClosestPoint(const Fusion::Vec3f &point);
	    
		/**
		 * Returns origin (minimum point) of box
		 */
		EMMA_EXPORT void	getOrigin(float &originX,
				float &originY,
				float &originZ) const
		{ originX = min[0]; originY = min[1]; originZ = min[2]; }

		/**
		 * Returns size of box
		 */
		EMMA_EXPORT void	getSize(float &sizeX, float &sizeY, float &sizeZ) const
		{ sizeX = max[0] - min[0];
		sizeY = max[1] - min[1];
			sizeZ = max[2] - min[2]; }

		/**
		 * Sets Box3f to contain nothing
		 */
		EMMA_EXPORT void	makeEmpty();

		/**
		 * Checks if the box is empty (degenerate)
		 * note that this relies on boxes being completely degenerate if
		 * they are degenerate at all.  All member functions preserve this
		 * invariant.
		 */
		EMMA_EXPORT bool	isEmpty()  const		{ return max[0] < min[0]; }

		/**
		 * Checks if the box has volume; i.e., all three dimensions have
		 * positive size
		 */
		EMMA_EXPORT bool	hasVolume() const
		{ return (max[0] > min[0] && max[1] > min[1] && max[2] > min[2] ); }

		/**
		 * Finds the extent of a box along a particular direction
		 */
		EMMA_EXPORT void	getSpan(const Fusion::Vec3f &direction,
				float &dMin, float &dMax) const;

		/**
		 * Transforms Box3f by matrix, enlarging Box3f to contain result
		 */
		EMMA_EXPORT void	transform(const Matrix &m);

		/**
		 * Gives the volume of the box (0 for an empty box)
		 */
		EMMA_EXPORT float	getVolume() const;

		/**
		 * Equality comparisons
		 */
		FUSION_EXPORT friend int          operator ==(const Box3f &b1, const Box3f &b2)
		{ return ( (b1.min == b2.min) && (b1.max == b2.max ) ); }

		FUSION_EXPORT friend int          operator !=(const Box3f &b1, const Box3f &b2)
		{ return !(b1 == b2); }

	private:
		// Minimum and maximum points
		Fusion::Vec3f	min, max;
	};

}
