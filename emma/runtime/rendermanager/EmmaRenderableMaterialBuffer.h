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
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaRenderableMaterial.h"

#include "OgreTextureManager.h"
#include "OgreSimpleRenderable.h"
#include <OgreHardwarePixelBuffer.h>

namespace Emma {

	/** 
	*/
	class RenderableMaterialBuffer : public Ogre::ManualResourceLoader, public RenderableMaterial
	{
	public :

		RenderableMaterialBuffer(Fusion::IObject*, RenderableType,IRenderable*);
		virtual ~RenderableMaterialBuffer();

		// this implements Ogre::ManualResourceLoader
		virtual void loadResource(Ogre::Resource* resource);
		// end

		// These implement IObject
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		//End IObject

		// These implement IRenderable
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	processAssets(RenderManager*);
		virtual void*		getMovableObject(){ return myMaterial.getPointer(); }
		virtual Fusion::String	getMaterialName() { return Fusion::String( myName.c_str() ); }
		virtual void		cleanup();
		virtual uint8_t*	lockBuffer();
		virtual void		unlockBuffer();
		//End IRenderable

	protected:
		Ogre::String				myName;

	private:
		// These hold the pointers to the Ogre structures corresponding to this
		Ogre::TexturePtr			myTexture;
		Ogre::HardwarePixelBufferSharedPtr myPixelBuffer;
		Ogre::MaterialPtr			myMaterial;
		Ogre::Technique*			myTechnique;
		Ogre::Pass*					myPass;
		Fusion::Vector<Ogre::TextureUnitState*>		myVecTextureUnitState;
		Ogre::uint8*				myPixelboxData;
	};

} // end namespace