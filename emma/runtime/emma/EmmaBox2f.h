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
#include "FusionVec2f.h"
#include "EmmaMatrix.h"

namespace Emma {

	class Box2f {
	public:
		/**
		 * Default constructor - leaves box totally empty
		 */
		EMMA_EXPORT Box2f()					{ makeEmpty(); };

		/**
		 * Constructor given bounds 
		 */
		EMMA_EXPORT Box2f(float xmin, float ymin, float xmax, float ymax)
			{ min.setValue(xmin, ymin); max.setValue(xmax, ymax); }

		/**
		 * Constructor given minimum and maximum points 
		 */
		EMMA_EXPORT Box2f(const Fusion::Vec2f &_min, const Fusion::Vec2f &_max)
			{ min = _min; max = _max; }

		~Box2f()						{ }

		/**
		 * Returns the min and max points
		 */
		const Fusion::Vec2f &	getMin() const			{ return min; }
		const Fusion::Vec2f &	getMax() const			{ return max; }

		/**
		 * Returns the center of a box
		 */
		Fusion::Vec2f		getCenter() const;

		/**
		 * Extends Box2f (if necessary) to contain given 2D point
		 */
		EMMA_EXPORT void	extendBy(const Fusion::Vec2f &pt);

		/**
		 * Extends Box2f (if necessary) to contain given Box2f
		 */
		EMMA_EXPORT void	extendBy(const Box2f &r);

		/**
		 * Returns TRUE if intersection of given point and Box2f is not empty
		 */
		EMMA_EXPORT bool	intersect(const Fusion::Vec2f &pt) const;

		/**
		 * Returns TRUE if intersection of given Box2f and Box2f is not empty
		 */
		EMMA_EXPORT bool	intersect(const Box2f &bb) const;

		/**
		 * Common get and set functions
		 */
		void	setBounds(float xmin, float ymin, float xmax, float ymax)
			{ min.setValue(xmin, ymin); max.setValue(xmax, ymax); }

		void	setBounds(const Fusion::Vec2f &_min, const Fusion::Vec2f &_max)
			{ min = _min; max = _max; }

		void	getBounds(float &xmin, float &ymin,
						  float &xmax, float &ymax) const
			{ min.getValue(xmin, ymin); max.getValue(xmax, ymax); }

		void	getBounds(Fusion::Vec2f &_min, Fusion::Vec2f &_max) const
			{ _min = min; _max = max; }

		/**
		 * Returns the closest point on the box to the given point.
		 * (Returns the point on the center of the X side if passed the
		 * center.)
		 */
		Fusion::Vec2f	getClosestPoint(const Fusion::Vec2f &point);
    
		/**
		 * Returns origin (minimum point) of box
		 */
		void	getOrigin(float &originX, float &originY) const
			{ originX = min[0]; originY = min[1]; }

		/**
		 * Returns size of box
		 */
		void	getSize(float &sizeX, float &sizeY) const
			{ sizeX = max[0] - min[0]; sizeY = max[1] - min[1]; }

		/**
		 * Returns aspect ratio (ratio of width to height) of box
		 */
		float	getAspectRatio() const
			{ return (max[0] - min[0]) / (max[1] - min[1]); }

		/**
		 * Sets rect to contain nothing
		 */
		EMMA_EXPORT void	makeEmpty();

		/**
		 * Checks if the box is empty (degenerate)
		 * note that this relies on boxes being completely degenerate if
		 * they are degenerate at all.  All member functions preserve this
		 * invariant.
		 */
		bool	isEmpty() const		{ return max[0] < min[0]; }

		/**
		 * Checks if the box has area; i.e., both dimensions have positive size
		 */
		bool	hasArea() const
			{ return (max[0] > min[0] && max[1] > min[1]); }

		/**
		 * Equality comparisons
		 */
		friend int          operator ==(const Box2f &b1, const Box2f &b2)
			{ return ( (b1.min == b2.min) && (b1.max == b2.max ) ); }
		friend int          operator !=(const Box2f &b1, const Box2f &b2)
			{ return !(b1 == b2); }

	private:
		// Minimum and maximum points
		Fusion::Vec2f	min, max;
	};
	
}
