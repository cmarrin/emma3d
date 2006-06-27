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

#include "EmmaRenderableOgreParticleInline.h"
#include "EmmaIInstance.h"
#include "EmmaRenderManager.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreStringConverter.h"
#include "OgreParticleSystemManager.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

#include "EmmaOgreHttp.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreParticleInline::RenderableOgreParticleInline(IObject* i,RenderableType t,IRenderable* p) : 
RenderableOgre(i,t,p)
{
}

RenderableOgreParticleInline::~RenderableOgreParticleInline()
{
	if ( myMovableObject )
	{
		Ogre::SceneManager* sceneManager= ((RenderManager*)(Emma::IInstance::getIInstance()->getRenderManager())) ->getOgreInstance()->getSceneManager();
		assert ( NULL != sceneManager );
		try 
		{
			//Ogre::ParticleSystemManager::getSingleton().destroySystem( static_cast<Ogre::ParticleSystem*>(myMovableObject));
			sceneManager->destroyParticleSystem( static_cast<Ogre::ParticleSystem*>(myMovableObject));
		}
		catch(Ogre::Exception&)
		{
		}
		myMovableObject = NULL;
	}
}

ResultType RenderableOgreParticleInline::processAssets(RenderManager* r)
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
	case OGRE_PARTICLEINLINE_ASSET:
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
					else
					{
						// set the base path
						// if this mesh has references to a material that has a reference to an image
						// the image should remember this path
			
						//get the path
						size_t i = url.find_last_of("/");

						Emma::IInstance::getIInstance()->getRenderManager()->setLatestResourcePath( String(url.substr(0, i+1).c_str()) );
					}

					String cwd = Basic::getcwd();

					String resolved = IInstance::getIInstance()->resolveFileName(url, IInstance::getIInstance()->getRootFileBase(), 0);

					if ( resolved.getSubString( 0, 3) != "http" )
					{
						// this will resolve and return the path of this asset
						_setPathAndExtractFilename(url);
					}

					switch (myType){
						case OGRE_PARTICLEINLINE_ASSET:
							{
								if ( resolved.getSubString( 0, 3) == "http" )
								{
									// load the .particle file specified in 'url'
									Ogre::String ogreName = resolved;

									try
									{
										// Wrap as a stream
										Ogre::DataStreamPtr stream(new Ogre::HttpDataStream(ogreName, false));
										Ogre::ParticleSystemManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
										IInstance::log(L_DEBUG,M_RENDERMANAGER, "Particle file \"%s\" loaded",url.getString() );
									}
									catch(Ogre::Exception& e)
									{
										// If another ParticleInline has already added this to the particle manager,
										// there will be an exception, ignore it and continue
										// There is no way to check if this .particle file has been loaded before through the API
										// unless we implement a list of files loaded in Emma
										IInstance::log(L_ERROR,M_RENDERMANAGER, "Particle file \"%s\" could not be loaded! : %hs",url.getString(), e.getFullDescription().c_str());
									}
								}
								else
								{
									// load the .particle file specified in 'url'
									Ogre::String ogreName = url;

									try
									{
										std::ifstream fp;
										fp.open(ogreName.c_str());
										if ( fp )
										{
											// Wrap as a stream
											Ogre::DataStreamPtr stream(new Ogre::FileStreamDataStream(ogreName, &fp, false));
											Ogre::ParticleSystemManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
											IInstance::log(L_DEBUG,M_RENDERMANAGER, "Particle file \"%s\" loaded",url.getString() );
										}
										else
										{
											IInstance::log(L_ERROR,M_RENDERMANAGER, "Particle file \"%s\" not found!",url.getString() );
										}
									}
									catch(Ogre::Exception& e)
									{
										// If another ParticleInline has already added this to the particle manager,
										// there will be an exception, ignore it and continue
										// There is no way to check if this .particle file has been loaded before through the API
										// unless we implement a list of files loaded in Emma
										if ( e.getDescription().find("already exists") == -1 )
										{
											IInstance::log(L_ERROR,M_RENDERMANAGER, "Particle file \"%s\" could not be loaded! : %hs",url.getString(), e.getFullDescription().c_str());
										}
									}
								}	
								Value val;
								if ( OK == myObject->getProperty("name", val) )
								{
									String name = val.getString();

									try 
									{
										//myMovableObject = Ogre::ParticleSystemManager::getSingleton().createSystem(Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this)), 
										//	Ogre::String(name));
										myMovableObject = sceneManager->createParticleSystem(Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this)), 
											Ogre::String(name));
									}
									catch(Ogre::Exception& e)
									{
										IInstance::log(L_ERROR,M_RENDERMANAGER, "Particle \"%s\" could not be created! \"%hs\"",name.getString(), e.getFullDescription().c_str());
									}
								}
								//TODO particle time factor should go into the Environment node
								//void Ogre::ParticleSystemManager::setTimeFactor  	(   	Real   	 tf  	 )   	
  								//	Set the relative speed of time as perceived by particle systems.
								//Remarks:
								//Normally particle systems are updated automatically in line with the real passage of time. 
								//This method allows you to change that, so that particle systems are told that the time is 
								//passing slower or faster than it actually is. Use this to globally speed up / slow down 
								//particle systems. 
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

ResultType RenderableOgreParticleInline::beginFieldFiring(const char* property, const Value& value)
{
	return OK;
}