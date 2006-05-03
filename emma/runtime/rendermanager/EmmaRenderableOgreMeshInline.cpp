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

#include "EmmaRenderableOgreMeshInline.h"
#include "EmmaIInstance.h"
#include "EmmaRenderManager.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreEntity.h"
#include "OgreStringConverter.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreMeshInline::RenderableOgreMeshInline(IObject* i,RenderableType t,IRenderable* p) : 
RenderableOgre(i,t,p) 
{
}

RenderableOgreMeshInline::~RenderableOgreMeshInline()
{
}

ResultType RenderableOgreMeshInline::processAssets(RenderManager* r)
{
	ResultType ret = FAILED;

	assert(NULL==myMovableObject);
	assert(NULL!=myObject);
	assert(NULL!=r);

	// this will pick the right scenemanager for this thread
	Ogre::SceneManager* sceneManager= r->getOgreInstance()->getSceneManager();
	assert ( NULL != sceneManager );

	//Value val;

	switch (myType)
	{
	case OGRE_MESHINLINE_ASSET:
		{
			Value val;
			if ( OK == myObject->getProperty("url", val) )
			{
				String url = val.getString();

				//assert( !url.isEmpty() );

				if ( url.isEmpty() )
				{
					IInstance::log(L_ERROR,M_RENDERMANAGER, "url field is empty!");
				}

				if ( !url.isEmpty() && NULL != sceneManager )
				{
					// first load the asset urls to the ogre resource manager
					// such as assets/ninja.material so that ogre can find the Demos/Ninja material when assets/ninja.mesh is loaded
					if ( OK == myObject->getProperty("assetURLs", val) )
					{
						_loadAssetURLs(val );
					}

					String cwd = Basic::getcwd();

					if ( url.getSubString(0,3) != "http" )
					{
						// this will resolve and return the path of this asset
						_setPathAndExtractFilename(url);
					}
					else
					{
						// set the base path
						// if this mesh has references to a material that has a reference to an image
						// the image should remember this path
			
						//get the path
						size_t i = url.find_last_of("/");

						Emma::IInstance::getIInstance()->getRenderManager()->setLatestResourcePath( String(url.substr(0, i+1).c_str()) );
					}

					switch (myType){
						case OGRE_MESHINLINE_ASSET:
							{
								Ogre::Entity* temp = NULL;
								try
								{
									// now load the .mesh file
									temp = sceneManager->createEntity( Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this)), Ogre::String( String(url) ) );
								}
								catch(Ogre::Exception& e)
								{
									IInstance::log(L_ERROR,M_RENDERMANAGER, "Mesh \"%s\" could not be loaded! : %hs",url.getString(), e.getFullDescription().c_str());
								}
								
								if ( temp )
								{
									myMovableObject = temp;

									// if there are custom parameters, set it here now
									if ( OK == myObject->getProperty("customParameters", val) )
									{
										_setCustomParameters(val);
									}
									/*if ( OK == myObject->getProperty("castShadows",val) )
									{
									}*/
									if ( OK == myObject->getProperty("normalizeNormals",val) )
									{
										temp->setNormaliseNormals( val.getBoolean() );
									}

								}
							}
							break;
						default: 
							assert(false); 
							break;
					}

					// set current working directory back to whatever it was
					Basic::setcwd(cwd);

					ret = OK;
				}
			}
		}
		break;
		default : 
			assert(false); 
			break;
	}

	return ret;
}

ResultType RenderableOgreMeshInline::beginFieldFiring(const char* property, const Value& value)
{
	IInstance::getIInstance()->getRenderManager()->lock();

	switch(myType) {
		case OGRE_MESHINLINE_ASSET:
			/*
			"url",				
			"currentAnimations",
			"timer",			
			"loadStatus",		
			"loadTime",			
			"animations",		
			*/
			{

				if ( NULL == myMovableObject )
				{
					IInstance::getIInstance()->getRenderManager()->unlock();
					return NOTENOUGHDATA;
				}

				if ( strcmp(property, "url") == 0 )
				{

				}
				else if ( strcmp(property, "currentAnimations") == 0 )
				{
				}
			}
			break;
	}

	IInstance::getIInstance()->getRenderManager()->unlock();
	return OK;
}

void RenderableOgreMeshInline::setMaterialName(const String& m)
{
	assert(OGRE_MESHINLINE_ASSET==myType);

	IInstance::getIInstance()->getRenderManager()->lock();

	// set the right resource group name for this instance or assets won't load
	IInstance::getIInstance()->getRenderManager()->setResourceGroupActive();

	Ogre::Entity* temp = static_cast<Ogre::Entity*>(myMovableObject);
	if ( temp )
	{
		try
		{
			temp->setMaterialName(Ogre::String(m));
			mySetMaterialName = m;
		}
		catch(Ogre::Exception& e)
		{
			IInstance::log(L_ERROR,M_RENDERMANAGER, "Material \"%s\" not found! : %hs", m.getString(), e.getFullDescription().c_str() );
		}
	}

	IInstance::getIInstance()->getRenderManager()->unlock();
}

String
RenderableOgreMeshInline::getOverallMaterialName()
{
	return mySetMaterialName;
}
