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

	class IRenderManager
	{
	public :
		/** This creates the root scene given an IInstance and an IWindow in
		 * which to render.  Returns new IScene or NULL on failure.
		*/
		virtual IScene *				createRootScene(IInstance*,IWindow*)=0;

		/** this is used to pass system events to the render manager
		*/
		virtual Fusion::ResultType		processEvent(IInstance*,const Event&)=0;

		/** this sets a global property on the render manager
		*/
		virtual Fusion::ResultType		setProperty(const Fusion::Id&, const Fusion::Value&)=0;

		/** this renders one frame by calling ogre
		*/
		virtual Fusion::ResultType		render(IInstance*)=0;
		
		/** each scene has a root renderablegroup that corresponds to a
		 * scene node
		 * all other scene nodes are inserted under this node
		*/
		virtual IRenderableGroup*		getRootRenderableGroup()=0;

		/** This creates a renderable object for each Emma object that needs 
			 to be rendered in Ogre.
			This method asks the IObject interface about the properties
			of the Emma object and creates a corresponding Emma Renderable object.
			If this object directly correponds to an Ogre mesh, it loads the mesh.
		*/
		virtual IRenderable*			createRenderable(IInstance*,Fusion::IObject*,RenderableType, IRenderable*p=NULL)=0;

		/** This creates a new render target which is a render to texture
		*	return value is the index of the ogre instance scene surface object
		*   note that each render manager can have multiple ogre instance scene surface objects.
		*/
		virtual IScene*					createRenderToTexture(IInstance*, Fusion::IObject*, IRenderableGroup*, Fusion::String& )=0;
		
		/** set the current resource group name to the resource group of this render manager
		*/
		virtual	void					setResourceGroupActive()=0;

		/** each render manager creates its own resource group name
		*/
		virtual Fusion::String		getResourceGroupName()=0;

		/** saves a screenshot of the current scene to a file
		*/
		virtual void					saveScreenshotToFile(Fusion::String name)=0;

		/** makes sure only one-thread is using the render manager at any given instant
		*/
		virtual void					lock()=0;

		/** releases the lock. when 
		*/
		virtual void					unlock()=0;

		/** register a string value to remember later
		*/
		virtual void					setLatestResourcePath(const Fusion::String&)=0;
		
		/** get the latest registered string value
		*/
		virtual const Fusion::String&	getLatestResourcePath()=0;

		/** load the passed mesh file and return the pointer to the mesh structure 
		*/
		virtual void*					getMeshInfo(Fusion::String)=0;

		/// Return the RendererType
		virtual RendererType			getRendererType() const=0;
	};

} // end namespace
