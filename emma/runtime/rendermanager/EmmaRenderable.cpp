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

#include "EmmaRenderable.h"
#include "EmmaRenderManager.h"
#include "EmmaIInstance.h"
#include "FusionIObject.h"
#include "FusionValue.h"
#include "EmmaNode.h"

#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreHighLevelGpuProgramManager.h"
#include <OgreMaterialManager.h> 

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"
#include "EmmaOgreHttp.h"

using namespace Emma;
using namespace Fusion;

Renderable::Renderable(IObject* i,RenderableType t, IRenderable* p) : 
myObject(i),
myNode(NULL),
myMovableObject(NULL),
myType(t),
myParentRenderable(p),
myParent(NULL)
{
	myNode = dynamic_cast<Node*>(myObject);
}

Renderable::~Renderable()
{
}

ResultType
Renderable::initialize()
{
	return OK;
}

ResultType
Renderable::finalize()
{
	delete this;
	return OK;
}

ResultType
Renderable::_setPathAndExtractFilename(String& url)
{
	// resolve this url
	uint32_t i =0;
	bool	bContinue=true;	
	while (bContinue)
	{
		String resolved = IInstance::getIInstance()->resolveFileName(url, IInstance::getIInstance()->getRootFileBase(), i);

		if ( resolved.isEmpty() )
		{
			if ( 0 == i )
			{
				IInstance::log(L_ERROR,M_RENDERMANAGER, "Path \"%s\" could not be found!", url.getString() );
				return FAILED;
			}
			bContinue = false;
			continue;
		}

		// get its base path
		int32_t tail = resolved.last('/');
		if (tail <= 0) {
			resolved = "/";
		}
		else {
			resolved = resolved.getSubString(0, tail);
		}

		if ( !Basic::setcwd( resolved ) )
		{
			IInstance::log(L_ERROR,M_RENDERMANAGER, "Path \"%s\" could not be found!", resolved.getString() );
			return FAILED;
		}

		try
		{
			// Also set the resource manager to look at this directory
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
					Ogre::String(resolved),	
					( resolved.getSubString( 0, 3) == "http" ) ? "Http" : "FileSystem", 
					Ogre::String(IInstance::getIInstance()->getRenderManager()->getResourceGroupName())); 
		}
		catch(Ogre::Exception& e)
		{
			IInstance::log(L_ERROR,M_RENDERMANAGER, "Path \"%s\" could not be found! : %hs", resolved.getString(), e.getFullDescription().c_str() );
			return FAILED;
		}

		i++;
	}

	// change url to only contain the filename, no path
	int32_t tail = url.last('/');
	if ( tail > 0 )
	{
		url = url.getSubString(tail+1,-1);
	}
	return OK;
}

