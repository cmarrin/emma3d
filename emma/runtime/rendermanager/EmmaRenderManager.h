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
#include "FusionObject.h"
#include "EmmaIRenderable.h"
#include "FusionBasic.h"
#include "EmmaExtension.h"
#include "EmmaEventHandler.h"
#include "EmmaEvent.h"
#include "EmmaIRenderManager.h"


namespace Emma {

	class OgreApplication;
	class OgreInstance;

	/** RenderManager implements IRenderManager
	*/
	class RenderManager : public Fusion::Object, public IRenderManager, public Extension, public EventHandler
	{
	protected:
		virtual ~RenderManager();

	public :
		RenderManager();

		DECLARE_CLASS(RenderManager, Object);

		// These implement IObject
		virtual Fusion::ResultType			initialize();
		virtual Fusion::ResultType			finalize();
		//End IObject
		
		// These implement IRenderManager
		virtual IScene*						createRootScene(IInstance*,IWindow*);

		virtual Fusion::ResultType			processEvent(IInstance*,const Event&);

		virtual Fusion::ResultType			setProperty(const Fusion::Id&, const Fusion::Value&);

		/** This method calls renderOneFrame in Ogre
		*/
		virtual Fusion::ResultType			render(IInstance*);

		virtual IRenderableGroup*	getRootRenderableGroup();

		virtual IRenderable*		createRenderable(IInstance*, Fusion::IObject*, RenderableType, IRenderable*b=NULL);

		virtual IScene*				createRenderToTexture(IInstance*, Fusion::IObject*,IRenderableGroup*,Fusion::String&);

		virtual	void				setResourceGroupActive();

		virtual Fusion::String			getResourceGroupName();

		virtual void				saveScreenshotToFile(Fusion::String name);

		virtual void				setLatestResourcePath(const Fusion::String&s) { myLatestResourcePath = s; }

		virtual const Fusion::String&	getLatestResourcePath() { return myLatestResourcePath; }

		virtual void*				getMeshInfo(Fusion::String);
		//End IRenderManager

		// this implements EventHandler
		virtual bool		handleEvent(const Event& event);
		// end EventHandler

		OgreApplication*			getOgreApp() { assert(NULL!=myOgreApp); return myOgreApp; }
		OgreInstance*				getOgreInstance();

		// makes sure only one-thread is using the render manager at any given instant
		virtual void				lock();
		virtual void				unlock();

		void						setPickable(bool v) { mybPickable=v; }

		virtual RendererType			getRendererType() const;

	private:

		virtual bool				_handleMouseEvent(const Event& event);

		static OgreApplication*		myOgreApp;

		IRenderableGroup*			myRootRenderableGroup;

		bool						mybPickable;
		bool						myMouseButtonDown;

		Fusion::Vector<Fusion::IObject*>			myLastHitNodes;
		Fusion::Vector<Fusion::IObject*>			myCurrentHitNodes;

		Fusion::String					myLatestResourcePath;
	};

} // end namespace

