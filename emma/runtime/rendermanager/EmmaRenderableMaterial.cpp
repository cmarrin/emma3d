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

#include "EmmaRenderableMaterial.h"
#include "EmmaRenderManager.h"
#include "EmmaIInstance.h"
#include "EmmaOgreInstance.h"
#include "FusionIObject.h"
#include "FusionValue.h"
#include "EmmaSFURL.h"
#include "FusionDataStream.h"

#include "OgreStringConverter.h"
#include <OgreMaterialManager.h> 

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableMaterial::RenderableMaterial(IObject* i,RenderableType t, IRenderable* p) : 
Renderable(i,t,p),
myTechnique(NULL),
myPass(NULL)
{
	myVecTextureUnitState.clear();
}

RenderableMaterial::~RenderableMaterial()
{
	cleanup();
}

void
RenderableMaterial::cleanup()
{
	if ( myPass )
	{
		myPass->removeAllTextureUnitStates();
	}
	myVecTextureUnitState.clear();
}

ResultType
RenderableMaterial::initialize()
{
	return OK;
}

ResultType RenderableMaterial::finalize()
{
	delete this;
	return OK;
}

ResultType RenderableMaterial::beginFieldFiring(const char* property, const Value& value)
{
	if ( myMaterial.isNull() || 
		 myName.empty() ||
		 NULL == myTechnique ||
		 NULL == myPass )
	{
		return NOTPROCESSED;
	}

	IInstance::getIInstance()->getRenderManager()->lock();

	Color4f c;
	if ( strcmp(property, "ambient") == 0 ){
		if ( value.getValue(c) ){
			myPass->setAmbient( c[0], c[1], c[2] );
		}
	}
	else if ( strcmp(property, "diffuse") == 0 ){
		if ( value.getValue(c) ){
			myPass->setDiffuse( c[0], c[1], c[2], c[3] );
		}
	}
	else if ( strcmp(property, "specular") == 0 ){
		if ( value.getValue(c) ){
			myPass->setSpecular( c[0], c[1], c[2], c[3] );
		}
	}
	else if ( strcmp(property, "emissive") == 0 ){
		if ( value.getValue(c) ){
			myPass->setSelfIllumination( c[0], c[1], c[2] );
		}
	}
	else if ( strcmp(property, "shininess") == 0 ){
		myPass->setShininess( (float)value.getNumber() );
	}
	else if ( strcmp(property, "depthCheck") == 0)
	{
		myPass->setDepthCheckEnabled(value.getBoolean());
	}
	else if ( strcmp(property, "depthWrite") == 0)
	{
		myPass->setDepthWriteEnabled(value.getBoolean());
	}
	else if ( strcmp(property, "sceneBlend") == 0 )
	{
		String s = value.getString();
		if ( s == "ALPHA_BLEND" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
		}
		else if ( s == "MODULATE" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_MODULATE);
		}
		else if ( s == "ADD" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_ADD);
		}
		else if ( s == "COLOR_BLEND" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_TRANSPARENT_COLOUR);
		}
	}

	IInstance::getIInstance()->getRenderManager()->unlock();

	return OK;
}

ResultType RenderableMaterial::processAssets(RenderManager*) 
{
	return _initialize();
}

