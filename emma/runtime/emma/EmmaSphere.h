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
#include <FusionVec3f.h>

namespace Emma {

	class Box3f;
	class Line;
	
	/**
	 * Represents a sphere in 3D space.
	 */
	class Sphere {
	public:
		Sphere()	{}

		/**
		 * Construct a sphere given center and radius
		 */
		EMMA_EXPORT Sphere(const Fusion::Vec3f &c, float r);

		/**
		 * Change the center and radius
		 */
		EMMA_EXPORT void 	setValue(const Fusion::Vec3f &c, float r);

		/**
		 * Set just the center or radius
		 */
		EMMA_EXPORT void	setCenter(const Fusion::Vec3f &c);
		EMMA_EXPORT void	setRadius(float r);

		/**
		 * Return the center and radius
		 */
		EMMA_EXPORT const Fusion::Vec3f & 	getCenter() const		{ return center; }
		EMMA_EXPORT float		getRadius() const		{ return radius; }

		/**
		 * Return a sphere containing a given box
		 */
		EMMA_EXPORT void	circumscribe(const Box3f &box);

		/**
		 * Intersect line and sphere, returning TRUE if there is an
		 * intersection
		 */
		EMMA_EXPORT bool	intersect(const Line &l, Fusion::Vec3f &intersection) const;
		EMMA_EXPORT bool	intersect(const Line &l, Fusion::Vec3f &enter, Fusion::Vec3f &exit) const;

	private:
		Fusion::Vec3f	center;
		float	radius;
	};

};
