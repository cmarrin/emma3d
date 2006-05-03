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

#include "EmmaICamera.h"
#include "EmmaCameraHelper.h"
#include "EmmaRenderableOgre.h"
	
namespace Emma {

	class OgreInstance;

	/** RenderableOgre extends Renderable
		specializes for handling Ogre assets
	*/
	class RenderableOgreCamera : public RenderableOgre, public ICamera
	{
	public:
	
		RenderableOgreCamera(Fusion::IObject*, RenderableType, IRenderable*);
		virtual ~RenderableOgreCamera();

		virtual Fusion::ResultType processAssets(RenderManager*);

		// These implement IRenderable
		virtual Fusion::ResultType beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual void		setMovableObject(void*m) 
		{ 
			assert(m); 
			myMovableObject = static_cast<Ogre::MovableObject*>(m); 
			myOgreCamera = static_cast<Ogre::Camera*>(m);
		}

		//End IRenderable

		// ICamera implementation

		virtual void setPosition( const Fusion::Vec3f & );
		virtual Fusion::Vec3f getPosition();
		virtual void move( const Fusion::Vec3f & );
		virtual void moveRelative( const Fusion::Vec3f & );
		virtual void setDirection( const Fusion::Vec3f & );
		virtual Fusion::Vec3f getDirection();
		virtual Fusion::Vec3f getUp();
		virtual Fusion::Vec3f getRight();
		virtual void lookAt( const Fusion::Vec3f& );
		virtual void rotate( const Fusion::Rotation &);
		virtual void setOrientation( const Fusion::Rotation &);
		virtual Fusion::Rotation getOrientation();
		virtual void setNearLimit( float );
		virtual float getNearLimit();
		virtual void setVisibilityLimit( float );
		virtual float getVisibilityLimit();
		virtual void setAspectRatio( float );
		virtual float getAspectRatio();
		virtual void setFieldOfView( float );
		virtual float getFieldOfView();
		virtual void setProjectionType( const Fusion::String &);
		virtual Fusion::String getProjectionType();	
		virtual Fusion::ResultType setViewpoint( const Fusion::IObject *vp )
			{ return myHelper.setViewpointHelper( this, vp ); }
		virtual Fusion::ResultType bindToViewpoint( Fusion::IObject *vp )
			{ 
				// Don't worry if setViewpoint has any effect (hence the (void))
				(void)myHelper.bindToViewpointHelper( this, vp ); 
				// Return OK here because this Camera *does* actually have a
				// renderable effect on Viewpoint binding.
				return Fusion::OK;
			}
		virtual Fusion::IObject * getBoundViewpoint()
			{ return myHelper.getBoundViewpointHelper(); }
		virtual void getProjectionMatrix(Matrix& mat) const;
		virtual void getViewMatrix(Matrix& mat) const;
		
		// End ICamera

		Ogre::Camera*		getOgreCamera() { return myOgreCamera; }

		/**
		 * Remember the aspect ratio of the window...which is used if setAspectRatio(0.0f) is called.
		 * Will have the side effect of actually setting the aspect ratio if the current aspect
		 * ratio is 0.0f, unless called with 0.0f.
		 */
		void setWindowAspectRatio( float a );

		/**
		 * Which OgreInstance are we viewing with this camera? 
		 */
		void setOgreInstance( OgreInstance *o );
		
	private:
		Ogre::Camera*		myOgreCamera;
		OgreInstance*		myOgreInstance;
		CameraHelper		myHelper;
		float				myWindowAspectRatio;
		float				myAspectRatio;
	};

} // end namespace
