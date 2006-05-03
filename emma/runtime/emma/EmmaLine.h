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

namespace Emma {

	class Box3f;
	
	/**
	 * Represents a directed line in 3D space.
	 */
	class Line {
	public:
		Line() : pos(0,0,0), dir(0,0,0)	{}
		virtual ~Line()	{}

		/**
		 * Construct a line from two points lying on the line.  If you
		 * want to construct a line from a position and a direction, use
		 * Line(p, p + d).
		 * Line is directed from p0 to p1.
		 */
		EMMA_EXPORT Line(const Fusion::Vec3f &p0, const Fusion::Vec3f &p1);

		/**
		 * Set the value given p0 and p1
		 */
		EMMA_EXPORT void		setValue(const Fusion::Vec3f &p0, const Fusion::Vec3f &p1);

		/**
		 * Find closest points between the two lines. Return false if they are 
		 * parallel, otherwise return true.
		 */
		EMMA_EXPORT bool		getClosestPoints(const Line  &line2,
												Fusion::Vec3f &ptOnThis,
												Fusion::Vec3f &ptOnLine2 ) const;

		/**
		 * Returns the closest point on the line to the given point.
		 */
		EMMA_EXPORT Fusion::Vec3f		getClosestPoint(const Fusion::Vec3f &point) const;


		/**
		 * Get position
		 */
		const Fusion::Vec3f &	getPosition() const	{ return pos; }
		/**
		 * Get direction 
		 */
		const Fusion::Vec3f &	getDirection() const	{ return dir; }

		/**
		 * Intersect the line with a box, point, line, and triangle.
		 */
		bool              intersect( const Box3f &box,
									 Fusion::Vec3f &enter, Fusion::Vec3f &exit ) const;
		/**
		 * Intersect the line with a box
		 */
		bool              intersect( float angle, const Box3f &box ) const;
		/**
		 * Intersect the line with a point
		 */
		bool              intersect( float angle, const Fusion::Vec3f &point ) const;
		/**
		 * Intersect the line with a line
		 */
		bool              intersect( float angle, const Fusion::Vec3f &v0, const Fusion::Vec3f &v1, Fusion::Vec3f &pt ) const;
		/**
		 * Intersect the line with a triangle.
		 */
		bool              intersect( const Fusion::Vec3f &v0, const Fusion::Vec3f &v1, const Fusion::Vec3f &v2,
									 Fusion::Vec3f &pt, Fusion::Vec3f &barycentric, bool &front ) const;

	private:
		// Parametric description:
		//  l(t) = pos + t * dir
		Fusion::Vec3f	pos;
		Fusion::Vec3f	dir;
	};

}
