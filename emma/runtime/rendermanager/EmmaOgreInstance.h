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

#include "EmmaIScene.h"	
#include "EmmaOgreApplication.h"
#include "EmmaThread.h"
#include "EmmaEvent.h"
#include "EmmaRenderableOgreCamera.h"	

#include <OgreRenderTargetListener.h>

namespace Emma {

	class EmmaRenderTargetListener : public Ogre::RenderTargetListener
	{
		//Called just before a RenderTarget is about to be rendered into.
		virtual void 	preRenderTargetUpdate (const Ogre::RenderTargetEvent &evt)
		{
		}

		//Called just after a RenderTarget has been rendered to.
		virtual void 	postRenderTargetUpdate (const Ogre::RenderTargetEvent &evt)
		{
		}

		virtual void 	preViewportUpdate (const Ogre::RenderTargetViewportEvent &evt)
		{
		}

		virtual void 	postViewportUpdate (const Ogre::RenderTargetViewportEvent &evt)
		{
		}
	};

	class RenderableOgreCamera;

	/** Base class which manages the Ogre Instance that correspond to this Emma Instance.
	*/
	class OgreInstance : public IScene
	{
	public:
		/// Standard constructor
		OgreInstance(Ogre::Root*, IInstance*,IWindow*);
		/// Standard destructor
		virtual	~OgreInstance();

		virtual Fusion::ResultType 			initialize(OgreApplication* app);
		virtual Fusion::ResultType 			finalize();

		// render one frame in ogre
		//ResultType				renderOneFrame();

		Ogre::SceneManager*			getSceneManager() const { assert(mySceneManager); return mySceneManager; }

		Fusion::ResultType 			preRender();
		void						postRender();

		virtual void				createViewport(RenderableOgreCamera *c);

		const Ogre::String&			getOgreResourceGroupName() { return myOgreResourceGroupName; }

		//static Mutex&				getMutex() { return myMutex; }

		void						windowMovedOrResized(const Event&);

		virtual void				saveScreenshotToFile(Fusion::String name);

		Ogre::RaySceneQueryResult&	executeRaySceneQuery(Ogre::Real, Ogre::Real);

		void						addSimpleRenderable(Ogre::SimpleRenderable* r) { mySimpleRenderables.append(r); }
		void						removeSimpleRenderable(Ogre::SimpleRenderable* r) { mySimpleRenderables.removeItem(r); }

		Ogre::RenderWindow*			getOgreWindow() { return myWindow; }

		Ogre::RenderWindow*			getOgreRenderWindow() { return myWindow; }

		// IScene implementation
		virtual Fusion::ResultType	setProperty(const Fusion::Id&, const Fusion::Value&);
		virtual ICamera *			createCamera( Fusion::IObject *obj );
		virtual ICamera *			getCamera() { return myCamera; }
		virtual Fusion::IObject *	getCameraObject() { return (NULL==myCamera)?NULL:myCamera->getIObject(); }
		// IScene implementation

	protected:
		
		Fusion::ResultType 			_createWindow();
		Fusion::ResultType 			_createFrameListener();
		Fusion::ResultType 			_destroyScene();
		Fusion::ResultType			_setWorldGeometry(Ogre::String&);

		RenderableOgreCamera*	   	myCamera;

		Ogre::SceneManager*			mySceneManager;
		Ogre::RenderWindow*			myWindow;
		EmmaRenderTargetListener	myRenderTargetListener;

		Ogre::String				myFileName;

		IWindow*					myIWindow;

		IInstance*					myIInstance;
		Ogre::Root*					myRoot;

		// holds the name of the resource group name for this instance
		Ogre::String				myOgreResourceGroupName;

		Ogre::MaterialPtr			myVertexColorMaterial;

		Fusion::Color3f				myAmbientColor;
		Fusion::Color3f				myBackgroundColor;

		Fusion::Vector<Ogre::SimpleRenderable*>		mySimpleRenderables;

		Ogre::RaySceneQuery*		myRaySceneQuery;
		Ogre::RaySceneQueryResult	myRaySceneQueryResult;
		OgreApplication*			myOgreApp;

		Ogre::SceneType				mySceneType;

		Ogre::String				myWorldGeometryUrl;
	};
}
