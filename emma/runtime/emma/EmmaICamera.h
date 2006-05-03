/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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
#pragma once

#include "Emma.h"

namespace Emma {

	/**
	 * Abstract interface to the RenderManager for Camera operations
	 */
    class ICamera
	{
	public :
	    
		/**
		 * Set the position of the eye point
		 */
		virtual void setPosition( const Fusion::Vec3f & ) = 0;
		/**
		 * Get the position of the eye point
		 */
		virtual Fusion::Vec3f getPosition() = 0;
		/**
		 * Moves the camera's position by the vector offset provided along world axes
		 */
		virtual void move( const Fusion::Vec3f & ) = 0;
		/**
		 * Moves the camera's position by the vector offset provided along it's
		 * own axes (relative to orientation).  
		 */
		virtual void moveRelative( const Fusion::Vec3f & ) = 0;
		/**
		 * Sets the camera's direction (lookAt) vector. 
		 */
		virtual void setDirection( const Fusion::Vec3f & ) = 0;
		/**
		 * Gets the camera's direction (lookAt) vector.
		 */
		virtual Fusion::Vec3f getDirection() = 0;
		/**
		 * Gets the camera's up vector.
		 */
		virtual Fusion::Vec3f getUp() = 0;
		/**
		 * Gets the camera's right vector.
		 */
		virtual Fusion::Vec3f getRight() = 0;
		/**
		 * Points the camera at a location in world space
		 */
		virtual void lookAt( const Fusion::Vec3f& ) = 0;
		/**
		 * Rotates the camera around an arbitrary axis (relative to its current 
		 * orientation)
		 */
		virtual void rotate( const Fusion::Rotation &) = 0;
		/**
		 * Sets the camera's orientation. 
		 */
		virtual void setOrientation( const Fusion::Rotation &) = 0;
		/**
		 * Gets the camera's orientation. 
		 */
		virtual Fusion::Rotation getOrientation() = 0;
		/**
		 * Sets the camera's near limit
		 */
		virtual void setNearLimit( float ) = 0;
		/**
		 * Gets the camera's near limit
		 */
		virtual float getNearLimit() = 0;
		/**
		 * Sets the camera's visibility (far) limit
		 */
		virtual void setVisibilityLimit( float ) = 0;
		/**
		 * Gets the camera's visibility (far) limit
		 */
		virtual float getVisibilityLimit() = 0;
		/**
		 * Sets the camera's aspect ratio.  An aspect ratio of 0.0f 
		 * tells the camera to use the window size as the aspect ratio.
		 */
		virtual void setAspectRatio( float ) = 0;
		/**
		 * Gets the camera's aspect ratio.  Note this will return the 
		 * current correct aspect ratio, even if set by the window's aspect
		 * ratio!  
		 * This is an important distinction:  calling setAspectRatio(getAspectRatio())
		 * will have no apparent effect, until you resize the window;  It fixes
		 * the aspect ratio at the current window's aspect ratio.  Call setAspectRatio(0.0)
		 * to have the camera's aspect ratio follow the window's.
		 */
		virtual float getAspectRatio() = 0;
		/**
		 * Sets the camera's field of view in the y-dimention
		 */
		virtual void setFieldOfView( float ) = 0;
		/**
		 * Gets the camera's field of view in the y-dimention
		 */
		virtual float getFieldOfView() = 0;
		/**
		 * Set the camera's projection type:  currently only ORTHO or
		 * PERSPECTIVE
		 */
		virtual void setProjectionType( const Fusion::String &) = 0;
		/**
		 * Get the camera's projection type
		 */
		virtual Fusion::String getProjectionType() = 0;

		/**
		 * Set the camera's parameters to match the given Viewpoint object
		 * Returns OK if it had any effect, NO_CHANGE otherwise
		 */
		virtual Fusion::ResultType	setViewpoint( const Fusion::IObject * ) = 0;

		/**
		 * Bind the camera to the given Viewpoint object.  This does not
		 * maintain any sort of binding stack.  It simply makes sure that the
		 * given Viewpoint's motion is reflected by this Camera.
		 * Returns OK if viewpoint is bound, NO_CHANGE if the implementation
		 * "saves" the passed viewpoint for return by getBoundViewpoint(), but
		 * does not have a renderable effect, FAILED otherwise.
		 */
		virtual Fusion::ResultType	bindToViewpoint( Fusion::IObject * ) = 0;
		
		/**
		 * Returns the currently bound viewpoint object, or NULL if no
		 * Viewpoint is bound
		 */
		virtual Fusion::IObject* getBoundViewpoint() = 0;

		/**
		 * Get a SFMatrix3D representing the Camera's projection matrix to transform between
		 * world coordinates and normalized device coordinates.
		 */
		virtual void	getProjectionMatrix(Matrix& mat) const=0;

		/**
		 * Get a SFMatrix3D representing the Camera's view matrix which transforms
		 * the camera position and orientation.
		 */
		virtual void	getViewMatrix(Matrix& mat) const=0;
	};

} // end namespace
