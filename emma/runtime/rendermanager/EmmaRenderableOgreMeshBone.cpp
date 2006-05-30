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

#include "EmmaRenderableOgreMeshBone.h"
#include "EmmaIInstance.h"
#include "EmmaRenderManager.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreEntity.h"
#include "OgreBone.h"
#include "OgreSkeletonInstance.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreMeshBone::RenderableOgreMeshBone(IObject* i,RenderableType t,IRenderable* p) : 
RenderableOgre(i,t,p),
myBone(NULL)
{
}

RenderableOgreMeshBone::~RenderableOgreMeshBone()
{
}

ResultType RenderableOgreMeshBone::processAssets(RenderManager* r)
{
	ResultType ret = FAILED;

	assert(NULL==myMovableObject);
	assert(NULL!=myObject);
	assert(NULL!=r);

	// this will pick the right scenemanager for this thread
	Ogre::SceneManager* sceneManager= r->getOgreInstance()->getSceneManager();
	assert ( NULL != sceneManager );

	switch (myType)
	{
	case OGRE_MESHBONE_ASSET:
		{
			// Handle Bone State initialization
			assert(NULL==myBone);

			Value val;
			if ( OK == myObject->getProperty("name", val) )
			{
				String name = val.getString();

				if ( !(name.isEmpty()) ) 
				{	
					assert(myParentRenderable);
					// get this node's parent's entity :)
					IRenderable* parentRenderable = dynamic_cast<IRenderable*>(myParentRenderable);
					assert(parentRenderable);

					Ogre::Entity* e = static_cast<Ogre::Entity*>(parentRenderable->getMovableObject());

					if ( e )
					{
						try {
							Ogre::SkeletonInstance* skel = e->getSkeleton();

							myBone = skel->getBone(Ogre::String(name));
						}
						catch(Ogre::Exception& e)
						{
							IInstance::log(L_ERROR,M_RENDERMANAGER, "Bone \"%s\" not found! .skeleton is missing or bone name not found in .skeleton file : %hs", name.getString(), e.getFullDescription().c_str() );
							return FAILED;
						}
					}
					else
					{
						return FAILED;
					}						
					assert(myBone);

					if ( myBone )
					{
						// handle enabled
						Vec3f vec(0,0,0);
						Rotation rot;
						if ( OK == myObject->getProperty("position",val) )
						{
							val.getValue(vec);
						}
						if ( OK == myObject->getProperty("rotation", val) )	
						{
							val.getValue(rot);
						}

						// if it's not the default value
						if ( -1!=vec[0] && -1!=vec[1] && -1!=vec[2] )
						{
							myBone->setPosition(vec[0],vec[1],vec[2]);
						}
						if ( -1!=rot[0] && -1!=rot[1] && -1!=rot[2] && -1!=rot[3] )
						{
							myBone->setOrientation(rot[3],rot[0],rot[1],rot[2]);
						}
						
						IInstance::log(L_DEBUG,M_RENDERMANAGER, "Bone \"%s\" : position = %f %f %f rotation = %f %f %f %f", 
									name.getString(), 
									vec[0],vec[1],vec[2],
									rot[0],rot[1],rot[2],rot[3]
									);
					}
				}
				else
				{
					IInstance::log(L_ERROR,M_RENDERMANAGER, "MeshBone name field is empty!");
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

ResultType RenderableOgreMeshBone::beginFieldFiring(const char* property, const Value& value)
{
	IInstance::getIInstance()->getRenderManager()->lock();

	switch(myType) {
		case OGRE_MESHBONE_ASSET:
			{
				if ( NULL == myBone )
				{
					IInstance::getIInstance()->getRenderManager()->unlock();
					return NOTENOUGHDATA;
				}

				if ( strcmp(property, "position") == 0 )
				{
					Vec3f vec(0,0,0);
					value.getValue(vec);
					// if it's not the default value
					if ( -1!=vec[0] && -1!=vec[1] && -1!=vec[2] )
					{
						myBone->setPosition(vec[0],vec[1],vec[2]);
					}
				}
				else if ( strcmp(property, "rotation") == 0 )
				{
					Rotation rot;
					value.getValue(rot);
					if ( -1!=rot[0] && -1!=rot[1] && -1!=rot[2] && -1!=rot[3] )
					{
						myBone->setOrientation(rot[3],rot[0],rot[1],rot[2]);
					}

				}
			}
			break;
	}

	IInstance::getIInstance()->getRenderManager()->unlock();
	return OK;
}
