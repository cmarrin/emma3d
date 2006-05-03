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
#include "EmmaNodeCore.h"
#include "EmmaChildNode.h"
#include "EmmaIRenderable.h"
#include "EmmaIScene.h"

#include "FusionOrderedArray.h"
#include "FusionString.h"	
	
namespace Emma {

	#ifdef CDK
	/// The Camera node is an "uninstantiable" node that lives in the
	/// Environment node.  Typically, content developers do not deal with the
	/// Camera node directly, unless they are writing a Viewer.
	/// 
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Camera {
	///     eventOut SFBoolean changeTime
    /// }
	/// @endcode
	///
	/// @param changeTime triggers when camera changes
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// 
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// The Camera node is an "uninstantiable" node that lives in the
	/// Environment node.  Typically, content developers do not deal with the
	/// Camera node directly, unless they are writing a Viewer.
	/// @remarks Base class Node
	/// @author Rick Pasetto @date 10/7/2005
	#endif // SDK

	class Camera : public Node
	{
	public:
		Camera();
		virtual ~Camera();

		DECLARE_CLASS(Camera, ChildNode);
		
		virtual Fusion::ResultType	initialize();

		virtual void				eventsProcessed();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		//
		// Functions exposed through Lua
		//
		
		/**
		 * Set the position of the eye point
		 */
		EMMA_EXPORT void setPosition( const Fusion::Vec3f & );
		/**
		 * Get the position of the eye point
		 */
		EMMA_EXPORT Fusion::Vec3f getPosition();
		/**
		 * Moves the camera's position by the vector offset provided along world axes
		 */
		EMMA_EXPORT void move( const Fusion::Vec3f & );
		/**
		 * Moves the camera's position by the vector offset provided along it's
		 * own axes (relative to orientation).  
		 */
		EMMA_EXPORT void moveRelative( const Fusion::Vec3f & );
		/**
		 * Sets the camera's direction (lookAt) vector. 
		 */
		EMMA_EXPORT void setDirection( const Fusion::Vec3f & );
		/**
		 * Gets the camera's direction (lookAt) vector.
		 */
		EMMA_EXPORT Fusion::Vec3f getDirection();
		/**
		 * Gets the camera's up vector.
		 */
		EMMA_EXPORT Fusion::Vec3f getUp();
		/**
		 * Gets the camera's right vector.
		 */
		EMMA_EXPORT Fusion::Vec3f getRight();
		/**
		 * Points the camera at a location in world space
		 */
		EMMA_EXPORT void lookAt( const Fusion::Vec3f& );
		/**
		 * Rotates the camera around an arbitrary axis (relative to its current 
		 * orientation)
		 */
		EMMA_EXPORT void rotate( const Fusion::Rotation &);
		/**
		 * Sets the camera's orientation. 
		 */
		EMMA_EXPORT void setOrientation( const Fusion::Rotation &);
		/**
		 * Gets the camera's orientation. 
		 */
		EMMA_EXPORT Fusion::Rotation getOrientation();
		/**
		 * Sets the camera's near limit
		 */
		EMMA_EXPORT void setNearLimit( float );
		/**
		 * Gets the camera's near limit
		 */
		EMMA_EXPORT float getNearLimit();
		/**
		 * Sets the camera's visibility (far) limit
		 */
		EMMA_EXPORT void setVisibilityLimit( float );
		/**
		 * Gets the camera's visibility (far) limit
		 */
		EMMA_EXPORT float getVisibilityLimit();
		/**
		 * Sets the camera's aspect ratio.  An aspect ratio of 0.0 
		 * tells the camera to use the window's aspect ratio.
		 */
		EMMA_EXPORT void setAspectRatio( float );
		/**
		 * Gets the camera's aspect ratio.  Note this will return the 
		 * current correct aspect ratio, even if set by the window's aspect
		 * ratio!  
		 * This is an important distinction:  calling setAspectRatio(getAspectRatio())
		 * will have no apparent effect, until you resize the window;  It fixes
		 * the aspect ratio at the current window's aspect ratio.  Call setAspectRatio(0.0)
		 * to have the camera's aspect ratio follow the window's.
		 */
		EMMA_EXPORT float getAspectRatio();
		/**
		 * Sets the camera's field of view in the y-dimension
		 */
		EMMA_EXPORT void setFieldOfView( float );
		/**
		 * Gets the camera's field of view in the y-dimension
		 */
		EMMA_EXPORT float getFieldOfView();
		/**
		 * Set the camera's projection type:  currently only ORTHO or
		 * PERSPECTIVE
		 */
		EMMA_EXPORT void setProjectionType( const Fusion::String &);
		/**
		 * Get the camera's projection type
		 */
		EMMA_EXPORT Fusion::String getProjectionType();	

		/**
		 * Set the camera's parameters to match the given Viewpoint object
		 */
		EMMA_EXPORT Fusion::ResultType	setViewpoint( const Fusion::IObject * );

		/**
		 * Bind the camera to the given Viewpoint object.  This does not
		 * maintain any sort of binding stack.  It simply makes sure that the
		 * given Viewpoint's motion is reflected by this Camera.
		 */
		EMMA_EXPORT Fusion::ResultType	bindToViewpoint( Fusion::IObject * );
		
		/**
		 * Get a SFMatrix3D representing the Camera's projection matrix to transform between
		 * world coordinates and normalized device coordinates.
		 */
		EMMA_EXPORT Matrix		getProjectionMatrix() const;
		EMMA_EXPORT IObject*	getProjectionMatrixField()  const;

		/**
		 * Get a SFMatrix3D representing the Camera's view matrix which transforms
		 * the camera position and orientation.
		 */
		EMMA_EXPORT Matrix      getViewMatrix() const;
		EMMA_EXPORT IObject*	getViewMatrixField()  const;

		/// Convert the passed world coordinate point to normalized device coordinates and return the result
		EMMA_EXPORT Fusion::Vec3f		worldToNDC(const Fusion::Vec3f& worldPos) const;

		/// Convert the passed normalized device coordinate point to world coordinates and return the result
		EMMA_EXPORT Fusion::Vec3f		ndcToWorld(const Fusion::Vec3f& ndcPos) const;

		/// Convert the passed normalized device coordinate point to screen coordinates and return the result
		EMMA_EXPORT Fusion::Vec3f		ndcToScreen(const Fusion::Vec3f& ndcPos) const;

		/// Convert the passed screen coordinate point to normalized device coordinates and return the result
		EMMA_EXPORT Fusion::Vec3f		screenToNDC(const Fusion::Vec3f& screenPos) const;

		/// Convert the passed world coordinate point to screen coordinates and return the result
		EMMA_EXPORT Fusion::Vec3f		worldToScreen(const Fusion::Vec3f& worldPos) const;

		/// Convert the passed screen coordinate point to world coordinates and return the result
		EMMA_EXPORT Fusion::Vec3f		screenToWorld(const Fusion::Vec3f& screenPos) const;

		// Set the IScene which this camera renders
		// HACK ALERT!	This weird code is the only way I can think of to tell the 
		// Camera about the IScene that it is supposed to render.  This function needs 
		// to be called from other modules that don't include EmmaCamera.h.  There 
		// really should be a better way!
		EMMA_EXPORT void setIScene(void *s);
		
		ICamera *		getRenderableCamera() { return myRenderableCamera; }
		
	protected:
		ICamera*		myRenderableCamera;
		IScene *		myScene;
								   
		/**
		 * Trigger notification of changeTime iff freezeNotifications is false
		 */
		void	_trigger();

		friend class Viewpoint;
		//only a Viewpoint can unbind itself when it goes away
		void	unbindViewpointIfBound( const Fusion::IObject * );

	private:
		bool myFreezeNotifications;
	};

} // end namespace

