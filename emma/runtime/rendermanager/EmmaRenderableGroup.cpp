/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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
#include "Emma.h"
#include "EmmaIInstance.h"
#include "EmmaRenderableGroup.h"
#include "EmmaRenderable.h"
#include "EmmaRenderManager.h"
#include "FusionIObject.h"
#include "FusionValue.h"
#include "EmmaBox3f.h"

#include "OgreStringConverter.h"

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableGroup::RenderableGroup(IObject* i, RenderManager* r) : 
myObject(i), 
mySceneNode(NULL),
mybPickable(false),
myParent(NULL),
myIsRoot(false)
{
	if ( NULL!=r && r->getOgreInstance() != NULL )
	{
		// then this is the root scene node
		mySceneNode = r->getOgreInstance()->getSceneManager()->getRootSceneNode();
		assert(mySceneNode);
	}
}

RenderableGroup::~RenderableGroup()
{
	//Ogre deletes this when root is deleted 
	mySceneNode = NULL;
}

ResultType
RenderableGroup::initialize()
{
	return OK;
}

ResultType RenderableGroup::finalize()
{
	delete this;
	return OK;
}


ResultType RenderableGroup::processAssets(Ogre::SceneNode* parent) 
{
	assert(NULL!=parent);
	assert(NULL==mySceneNode);

	Value val;
	if ( parent )
	{
		Vec3f vec(0,0,0);
		Rotation rot;
		if ( OK == myObject->getProperty("translation",val) )
		{
			// if no translation field, then it's a scene surface
			val.getValue(vec);
		}
		if ( OK == myObject->getProperty("rotation", val) )	{
			val.getValue(rot);
		}
		mySceneNode = parent->createChildSceneNode( 
			Ogre::StringConverter::toString((unsigned int)(this)),
			Ogre::Vector3( vec[0], vec[1], vec[2] ), 
			Ogre::Quaternion( Ogre::Radian(rot[3]), Ogre::Vector3(rot[0],rot[1],rot[2]) ) ); 
		assert(NULL!=mySceneNode);

		// if it has no parents, then disconnect this
		// BUT at this moment, the parents of the node may not have been set yet ....??
		// ALSO the protonode at the top does not have a parent but it has to be connected to the root RG
		// so the structure is actually:
		// root RG			 --> ogre root scene node
		// protonode RG      --> child of above
		// shape RG			 --> child of above
		// some random RG    --> scene node not connected to anything
		parent->removeChild(mySceneNode);
	}

	return OK;
}

bool
RenderableGroup::addChildRenderableGroup(IRenderableGroup* c)
{
	bool retValue = false;
	assert(c);
	assert(mySceneNode);
	Ogre::SceneNode* child = NULL;

	if ( mySceneNode && c )
	{
		child = (dynamic_cast<RenderableGroup*>(c))->getSceneNode();
		assert(child);
		mySceneNode->addChild(child);
		retValue = true;
		
		c->setParent(this);
	}
	return retValue;
}


IRenderableGroup*
RenderableGroup::createRenderableGroup(IInstance* i,IObject* obj)
{
	if (mySceneNode == NULL)
		return NULL;

	IInstance::getIInstance()->getRenderManager()->lock();

	assert(NULL!=mySceneNode);
	assert(NULL!=obj);
	assert(NULL!=i);

	RenderableGroup* temp = new RenderableGroup(obj);

	assert(NULL!=temp);

	if ( temp )
	{

		// this will create an Ogre SceneNode
		temp->processAssets(mySceneNode);

		IInstance::log(L_DEBUG,M_RENDERMANAGER, "RenderableGroup::createRenderableGroup");
	}

	IInstance::getIInstance()->getRenderManager()->unlock();

	return temp;
}


