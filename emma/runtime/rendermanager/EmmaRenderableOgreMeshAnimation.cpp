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

#include "EmmaRenderableOgreMeshAnimation.h"
#include "EmmaIInstance.h"
#include "EmmaRenderManager.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreEntity.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreMeshAnimation::RenderableOgreMeshAnimation(IObject* i,RenderableType t,IRenderable* p) : 
RenderableOgre(i,t,p), 
myAnimState(NULL)
{
}

RenderableOgreMeshAnimation::~RenderableOgreMeshAnimation()
{
}

ResultType RenderableOgreMeshAnimation::processAssets(RenderManager* r)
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
	case OGRE_MESHANIMATION_ASSET:
		{
			// Handle Animation State initialization
			assert(NULL==myAnimState);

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

					//assert(e);

					if ( e )
					{
						try {
							myAnimState = e->getAnimationState(Ogre::String(name));
						}
						catch(Ogre::Exception& e)
						{
							IInstance::log(L_ERROR,M_RENDERMANAGER, "Animation \"%s\" not found! .skeleton is missing or animation name not found in .skeleton file : %hs", name.getString(), e.getFullDescription().c_str() );
							return FAILED;
						}
					}
					else
					{
						return FAILED;
					}						
					assert(myAnimState);

					if ( myAnimState )
					{
						// handle enabled
						Value value;
						myObject->getProperty("enabled",value);
						myAnimState->setEnabled(value.getBoolean());

						myObject->getProperty("length",value);
						if ( 0.0 == value.getNumber() )
						{
							// set it from Ogre
							myObject->setProperty("length",		myAnimState->getLength());
						}
						else
						{
							// set ogre from emma
							myAnimState->setLength( value.getNumber() );
						}

						// loop
						myObject->getProperty("loop",value);
						myAnimState->setLoop( value.getBoolean() );

						// position
						myObject->getProperty("position", value);
						myAnimState->addTime( value.getNumber() );

						// weight
						myObject->getProperty("weight",value);
						myAnimState->setWeight(value.getNumber());

						IInstance::log(L_DEBUG,M_RENDERMANAGER, "Animation \"%s\" : length = %f weight = %f loop = %d enabled = %d", 
									name.getString(), 
									myAnimState->getLength(), 
									value.getNumber(), 
									myAnimState->getLoop(),
									myAnimState->getEnabled() );
					}
				}
				else
				{
					IInstance::log(L_ERROR,M_RENDERMANAGER, "MeshAnimation name field is empty!");
					//assert(false);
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

ResultType RenderableOgreMeshAnimation::beginFieldFiring(const char* property, const Value& value)
{
	IInstance::getIInstance()->getRenderManager()->lock();

	switch(myType) {
		case OGRE_MESHANIMATION_ASSET:
			{
				if ( NULL == myAnimState )
				{
					IInstance::getIInstance()->getRenderManager()->unlock();
					return NOTENOUGHDATA;
				}

				if ( strcmp(property, "position") == 0 ){
					Value oldPos;
					myObject->getProperty("position",oldPos);
					Value length;
					myObject->getProperty("length",length);

					double fragment = ( value.getNumber()>oldPos.getNumber() ) ? (value.getNumber()-oldPos.getNumber()) : (value.getNumber()+(1.0f-oldPos.getNumber()) );
					
					//IInstance::log(L_INFO,M_RENDERMANAGER, L"Timer old=%lf new=%lf length=%lf addTime=%lf",	oldPos.getNumber(),value.getNumber(),length.getNumber(),length.getNumber() * fragment	);

					myAnimState->addTime( length.getNumber() * fragment );
				}
				else if ( strcmp(property, "weight") == 0 ){
					Value value;
					myObject->getProperty("weight",value);

					//IInstance::log(L_INFO,M_RENDERMANAGER, "Animation \"%s\" weight = %lf",
					//	myAnimState->getAnimationName().c_str(), 
					//	value.getNumber());
					myAnimState->setWeight( value.getNumber() );
				}
				else if ( strcmp(property, "enabled") == 0 ){
					myAnimState->setEnabled(value.getBoolean());
				}
			}
			break;
	}

	IInstance::getIInstance()->getRenderManager()->unlock();
	return OK;
}
