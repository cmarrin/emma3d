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

#include "EmmaRenderableOgreBackground.h"
#include "EmmaIInstance.h"
#include "EmmaRenderManager.h"
#include "EmmaSFURL.h"
#include "FusionIObject.h"
#include "FusionValue.h"
#include "FusionDataStream.h"

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

#include <OgreMaterialManager.h> 

using namespace Emma;
using namespace Fusion;

RenderableOgreBackground::RenderableOgreBackground(IObject* i,RenderableType t,IRenderable* p) 
	: RenderableOgre(i,t,p),
	myRect(NULL)
{
}

RenderableOgreBackground::~RenderableOgreBackground()
{
	IInstance::getIInstance()->unregisterEventHandler(SDL_ACTIVEEVENTMASK | SDL_VIDEORESIZEMASK, this);
	if ( myRect )
	{
		delete myRect;
		myRect = NULL;
	}
}

ResultType RenderableOgreBackground::processAssets(RenderManager* r)
{
	assert(NULL!=r);

	// this will pick the right scenemanager for this thread
	Ogre::SceneManager* sceneManager= r->getOgreInstance()->getSceneManager();
	assert ( NULL != sceneManager );
	if ( sceneManager == NULL ) {
		return FAILED;
	}

	return _update(sceneManager);
}



ResultType RenderableOgreBackground::endFieldFiring(const char* property, const Value& value)
{
	//TODO 
	
	//XXXWhy must I downcast to "RenderManager"?
	ResultType ret =_update(
		((RenderManager*)IInstance::getIInstance()->getRenderManager())->getOgreInstance()->getSceneManager() );
	
	return ret;
}


bool
RenderableOgreBackground::handleEvent(const Event& event)
{
	if (event.getEvent().type == SDL_VIDEORESIZE) 
	{
		if ( myRect )
		{
			float w = (float) event.getEvent().resize.w;
			float h = (float) event.getEvent().resize.h;

			if ( w && h )
			{
				if ( w > h )
				{
					// for upper-left pinning myRect->setCorners(-1.0,  1.0,  1.0,  -(2*w/h) +1.0);
					myRect->setCorners(-1.0,  w/h,  1.0,  -w/h );
				}
				else
				{
					// for upper left pinning myRect->setCorners(-1.0,  1.0,  2*h/w -1.0,  -1.0);
					myRect->setCorners(-h/w,  1.0,  h/w,  -1.0);
				}
			}
		}
	}
	return true;
}