ResultType RenderableGroup::attach(IRenderable* r)
{
	ResultType ret = FAILED;

	IInstance::getIInstance()->getRenderManager()->lock();

	assert( NULL != r );
	//assert( NULL != (dynamic_cast<Renderable*>(r))->getUserObject() );
	assert(NULL!=mySceneNode);

	if ( r && mySceneNode && r->getMovableObject() )
	{
		Ogre::MovableObject* m = static_cast<Ogre::MovableObject*>(r->getMovableObject());

		assert( NULL!=m );

		if ( m )
		{
			
			if (r->getParent() != NULL)
			{

				assert(0);
				IInstance::log(L_ERROR,M_RENDERMANAGER, 
					"Object \"%s\" already has a parent! Attach failed.", m->getName().c_str() );
				return FAILED;
			}

			if ( m )
			{
				try {

					Ogre::MovableObject* mtemp = NULL;

					try {
						mtemp = mySceneNode->getAttachedObject( m->getName());
					}
					catch(Ogre::Exception&)
					{
						// ignore any exceptions
					}

					// only attach if it's not attached already
					if ( NULL == mtemp )
					{
						mySceneNode->attachObject( m );
					}
				}
				catch(Ogre::Exception& e)
				{
					IInstance::log(L_ERROR,M_RENDERMANAGER, "Object already attached! : e", e.getFullDescription().c_str() );
				}

				r->setParent(this);

				Value val;
				if ( OK == myObject->getProperty("pickable", val) )	{
					mybPickable = val.getBoolean();
				}

				// set the query mask on this entity according to the transformnode's pickable field
				m->setQueryFlags( (mybPickable) ? TRACKING_MASK : NOTRACKING_MASK );
				if ( mybPickable )
				{ 
					// now there is an object that should be tracked in the scene,
					// tell the ogre instance
					((RenderManager*)(IInstance::getIInstance()->getRenderManager()))->setPickable(mybPickable);
				}

				// apply the visible flag again
				// before attaching, it doesn't have an effect
				if ( OK == myObject->getProperty("visible",val) )
				{
					mySceneNode->setVisible(val.getBoolean(),true); // cascade is true
				}
			}
			ret = OK;
		}
	}
	IInstance::getIInstance()->getRenderManager()->unlock();
	return ret;
}

ResultType RenderableGroup::detach(IRenderable* r)
{
	ResultType ret = FAILED;

	IInstance::getIInstance()->getRenderManager()->lock();

	assert( NULL != r );
	//assert( NULL != (dynamic_cast<Renderable*>(r))->getUserObject() );
	assert(NULL!=mySceneNode);

	if ( r && mySceneNode && r->getMovableObject() )
	{
		Ogre::MovableObject* m = static_cast<Ogre::MovableObject*>(r->getMovableObject());

		assert( NULL!=m );

		if ( m )
		{
			try {
				mySceneNode->detachObject( m );
				ret = OK;
			}
			catch(Ogre::Exception& e)
			{
				IInstance::log(L_ERROR,M_RENDERMANAGER, "Object could not be detached! : e", e.getFullDescription().c_str() );
			}
		}
	}

	setParent(NULL);

	IInstance::getIInstance()->getRenderManager()->unlock();
	return ret;
}