ResultType
Renderable::_loadAssetURLs(Value& val)
{
	ResultType ret = OK;
	
	Value urlVal;

	for ( uint32_t i = 0; i < val.getNum(); i++ )
	{
		if ( OK == val.getProperty(i, urlVal ) )
		{
			String name = urlVal.getString();

			if ( !(name.isEmpty()) ) 
			{	

				for (int32_t j = 0; ; ++j) {

					assert( !name.isEmpty() );

					String resolved = 
						IInstance::getIInstance()->resolveFileName(name, IInstance::getIInstance()->getRootFileBase(), j);

					if (resolved.isEmpty()) {
						IInstance::log(L_ERROR,M_RENDERMANAGER, "Asset \"%s\" not found!",name.getString() );
						ret = BADARGUMENT;
						break;
					}

					if ( resolved.getSubString( 0, 3) == "http" )
					{
						// http loading of materials
						Ogre::String ogreName = resolved;
						
						try
						{
							// Wrap as an http stream
							Ogre::DataStreamPtr stream(new Ogre::HttpDataStream(ogreName, true));

							// determine if this is a .material or .program file
							if ( resolved.getSubString( (int)resolved.length()-9, -1) == ".material" )
							{
								// .material can contain references to .cg and .program files
								// set the reminder path here
								size_t i = resolved.find_last_of("/");
								Emma::IInstance::getIInstance()->getRenderManager()->setLatestResourcePath( String(resolved.substr(0, i+1).c_str()) );

								Ogre::MaterialManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
							}
							else if ( resolved.getSubString( (int)resolved.length()-8, -1) == ".program" )
							{
								Ogre::MaterialManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
							}
							else if ( resolved.getSubString( (int)resolved.length()-3, -1) == ".cg" )
							{
								Ogre::HighLevelGpuProgramManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
							}
							else
							{
								assert(0);
								IInstance::log(L_ERROR,M_RENDERMANAGER, "Asset \"%s\" : type unknown!",name.getString() );
							}

							IInstance::log(L_DEBUG,M_RENDERMANAGER, "Asset \"%s\" loaded",name.getString() );
							break;
						}
						catch(Ogre::Exception&)
						{
							// If another MeshInline has already added this to the material manager,
							// there will be an exception, ignore it and continue
							// There is no way to check if this .material file has been loaded before through the API
							// unless we implement a list of files loaded in Emma
							ret = FAILED;
							break;
						}
					}
					else
					{
						// Local asset loading
						String cwd = Basic::getcwd();
						
						// Do not modify name, use a local variable
						String localName = name;

						// this will resolve and return the path of this asset
						if ( OK !=_setPathAndExtractFilename(localName) )
						{
							ret = BADARGUMENT;
						}
						else
						{
							Ogre::String ogreName = localName;
							
							std::ifstream fp;
							try
							{
								fp.open(ogreName.c_str());
								if ( fp )
								{
									// Wrap as a stream
									Ogre::DataStreamPtr stream(new Ogre::FileStreamDataStream(ogreName, &fp, false));

									// determine if this is a .material or .program file
									if ( localName.getSubString( (int)localName.length()-9, -1) == ".material" )
									{
										Ogre::MaterialManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
									}
									else if ( localName.getSubString( (int)localName.length()-8, -1) == ".program" )
									{
										Ogre::MaterialManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
									}
									else if ( localName.getSubString( (int)localName.length()-3, -1) == ".cg" )
									{
										Ogre::HighLevelGpuProgramManager::getSingleton().parseScript(stream, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
									}
									else
									{
										assert(0);
										IInstance::log(L_ERROR,M_RENDERMANAGER, "Asset \"%s\" : type unknown!",localName.getString() );
									}

									IInstance::log(L_DEBUG,M_RENDERMANAGER, "Asset \"%s\" loaded",localName.getString() );
									fp.close();
									// set current working directory back to whatever it was
									Basic::setcwd(cwd);
									break;
								}
								else
								{
									// couldn't open the file
#ifdef _DEBUG
									String cwdTemp = Basic::getcwd();
									IInstance::log(L_ERROR,M_RENDERMANAGER, "Cwd: \"%s\" : could not open %s", cwdTemp.getString(),ogreName.c_str() );
#endif
									Basic::setcwd(cwd);
								}
							}
							catch(Ogre::Exception&)
							{
								// If another MeshInline has already added this to the material manager,
								// there will be an exception, ignore it and continue
								// There is no way to check if this .material file has been loaded before through the API
								// unless we implement a list of files loaded in Emma
								if ( fp )
								{
									fp.close();
								}
								ret = FAILED;
								Basic::setcwd(cwd);
								//IInstance::log(L_WARNING,M_RENDERMANAGER, "Asset \"%s\" could not be loaded! : %hs", localName.getString(), e.getFullDescription().c_str() );
								break;
							}
						
						}
					}
				}
			}
		}
	}
	return ret;
}

ResultType Renderable::setUserObject()
{
	//assert(myMovableObject);
	if ( myMovableObject )
	{
		myMovableObject->setUserObject(this);
	}
	return OK;
}

ResultType
Renderable::_setCustomParameters(Value& val)
{
	ResultType ret = FAILED;
	
	Value indexVal;
	Value vecVal;

	assert(myMovableObject);
	//Ogre::Entity *ent = dynamic_cast<Ogre::Entity*>(myMovableObject);
	Ogre::Entity *ent =(Ogre::Entity*)myMovableObject;
	assert(ent);

	if ( ent )
	{
		// read the values 2 by 2 and set them on the object
		for ( uint32_t i = 0; i < val.getNum(); i+=2 )
		{
			if ( OK == val.getProperty(i, indexVal ) )
			{
				String indexString = indexVal.getString();

				if ( !(indexString.isEmpty()) ) 
				{	
					int32_t index = indexString.toInt32();

					if ( index >= 0 && OK == val.getProperty(i+1, vecVal ) )
					{
						String vecString = vecVal.getString();

						if ( !(vecString.isEmpty()) ) 
						{
							float x=0.0f,y=0.0f,z=0.0f,w=0.0f;

							if ( 4 == sscanf(vecString.getString(),"%f %f %f %f",&x,&y,&z,&w) )
							{
								for ( uint32_t j=0;j<ent->getNumSubEntities();j++)
								{
									Ogre::SubEntity* sub = ent->getSubEntity(j);
									if ( sub )
									{
										sub->setCustomParameter(index, Ogre::Vector4(x,y,z,w) );
										ret = OK;
									}
								}
							}
						}
					}
				}
			}
		}
	}
	return ret;
}