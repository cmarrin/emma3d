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

#include "EmmaMatrix.h"
#include "EmmaViewVolume.h"
	
namespace Emma {

	class Line;
	class Fusion::Vec3f;
	class Fusion::Vec2f;
	
	class Projector
	{
	public:
		/**
		 * Apply the projector using the given point, returning the
		 * point in three dimensions that it projects to.
		 * The point should be normalized from 0-1, with (0,0) at
		 * the lower-left.
		 */
		EMMA_EXPORT virtual Fusion::Vec3f	    project(const Fusion::Vec2f &point) = 0;

		/**
		 * Set the view volume to use for the projection.
		 * This is typically gotten from getViewVolume.
		 */
		EMMA_EXPORT virtual void	    setViewVolume(const ViewVolume &vol);

		/**
		 * Get the view volume
		 */
		EMMA_EXPORT const ViewVolume &    getViewVolume() const	    { return viewVol; }
    
		/**
		 * Set the transform space to work in. This matrix should transform
		 * working space coords into world space.
		 * The default matrix is identity, meaning that the default working
		 * space is world space.
		 */
		EMMA_EXPORT virtual void	    setWorkingSpace(const Matrix &space);

		/**
		 * Get the transform space to work in. This matrix should transform
		 * working space coords into world space.
		 * The default matrix is identity, meaning that the default working
		 * space is world space.
		 */
		EMMA_EXPORT const Matrix &	    getWorkingSpace() const
			{ return workingToWorld ; }

	protected:
		// Default constructor.
		// The default view volume is undefined.
		// The default working space is identity (world space).
		Projector();
		~Projector(){};

		// Given this mouse point, return the line it projects to
		// in working space.
		Line	getWorkingLine(const Fusion::Vec2f &point) const;
  
		ViewVolume	    viewVol;
		Matrix		    worldToWorking;
		Matrix		    workingToWorld;
	};

};