ResultType RenderableMaterial::_initialize()
{
	if ( myName.empty() )
	{
		// create the material name for this material object
		myName = Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this));
	}

	if ( myMaterial.isNull() )
	{
		myMaterial = Ogre::MaterialManager::getSingleton().create(myName,Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	}

	if ( NULL == myTechnique )
	{
		myTechnique = myMaterial->getTechnique(0);
	}


	if ( NULL == myPass )
	{
		myPass = myTechnique->getPass(0);
	}

	// make this image part of scene blending
	// http://ogre3d.org/wiki/index.php/HowTo_%28part_II%29
	//myPass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
	//myPass->setDepthCheckEnabled(true);
	//myPass->setDepthWriteEnabled(true);

	Value value;
	// get the values of the Material's fields

	///		field SFColor4f		ambient 0.2 0.2 0.2 1.0
	if ( OK == myObject->getProperty("ambient",value) )
	{
		assert(value.getType()==Value::T_USERDATA);
		Color4f c;
		if ( value.getValue(c) )
		{
			//TODO what to do with alpha ?
			myPass->setAmbient( c[0], c[1], c[2] );
		}
	}
    ///		field SFColor4f		diffuse 0.8 0.8 0.8 1.0
	if ( OK == myObject->getProperty("diffuse",value) )
	{
		assert(value.getType()==Value::T_USERDATA);
		Color4f c;
		if ( value.getValue(c) )
		{
			myPass->setDiffuse( c[0], c[1], c[2], c[3] );
		}
	}
    ///		field SFColor4f		specular 0.0 0.0 0.0 0.0
	if ( OK == myObject->getProperty("specular",value) )
	{
		assert(value.getType()==Value::T_USERDATA);
		Color4f c;
		if ( value.getValue(c) )
		{
			myPass->setSpecular( c[0], c[1], c[2], c[3] );
		}
	}
    ///		field SFColor4f		emmissive 0.0 .0 0.0 0.0
	if ( OK == myObject->getProperty("emissive",value) )
	{
		assert(value.getType()==Value::T_USERDATA);
		Color4f c;
		if ( value.getValue(c) )
		{
			//TODO what to do with alpha ?
			myPass->setSelfIllumination( c[0], c[1], c[2] );
		}
	}    ///		field SFFloat		shininess 0.2
	if ( OK == myObject->getProperty("shininess",value) )
	{
		assert(value.isNumber());
		myPass->setShininess( (float)value.getNumber() );
	}
	if ( OK == myObject->getProperty("sceneBlend",value) )
	{
		String s = value.getString();
		if ( s == "ALPHA_BLEND" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
		}
		else if ( s == "MODULATE" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_MODULATE);
		}
		else if ( s == "ADD" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_ADD);
		}
		else if ( s == "COLOR_BLEND" ) 
		{
			//SceneBlendType
			myPass->setSceneBlending(Ogre::SBT_TRANSPARENT_COLOUR);
		}
	}
	if ( OK == myObject->getProperty("depthCheck",value) )
	{
		myPass->setDepthCheckEnabled(value.getBoolean());
	}
	if ( OK == myObject->getProperty("depthWrite",value) )
	{
		myPass->setDepthWriteEnabled(value.getBoolean());
	}


	// Texture
	if ( 0 == myVecTextureUnitState.getNum() && ( OK == myObject->getProperty("texture",value) ) )
	{
		assert(value.getType()==Value::T_OBJECT);

		for ( uint32_t i=0;i<value.getNum();i++)
		{
			Value valueTexture;

			value.getProperty(i, valueTexture );

			IObject* objTexture = valueTexture.getObject();

			if (NULL!=objTexture)
			{
				Value valueSurface;

				Ogre::TextureUnitState* textureUnitState = NULL;

				// for each Texture object, get its surface object
				if ( OK == objTexture->getProperty("surface",valueSurface) )
				{
					assert(valueSurface.getType()==Value::T_OBJECT);

					IObject* objSurface = valueSurface.getObject();

					if (NULL!=objSurface)
					{
						
						bool bFoundGoodUrl = false;

						// get the url field of this if it's an imagesurface
						Value valueUrl;
						if ( OK == objSurface->getProperty("url",valueUrl) && !valueUrl.isNil())
						{
							// If the object is a SFURL we need to iterate over all the paths, opening
							// each one in turn until we find a good file.
							String url;
							SFURL* sfurl = dynamic_cast<SFURL*>(valueUrl.getObject());
							if (sfurl != NULL) {
								DataStream ds;

								for (int32_t i = 0; ; ++i) {
									url = sfurl->resolve(i);
									if (url.isEmpty()) {
										break;
									}
									if (ds.open(url)) {
										bFoundGoodUrl = true;
										ds.close();
										break;
									}
									ds.close();
								}
							}
							else {
								// just get the string and use it
								url = valueUrl.getString();
							}

							if ( bFoundGoodUrl && !url.isEmpty() )
							{

								try
								{
									//get the path
									size_t i = url.find_last_of("/");

									// Also set the resource manager to look at this directory
									Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
											Ogre::String( url.substr(0, i+1).c_str() ),	
											( url.getSubString( 0, 3) == "http" ) ? "Http" : "FileSystem", 
											Ogre::String(IInstance::getIInstance()->getRenderManager()->getResourceGroupName())); 
								}
								catch(Ogre::Exception& e)
								{
									IInstance::log(L_WARNING,M_RENDERMANAGER, "Path \"%s\" could not be found! : %hs", url.getString(), e.getFullDescription().c_str() );
									return FAILED;
								}

								try
								{
									textureUnitState = myPass->createTextureUnitState( Ogre::String(url) );
								}
								catch(Ogre::Exception& e)
								{
									IInstance::log(L_ERROR,M_RENDERMANAGER, "ImageSurface url \"%s\" not found! : %hs", url.getString(), e.getFullDescription().c_str() );
									return FAILED;
								}

								if ( textureUnitState )
								{
									textureUnitState->setTextureFiltering(Ogre::FO_ANISOTROPIC,Ogre::FO_ANISOTROPIC,Ogre::FO_NONE);

									//textureUnitState->setColourOperation(Ogre::LBO_ALPHA_BLEND);

									myVecTextureUnitState.append( textureUnitState );

								}
							}

						}

						Value valueScene;
						if ( OK == objSurface->getProperty("scene",valueScene) && !valueScene.isNil())
						{
							// if scene surface
							// create the material name for this material object

							Ogre::String textureName;
							{
								// get the actual surface node pointer
								Value valueSS;
								objSurface->getValue(valueSS);
								IObject* surfaceNode = valueSS.getObject();
								textureName = Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(surfaceNode));
#ifdef _DEBUG
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "SceneSurface texture name \"%s\" !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!", textureName.c_str());
#endif
							}

							try
							{
								textureUnitState = myPass->createTextureUnitState( textureName );
							}
							catch(Ogre::Exception& e)
							{
								IInstance::log(L_ERROR,M_RENDERMANAGER, "SceneSurface could not create texture! : %s", e.getFullDescription().c_str());
								return FAILED;
							}
							if ( textureUnitState )
							{
								//TODO myPass->setDepthWriteEnabled(false); 
								//textureUnitState->setTextureFiltering(Ogre::FT_MIP,Ogre::FO_LINEAR);

								//textureUnitState->setColourOperation(Ogre::LBO_ALPHA_BLEND);

								myVecTextureUnitState.append( textureUnitState );
							}

						}

					}
				}

				if ( textureUnitState )
				{

					Value valueField;

					// read the field values and set them in ogre

					//  field SFSurfaceNode surface NULL
					//  field SFBoolean     repeatS          true
					//  field SFBoolean     repeatT          true
					//  field SFString      pixelFilter      "LINEAR"
					//  field SFString      mipmapFilter     "LINEAR"
					//  field SFFloat       mipmapLODBias    0.0
					// 
					//  field SFString      colorFunction    "MODULATE"
					if ( OK == objTexture->getProperty("colorFunction",valueField) )
					{
						///	"REPLACE" 		Replace all colour with texture with no adjustment.
						///	"ADD" 			Add colour components together.
						///	"MODULATE" 		Multiply colour components together.
						///	"ALPHA_BLEND" 	Blend based on texture alpha.
						Ogre::LayerBlendOperation op= Ogre::LBO_MODULATE;
						String s = valueField.getString();
						if ( s == "REPLACE" ) op = Ogre::LBO_REPLACE;
						else if ( s == "ADD" ) op = Ogre::LBO_ADD;
						else if ( s == "MODULATE" ) op = Ogre::LBO_MODULATE;
						else if ( s == "ALPHA_BLEND" ) op = Ogre::LBO_ALPHA_BLEND;
						else assert(0);
						
						textureUnitState->setColourOperation(op);
					}
					//  field MFString      colorSource      [ "INPUT", "TEXTURE" ]
					//  field MFString      colorOperand     [ "COLOR", "COLOR" ]
					//  field SFString      alphaFunction    "MODULATE"
					//  field MFString      alphaSource      [ "INPUT", "TEXTURE" ]
					//  field MFString      alphaOperand     [ "ALPHA", "ALPHA" ]
					//  field SFBoolean	 decal			  false
					//
					//  field SFTextureTransform textureTransform NULL


				}

			}
		}
	}

	return OK;
}