ResultType RenderableOgreBackground::_update( Ogre::SceneManager* sceneManager )
{
	assert(NULL==myMovableObject);
	assert(NULL!=myObject);

	Value val;
	if ( OK == myObject->getProperty("url", val) )	
	{
		_loadAssetURLs(val);

		Value valueName;
		if ( OK == myObject->getProperty("name", valueName) )	
		{
			String name = valueName.getString();

			if ( !name.isEmpty() )
			{
				Ogre::String nameOgre = Ogre::String(name);

				Value valueType;
				if ( OK == myObject->getProperty("type", valueType) )	
				{
					String type = valueType.getString();

					bool fEnabled = true;
					Value valueVisible;
					if ( OK == myObject->getProperty("visible", valueVisible) ) {
						fEnabled = valueVisible;
					}
					
					if ( type == "SKYBOX" )
					{
						Value valuePlane;
 						double d = 1000.0;
						if ( OK == myObject->getProperty("plane", valuePlane) ) {
							Vec4f p = valuePlane;							
							d  = p[3];
						}
						
						sceneManager->setSkyBox( fEnabled, nameOgre, (Ogre::Real)d );
						IInstance::log(L_DEBUG,M_RENDERMANAGER, "BackgroundInline created skybox \"%s\"", name.getString() );
					}
					else if ( type == "SKYPLANE" )
					{
						Value valuePlane;
						Ogre::Plane plane;
						if ( OK == myObject->getProperty("plane", valuePlane) ) {
							Vec4f p = valuePlane;							
							plane.d  = p[3];
							plane.normal = Ogre::Vector3(p[0], p[1], p[2]);
						}
						else {
							plane.d = 1000;
							plane.normal = Ogre::Vector3::NEGATIVE_UNIT_Y;
						}
						sceneManager->setSkyPlane( fEnabled, plane, Ogre::String(nameOgre) );
						IInstance::log(L_DEBUG,M_RENDERMANAGER, "BackgroundInline created skyplane \"%s\"", name.getString() );
					}
					else if ( type == "SKYDOME" )
					{
						sceneManager->setSkyDome( fEnabled, Ogre::String(name, 1000 ) );
						IInstance::log(L_DEBUG,M_RENDERMANAGER, "BackgroundInline created skydome \"%s\"", name.getString() );
					}
					else if ( type == "IMAGE" )
					{
						String url =
							IInstance::getIInstance()->resolveFileName(name, IInstance::getIInstance()->getRootFileBase(), 0);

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
						catch(Ogre::Exception&)
						{
							//IInstance::log(L_ERROR,M_RENDERMANAGER, "Path \"%s\" could not be found!", resolved.getString() );
							return FAILED;
						}

						// if it already exists, first clean it
						if ( !(Ogre::MaterialManager::getSingleton().getByName("EmmaBackground").isNull()) )
						{
							myMaterialPtr->getTechnique(0)->getPass(0)->removeAllTextureUnitStates();
							//Ogre::MaterialManager::getSingleton().unload("EmmaBackground");
							Ogre::MaterialManager::getSingleton().remove("EmmaBackground");
							myMaterialPtr.setNull();
						}

						// Create background material
						myMaterialPtr = Ogre::MaterialManager::getSingleton().create("EmmaBackground", 
									Ogre::String(IInstance::getIInstance()->getRenderManager()->getResourceGroupName()));
						Ogre::TextureUnitState* tus = NULL;
						try
						{
							tus = myMaterialPtr->getTechnique(0)->getPass(0)->createTextureUnitState( url.getString());
						}
						catch(Ogre::Exception& e)
						{
							IInstance::log(L_ERROR,M_RENDERMANAGER, "Background Image \"%s\" not found! : %hs", url.getString(), e.getFullDescription().c_str() );
							return FAILED;
						}
						assert(tus);
						//myMaterialPtr->getTechnique(0)->getPass(0)->setDiffuse(1.0,0.0,0.0,1.0);
						myMaterialPtr->getTechnique(0)->getPass(0)->setDepthCheckEnabled(false);
						myMaterialPtr->getTechnique(0)->getPass(0)->setDepthWriteEnabled(false);

						// Disable lighting on the background (it will show as fully lit)
						myMaterialPtr->getTechnique(0)->getPass(0)->setLightingEnabled(false);

						// Create background rectangle
						if ( NULL == myRect )
						{
							myRect = new Ogre::Rectangle2D(true);
							// Cover the whole screen
							myRect->setCorners(-1.0, 1.0, 1.0, -1.0);

							// but keep the aspect ratio of the image
							//TODO - we assume image is a square for now
							IWindow* win = IInstance::getIInstance()->getIWindow();
							if ( win )
							{
								float w = (float)(win->getWidth());
								float h = (float)(win->getHeight());
								if ( w && h )
								{
									if ( w > h )
									{
										// for upper-left pinning myRect->setCorners(-1.0,  1.0,  1.0,  -(2*w/h) +1.0);
										myRect->setCorners(-1.0,  w/h,  1.0,  -w/h );
									}
									else
									{
										// for upper left pinning myRect->setCorners(-1.0,  1.0,  2*h/w -1.0,  -1.0);
										myRect->setCorners(-h/w,  1.0,  h/w,  -1.0);
									}
								}
							}

							// Hacky, but we need to set the bounding box to something big
							myRect->setBoundingBox(Ogre::AxisAlignedBox(-100000.0*Ogre::Vector3::UNIT_SCALE, 100000.0*Ogre::Vector3::UNIT_SCALE));
							myRect->setMaterial("EmmaBackground");
							// Render the background before everything else
							myRect->setRenderQueueGroup(Ogre::RENDER_QUEUE_BACKGROUND);

							// Attach background to the scene
							Ogre::SceneNode* node = sceneManager->getRootSceneNode()->createChildSceneNode("BackgroundParent");
							node->attachObject(myRect);

							// Example of background scrolling
							//myMaterialPtr->getTechnique(0)->getPass(0)->getTextureUnitState(0)->setScrollAnimation(-0.25, 0.0);

							// register to be notified when the window size changes
							IInstance::getIInstance()->unregisterEventHandler(SDL_ACTIVEEVENTMASK | SDL_VIDEORESIZEMASK, this);
							IInstance::getIInstance()->registerEventHandler(SDL_ACTIVEEVENTMASK | SDL_VIDEORESIZEMASK, this);
						}
						else
						{
							//rect is already created
							myRect->setMaterial("EmmaBackground");
						}

						IInstance::log(L_DEBUG,M_RENDERMANAGER, "BackgroundInline created image \"%s\"", name.getString() );
					}
					else
					{
						assert(0);
						IInstance::log(L_ERROR,M_RENDERMANAGER, "BackgroundInline type not recognized! \"%s\"", type.getString() );
					}

				}
			}
		}
	}

	return OK;
}