ResultType RenderableGroup::beginFieldFiring(const char* property, const Value& value)
{
	assert(IInstance::getIInstance());
	assert(IInstance::getIInstance()->getRenderManager());
	IInstance::getIInstance()->getRenderManager()->lock();

#ifdef _DEBUG
	assert( mySceneNode->numAttachedObjects() >= 0 );
	//assert( mySceneNode->isInSceneGraph() );
#endif

	if ( NULL == mySceneNode )
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "RenderableGroup::beginFieldFiring: mySceneNode is NULL! Returning." );
		IInstance::getIInstance()->getRenderManager()->unlock();
		return NOTENOUGHDATA;
	}

	if ( strcmp(property, "translation") == 0 )
	{
		Vec3f vec;
		value.getValue(vec);
		mySceneNode->setPosition( vec[0], vec[1], vec[2] );	

	}
	else if ( strcmp(property, "rotation") == 0 )
	{
		Rotation v;
		value.getValue(v);
		//Sets the orientation of this node via quaternion parameters. 
		//float q[4];
		//rot.getValue(q);
		//mySceneNode->setOrientation( q[3], q[0], q[1], q[2] );		
		mySceneNode->setOrientation( Ogre::Quaternion( Ogre::Radian(v[3]), Ogre::Vector3(v[0],v[1],v[2]) ) );		
	}
	else if ( strcmp(property, "center") == 0 )
	{
		// ?? Ogre
	}
	else if ( strcmp(property, "scale") == 0 )
	{
		Vec3f vec;
		value.getValue(vec);
		mySceneNode->setScale( vec[0], vec[1], vec[2] );		
	}
	else if ( strcmp(property, "shininess") == 0 )
	{
		Rotation rot;
		value.getValue(rot);
		//TODO Ogre ??
		//mySceneNode->setOrientation( rot[0], rot[1], rot[2], rot[3] );		
	}
	else if ( strcmp(property, "visible") == 0 )
	{
		mySceneNode->setVisible(value.getBoolean(),true); // cascade is true
	}
	else if ( strcmp(property, "pickable") == 0 )
	{
		mybPickable  = value.getBoolean();

		if ( mySceneNode )
		{
			// get the attached objects of this renderable group
			uint16_t num = mySceneNode->numAttachedObjects();
			for ( uint16_t i=0; i<num; i++)
			{
				Ogre::MovableObject* m = mySceneNode->getAttachedObject(i);
				if ( m )
				{
					m->setQueryFlags( (mybPickable) ? TRACKING_MASK : NOTRACKING_MASK );

					// if there is at least one attached object
					if ( mybPickable )
					{ 
						// now there is an object that should be tracked in the scene,
						// tell the ogre instance
						((RenderManager*)(IInstance::getIInstance()->getRenderManager()))->setPickable(mybPickable);
					}
				}
			}
		}
	}

	IInstance::getIInstance()->getRenderManager()->unlock();

	return OK;
}

ResultType RenderableGroup::removeRenderableGroup(IRenderableGroup*p)
{
	assert(p);
	Ogre::SceneNode* parent = (dynamic_cast<RenderableGroup*>(p))->getSceneNode();
	assert(parent);
	parent->removeChild(mySceneNode);
	return Fusion::OK;
}

ResultType RenderableGroup::reparentRenderableGroup(IRenderableGroup*p)
{
	assert(mySceneNode);

	Ogre::SceneNode* newParent = NULL;

	if ( NULL != p )
	{
		newParent = (dynamic_cast<RenderableGroup*>(p))->getSceneNode();
		assert(newParent);
	}

	Ogre::Node* oldParent = mySceneNode->getParent();

	if ( oldParent )
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, 
			"Object already has a parent! Attach failed.");
		return FAILED;
	}

	// otherwise it's a scene node with multiple parents
	if ( newParent )
	{
		// this is a re-parenting
		newParent->addChild(mySceneNode);
	}
	return OK;
}
bool RenderableGroup::localToWorld(const Vec3f& localPos, Vec3f& worldPos)
{
	Ogre::SceneNode* sceneNode = mySceneNode;

	if (sceneNode != NULL) {
		uint16_t n = sceneNode->getNumWorldTransforms();
		if (n != 1) {
			return false;
		}

		Ogre::Matrix4 xform;
		sceneNode->getWorldTransforms(&xform);
		worldPos = (xform * Ogre::Vector3(localPos.getValue())).val;
		return true;
	}

    return false;
}

bool RenderableGroup::worldToLocal(const Vec3f& worldPos, Vec3f& localPos)
{
	Ogre::SceneNode* sceneNode = mySceneNode;

	if (sceneNode != NULL) {
		uint16_t n = sceneNode->getNumWorldTransforms();
		if (n != 1) {
			return false;
		}

		Ogre::Matrix4 xform;
		sceneNode->getWorldTransforms(&xform);
		localPos = (xform.inverse() * Ogre::Vector3(worldPos.getValue())).val;
		return true;
	}

    return false;
}
