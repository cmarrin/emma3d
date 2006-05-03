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
#include "FusionBasic.h"
#include "FusionOrderedArray.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaIRenderable.h"

#include "OgreSceneNode.h"

namespace Emma {

	/** RenderableGroup implements IRenderableGroup
	*/
	class RenderableGroup : public IRenderableGroup
	{
	public :
	
		RenderableGroup(Fusion::IObject*, RenderManager* r=NULL);
		virtual ~RenderableGroup();

		// These implement IBase
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		//End IBase
		
		// These implement IRenderableGroup
		virtual IRenderableGroup*		createRenderableGroup(IInstance*,Fusion::IObject*);
		virtual Fusion::ResultType		attach(IRenderable*);
		virtual Fusion::ResultType		detach(IRenderable* r);
		virtual Fusion::ResultType		beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType		reparentRenderableGroup(IRenderableGroup*);
		virtual Fusion::ResultType		removeRenderableGroup(IRenderableGroup*);
		virtual bool					localToWorld(const Fusion::Vec3f& localPos, Fusion::Vec3f& worldPos);
		virtual bool					worldToLocal(const Fusion::Vec3f& worldPos, Fusion::Vec3f& localPos);

		virtual bool					addChildRenderableGroup(IRenderableGroup*);

		virtual IRenderableGroup*		getParent()
			{ return myParent; }
		virtual void					setParent( IRenderableGroup*p )
			{ myParent = p; }
		
		virtual Fusion::IObject*		getObject()
			{ return myObject; }
		
		virtual bool					isRoot()
			{ return myIsRoot; }
		
		virtual void					setIsRoot(bool flag)
			{ myIsRoot = flag; }
		
		//End IRenderableGroup

		virtual Fusion::ResultType		processAssets(Ogre::SceneNode* parent);

		virtual Ogre::SceneNode*		getSceneNode() { return mySceneNode; }

		enum
		{
			NOTRACKING_MASK = 1<<0,
			TRACKING_MASK = 1<<1
		};

	protected:
		Fusion::IObject*				myObject;
		Ogre::SceneNode*				mySceneNode;
		bool							mybPickable;
		IRenderableGroup*				myParent;
		bool							myIsRoot;
	};

} // end namespace

