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

#include "EmmaRenderableMaterialBuffer.h"
#include "EmmaRenderManager.h"
#include "EmmaIInstance.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreStringConverter.h"
#include <OgreMaterialManager.h> 

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableMaterialBuffer::RenderableMaterialBuffer(IObject* i,RenderableType t, IRenderable* p) : 
RenderableMaterial(i,t,p),
myTechnique(NULL),
myPass(NULL),
myPixelboxData(NULL)
{
}

RenderableMaterialBuffer::~RenderableMaterialBuffer()
{
	cleanup();
}

void RenderableMaterialBuffer::cleanup()
{
	if ( myPass )
	{
		myPass->removeAllTextureUnitStates();
	}
	myVecTextureUnitState.clear();

	Ogre::MaterialManager::getSingleton().remove(myName);
	Ogre::TextureManager::getSingleton().remove(myName);
}

ResultType
RenderableMaterialBuffer::initialize()
{
	return OK;
}

ResultType RenderableMaterialBuffer::finalize()
{
	delete this;
	return OK;
}

ResultType RenderableMaterialBuffer::beginFieldFiring(const char* property, const Value& value)
{
	return OK;
}

ResultType RenderableMaterialBuffer::processAssets(RenderManager*) 
{
	if ( myName.empty() )
	{
		// create the material name for this material object
		myName = Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this));
	}

	if ( myMaterial.isNull() )
	{
		myMaterial = Ogre::MaterialManager::getSingleton().create(myName,Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		myTechnique = myMaterial->getTechnique(0);

		myPass = myTechnique->getPass(0);
	}

	int32_t width  = -1;
	int32_t height = -1;
	Value val;
	if ( OK == myObject->getProperty("bufferWidth", val) )
	{
		width = val.getInt32();
	}
	// make sure mySetWidth is power of 2.
	if ( ((int)width & ((int)width - 1)) != 0 )
	{
		int i=1;
		while ( i < width )
		{
			i *=2;
		}
		width = i;
	}


	if ( OK == myObject->getProperty("bufferHeight", val) )
	{
		height = val.getInt32();
	}

	// get the values of the Material's fields

	Ogre::TextureUnitState* textureUnitState = NULL;

	try
	{

		assert(myTexture.isNull());
		assert(myPixelBuffer.isNull());

		// Create dynamic texture
		myTexture = Ogre::TextureManager::getSingleton().createManual(
			myName,
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, 
			Ogre::TEX_TYPE_2D, 
			width, 
			height, 
			0, 
			Ogre::PF_A8R8G8B8, 
			//Ogre::TU_DYNAMIC,
			//Ogre::TU_DYNAMIC_WRITE_ONLY,
			Ogre::TU_STATIC_WRITE_ONLY,
			this); 

		assert(!myTexture.isNull());

		myPixelBuffer = myTexture->getBuffer(0, 0);

		assert(!myPixelBuffer.isNull());

		textureUnitState = myPass->createTextureUnitState( myName );

		textureUnitState->setColourOperation(Ogre::LBO_ALPHA_BLEND);

		myPass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
		myPass->setDepthWriteEnabled(false);

	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Material texture unit state could not be created: %hs", e.getFullDescription().c_str() );
		return FAILED;
	}

	if ( textureUnitState )
	{
		myVecTextureUnitState.append( textureUnitState );

		textureUnitState->setTextureFiltering(Ogre::TFO_NONE);
	}

	return OK;
}

uint8_t* RenderableMaterialBuffer::lockBuffer()
{
	try {
		// Lock the pixel buffer and get a pixel box
		myPixelBuffer->lock(Ogre::HardwareBuffer::HBL_NORMAL);

		const Ogre::PixelBox& pixelBox = myPixelBuffer->getCurrentLock();

		myPixelboxData = static_cast<Ogre::uint8*>(pixelBox.data);
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Material texture could not be locked: %hs", e.getFullDescription().c_str() );
		myPixelboxData = NULL;
	}

	return myPixelboxData;
}

void RenderableMaterialBuffer::unlockBuffer()
{
	assert(myPixelBuffer->isLocked());
	// Unlock the pixel buffer
	myPixelBuffer->unlock();
}

// this implements Ogre::ManualResourceLoader
void RenderableMaterialBuffer::loadResource(Ogre::Resource* resource)
{
	//TODO - update the texture buffer pointer

	// do this if the material buffer has already been locked once
	if ( myObject && myPixelboxData )
	{
		Fusion::Value value;
		myObject->callProperty("reloadTexture", value);
	}
}