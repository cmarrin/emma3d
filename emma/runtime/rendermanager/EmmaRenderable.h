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
#pragma once

#include "Emma.h"
#include "FusionBasic.h"
#include "FusionOrderedArray.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "FusionString.h"

#include "OgreUserDefinedObject.h"
#include "OgreSimpleRenderable.h"

namespace Emma {

	/** RenderObject implements IRenderObject
	*/
	class Renderable : public IRenderable, public Ogre::UserDefinedObject
	{
	public :
	
		Renderable(Fusion::IObject*, RenderableType,IRenderable*);
		virtual ~Renderable();

		// These implement IRenderable
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value) { return Fusion::NOT_IMPLEMENTED; }
		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value) { return Fusion::NOT_IMPLEMENTED; }
		virtual Fusion::ResultType	processAssets(RenderManager*) { return Fusion::NOT_IMPLEMENTED; }
		virtual void*				getMovableObject(){ return myMovableObject; }
		virtual void				setMovableObject(void*m) { assert(m); myMovableObject = static_cast<Ogre::MovableObject*>(m); }
		virtual Fusion::String	getMaterialName() { return Fusion::String(); }
		virtual void				setMaterialName(const Fusion::String&) { };
		virtual void				setToResourceGroupMaterialName() { };
		virtual void				setParent(IRenderableGroup* g)			{ myParent = g; }
		virtual IRenderableGroup*	getParent()								{ return myParent; }

		// meshinlines would return their top-level material name, if they have one
		virtual Fusion::String	getOverallMaterialName() { return Fusion::String(); }
		virtual void		cleanup() { }
		virtual uint8_t*	lockBuffer() { return NULL; }
		virtual void		unlockBuffer() { }
		//End IRenderable

		Fusion::ResultType			setUserObject();

		// required by Ogre::UserDefinedObject
		virtual long 		getTypeID (void) const { return 0; }
		virtual const Ogre::String & 	getTypeName (void) const { return myOgreTypeName; }

		Fusion::IObject*			getIObject() { return myObject; }
		Emma::Node*					getNode()	{ return myNode; }
		RenderableType				getType()	 { return myType; }

	protected:
		Fusion::ResultType			_loadAssetURLs(Fusion::Value& val);
		Fusion::ResultType			_setCustomParameters(Fusion::Value& val);
		Fusion::ResultType			_setPathAndExtractFilename(Fusion::String& url);

		Fusion::IObject*			myObject;
		Emma::Node*					myNode;				// set if myObject is a Node
		Ogre::MovableObject*		myMovableObject;
		RenderableType				myType;
		IRenderable*				myParentRenderable;
		Ogre::String				myOgreTypeName;
		IRenderableGroup*			myParent;
	};

} // end namespace