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
#include "OgreRenderTarget.h"
#include "OgreRenderWindow.h"
#include "OgreMeshManager.h"

#include "EmmaRenderManager.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"
#include "EmmaOgreInstanceSceneSurface.h"
#include "FusionString.h"
#include "EmmaEvent.h"
#include "EmmaIInstance.h"
#include "FusionIObject.h"
#include "FusionEngine.h"
#include "FusionValue.h"
#include "EmmaNode.h"
#include "EmmaRenderableGroup.h"
#include "EmmaRenderable.h"
#include "EmmaRenderableMesh.h"
#include "EmmaRenderableMaterial.h"
#include "EmmaRenderableMaterialBuffer.h"
#include "EmmaRenderableOgreMaterialInline.h"
#include "EmmaRenderableOgreMeshInline.h"
#include "EmmaRenderableOgreParticleInline.h"
#include "EmmaRenderableOgreMeshAnimation.h"
#include "EmmaRenderableOgreMeshBone.h"
#include "EmmaRenderableOgreLight.h"
#include "EmmaRenderableOgreBackground.h"
#include "EmmaRenderableOgreCamera.h"

#include <OgreIteratorWrappers.h>
#include <OgreSceneManager.h>
#include <OgreCamera.h>

extern "C" {

	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		assert(NULL!=i);

		// Create a new instance of the rendermanager
		// and have it register itself with the instance
		Fusion::IObject* r = new Emma::RenderManager();
		r->initialize();
		return r;
	}

}

using namespace Emma;
using namespace Fusion;

OgreApplication* RenderManager::myOgreApp = NULL;

ResultType
RenderManager::initializeClass()
{
	return OK;
}

ResultType
RenderManager::finalizeClass()
{
	return OK;
}

RenderManager::RenderManager() :
myRootRenderableGroup(NULL),
mybPickable(false),
myMouseButtonDown(false)
{
}

RenderManager::~RenderManager()
{
}

ResultType
RenderManager::initialize()
{
	assert(NULL != IInstance::getIInstance());

	// RenderManager will register itself with the Instance for this thread
	IInstance* thisThreadsInstance = IInstance::getIInstance();

	assert(NULL!=thisThreadsInstance);

	//Tell this instance we are the render manager
	thisThreadsInstance->setRenderManager(this);

	thisThreadsInstance->registerEventHandler(Event::mask(SDL_MOUSEMOTION), this);
	thisThreadsInstance->registerEventHandler(Event::mask(SDL_MOUSEBUTTONDOWN), this);
	thisThreadsInstance->registerEventHandler(Event::mask(SDL_MOUSEBUTTONUP), this);
	thisThreadsInstance->registerInternalEventHandler(Event::mask(SDL_KEYDOWN), this);
	thisThreadsInstance->registerEventHandler(Event::mask(SDL_VIDEORESIZE), this);

	return OK;
}

ResultType RenderManager::finalize()
{
	IInstance* thisThreadsInstance = IInstance::getIInstance();
	if ( NULL!=thisThreadsInstance )
	{
		thisThreadsInstance->unregisterEventHandler(Event::mask(SDL_MOUSEMOTION), this);
		thisThreadsInstance->unregisterEventHandler(Event::mask(SDL_MOUSEBUTTONDOWN), this);
		thisThreadsInstance->unregisterEventHandler(Event::mask(SDL_MOUSEBUTTONUP), this);
		thisThreadsInstance->unregisterInternalEventHandler(Event::mask(SDL_KEYDOWN), this);
		thisThreadsInstance->unregisterEventHandler(Event::mask(SDL_VIDEORESIZE), this);
	}

	try
	{
		if ( myRootRenderableGroup )
		{
			myRootRenderableGroup->finalize();
			myRootRenderableGroup = NULL;
		}

		if ( getOgreInstance() )
		{
			if ( 0 == RenderManager::myOgreApp->destroyOgreInstance(this) )
			{
				// No instances left here
				RenderManager::myOgreApp->finalize();
				delete RenderManager::myOgreApp;
				RenderManager::myOgreApp = NULL;
			}
		}
	}
	catch( Ogre::Exception&)
	{
	}
	catch(...)
	{
		// catch everything
	}

	//Tell this instance we are going away
	IInstance::getIInstance()->setRenderManager(NULL);

	return OK;
}

IScene* RenderManager::createRootScene(IInstance* i,IWindow* w)
{
	lock();

	assert( NULL != w );

	IScene *result = NULL;
	if ( NULL == RenderManager::myOgreApp )
	{
		RenderManager::myOgreApp = new OgreApplication();
		assert(NULL!=RenderManager::myOgreApp);

		if ( NULL!=RenderManager::myOgreApp )
		{
			ResultType ret = RenderManager::myOgreApp->initialize();
			assert( OK == ret );
			if ( OK != ret ) return NULL;
			// first lock didn't work because ogreapp was not created yet
			lock();
		}
	}

	if ( NULL!=RenderManager::myOgreApp )
	{
		result = RenderManager::myOgreApp->createOgreInstance(i,w, this);
	}

	unlock();
	return result;
}

OgreInstance* RenderManager::getOgreInstance()
{
	assert(RenderManager::myOgreApp);
	return RenderManager::myOgreApp->getOgreInstance(this);
}

ResultType RenderManager::processEvent(IInstance* i,const Event& e)
{
	if ( mybPickable )
	{
		// see if there are any entities under the mouse now
		//XXX???What should be here?  --RSP
	}
	return OK;
}

ResultType RenderManager::setProperty(const Id& p, const Value& v)
{
    // set this property on the root Ogre instance
	return getOgreInstance()->setProperty(p,v);
}


// render the next frame
ResultType RenderManager::render(IInstance* i)
{
	ResultType ret = OK;

	if ( NULL != getOgreInstance() && 
		 OK   == getOgreInstance()->preRender() )
	{

		try
		{
			myOgreApp->getRoot()->renderOneFrame();
		}
		catch( Ogre::Exception&)
		{
			ret = FAILED;
		}
		catch(...)
		{
			// catch everything
			ret = FAILED;
		}

		getOgreInstance()->postRender();
	}
	return ret;
}

IRenderableGroup* RenderManager::getRootRenderableGroup()
{
	if ( NULL == myRootRenderableGroup )
	{
		myRootRenderableGroup = new RenderableGroup(NULL, this);
		assert(NULL!=myRootRenderableGroup);
		myRootRenderableGroup->setIsRoot(true);
	}

	return myRootRenderableGroup;
}

IRenderable* RenderManager::createRenderable(IInstance* i, IObject* obj, RenderableType t, IRenderable* parentRenderableOrRenderableGroup)
{
	lock();

	assert( i == IInstance::getIInstance() );

	setResourceGroupActive();

	String cwd = Basic::getcwd();
	Basic::setcwd( IInstance::getIInstance()->getRootFileBase() );

	IInstance::log(L_DEBUG,M_RENDERMANAGER, "RenderManager::createRenderable");

	IRenderable* temp = NULL;

	assert(NULL!=i);
	assert(NULL!=obj);

	switch ( t ) {
		case EMMA_MESH_ASSET :
			{
				temp = new RenderableMesh(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case EMMA_MATERIAL_ASSET :
			{
				temp = new RenderableMaterial(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case EMMA_MATERIALBUFFER_ASSET :
			{
				temp = new RenderableMaterialBuffer(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_MESHINLINE_ASSET :
			{
				temp = new RenderableOgreMeshInline(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_PARTICLEINLINE_ASSET :
			{
				temp = new RenderableOgreParticleInline(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_MESHANIMATION_ASSET :
			{
				temp = new RenderableOgreMeshAnimation(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_MESHBONE_ASSET :
			{
				temp = new RenderableOgreMeshBone(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_MATERIALINLINE_ASSET :
			{
				temp = new RenderableOgreMaterialInline(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_DIRECTIONALLIGHT_ASSET :
		case OGRE_POINTLIGHT_ASSET :
		case OGRE_SPOTLIGHT_ASSET :
			{
				temp = new RenderableOgreLight(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case EMMA_CAMERA_ASSET :
			{
				temp = new RenderableOgreCamera(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		case OGRE_BACKGROUNDINLINE_ASSET :
			{
				temp = new RenderableOgreBackground(obj,t,parentRenderableOrRenderableGroup);
			}
			break;
		default: 
			assert(false); 
			break;
	}

	try 
	{
		if ( temp )
		{
			// this will load ogre assets for ogre renderables
			temp->processAssets(this);

			// set the renderable pointer in Ogre object
			dynamic_cast<Renderable*>(temp)->setUserObject();
		}
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "RenderManager::createRenderable FAILED! : %hs", e.getFullDescription().c_str());
	}

	Basic::setcwd(cwd);

	unlock();

	return temp;
}

void RenderManager::setResourceGroupActive()
{
	if (getOgreInstance() != NULL) {
		// set the right resource group name for this instance or assets won't load
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME = 
			getOgreInstance()->getOgreResourceGroupName();
	}
}

String
RenderManager::getResourceGroupName()
{
	return getOgreInstance()->getOgreResourceGroupName().c_str();
}

void RenderManager::lock() 
{	
	if ( myOgreApp )
	{
		//assert(0==myOgreApp->getMutex()->getLockCount());
		myOgreApp->getMutex()->lock(); 
	}
}

void RenderManager::unlock() 
{	
	if ( myOgreApp )
	{
		//assert(1==myOgreApp->getMutex()->getLockCount());
		myOgreApp->getMutex()->unlock(); 
	}
}

IScene* RenderManager::createRenderToTexture(IInstance*i, IObject* object,IRenderableGroup* g,String& t)
{
	IScene* temp = NULL;
	
	assert(RenderManager::myOgreApp);
	assert(object);
	assert(i);
	assert(g);
	assert(!t.isEmpty());

	if ( NULL!=RenderManager::myOgreApp )
	{
		temp = RenderManager::myOgreApp->createOgreInstanceSceneSurface(i,getOgreInstance(),object,g,t);
	}

	return temp;
}

void RenderManager::saveScreenshotToFile(String name)
{
	if ( NULL!= getOgreInstance() )
	{
		lock();

		String cwd = Basic::getcwd();
		Basic::setcwd( IInstance::getIInstance()->getRootFileBase() );

		IInstance::log(L_INFO,M_RENDERMANAGER, "RenderManager : Saving screenshot to file.");

		getOgreInstance()->saveScreenshotToFile(name);

		Basic::setcwd(cwd);

		unlock();
	}
}

bool
RenderManager::handleEvent(const Event& event)
{
	bool retValue = true;
	switch(event.getEvent().type) 
	{
		case SDL_KEYDOWN:
			{
				switch ( event.getEvent().key.keysym.sym )
				{
				case SDLK_i :
					{
						saveScreenshotToFile(String(""));
					}
					break;
				case SDLK_p :
					{
					    Value p("sceneDetailLevel"), v(-1.0);
						setProperty( p, v );
						IInstance::log(L_INFO,M_RENDERMANAGER, "Key 'p' changed scene detail level");
					}
					break;
				case SDLK_MINUS :
					{
						const Ogre::RenderTarget::FrameStats& stats = 
							getOgreInstance()->getOgreWindow()->getStatistics();

						IInstance::log(L_INFO,M_RENDERMANAGER, "");
						IInstance::log(L_INFO,M_RENDERMANAGER, "Ogre statistics:");
						IInstance::log(L_INFO,M_RENDERMANAGER, "Triangle count  : %d", stats.triangleCount);
						IInstance::log(L_INFO,M_RENDERMANAGER, "Average FPS     : %f", stats.avgFPS);
						IInstance::log(L_INFO,M_RENDERMANAGER, "Last    FPS     : %f", stats.lastFPS);
						IInstance::log(L_INFO,M_RENDERMANAGER, "Best    FPS     : %f", stats.bestFPS);
						IInstance::log(L_INFO,M_RENDERMANAGER, "Worst   FPS     : %f", stats.worstFPS);
						IInstance::log(L_INFO,M_RENDERMANAGER, "Best  FrameTime : %ld ms", stats.bestFrameTime);
						IInstance::log(L_INFO,M_RENDERMANAGER, "Worst FrameTime : %ld ms", stats.worstFrameTime);
						IInstance::log(L_INFO,M_RENDERMANAGER, "");
					}
					break;
				case SDLK_9 :
					{
						IRenderableGroup* rg = getRootRenderableGroup();
						if ( rg )
						{
							Ogre::SceneNode* sn = dynamic_cast<RenderableGroup*>(rg)->getSceneNode();
							sn->showBoundingBox( !sn->getShowBoundingBox() );
							IInstance::log(L_INFO,M_RENDERMANAGER, "Key '9' toggled bounding box display");
						}
					}
					break;
				case SDLK_8 :
					{
						Ogre::ViewPoint vp = getOgreInstance()->getSceneManager()->getSuggestedViewpoint();
						IInstance::log(L_INFO,M_RENDERMANAGER, "Suggested viewpoint:");
						IInstance::log(L_INFO,M_RENDERMANAGER, "position(x,y,z)      = %lf %lf %lf",vp.position.x,vp.position.y,vp.position.z);
						IInstance::log(L_INFO,M_RENDERMANAGER, "orientation(x,y,z,w) = %lf %lf %lf %lf",									
									vp.orientation.x,vp.orientation.y,vp.orientation.z,vp.orientation.w);
						break;
					}
				case SDLK_7 :
					{
						Ogre::SceneManager::CameraIterator cIter = getOgreInstance()->getSceneManager()->getCameraIterator();

						Ogre::Camera* c = cIter.getNext();
						const Ogre::Vector3 position = c->getPosition();
						const Ogre::Quaternion orientation = c->getOrientation();

						IInstance::log(L_INFO,M_RENDERMANAGER, "Current viewpoint:");
						IInstance::log(L_INFO,M_RENDERMANAGER, "position %lf %lf %lf",
								position[0], position[1], position[2]);
						IInstance::log(L_INFO,M_RENDERMANAGER, "orientation %lf %lf %lf %lf",									
								orientation.x,orientation.y,orientation.z,orientation.w);
						break;
					}
				}		
			}
			break;
		case SDL_VIDEORESIZE:
			{
				if ( getOgreInstance() )
				{
					getOgreInstance()->windowMovedOrResized(event);
					retValue = true;
				}
			}
			break;
		case SDL_MOUSEMOTION:
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP:
			{
				retValue = _handleMouseEvent(event);
			}
			break;
	}
	return retValue;
}


bool
RenderManager::_handleMouseEvent(const Event& event)
{
	bool retValue = true;

	// if there is anything to track
	if ( mybPickable )
	{
		myCurrentHitNodes.clear();

		//TrackingEventType t = MOUSE_NONE;
		String s = "NONE";

		Ogre::Real x=0;
		Ogre::Real y=0;

		switch(event.getEvent().type) 
		{
		case SDL_MOUSEMOTION:
			{
				//t = ( myMouseButtonDown ) ? MOUSE_OVERBUTTONDOWNMOVED : MOUSE_OVERMOVED;
				s = ( myMouseButtonDown ) ? "OVERBUTTONDOWNMOVED" : "OVERMOVED";

				x = event.getEvent().motion.x;
				y = event.getEvent().motion.y;
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			{
				myMouseButtonDown = true;
				//t = MOUSE_OVERBUTTONDOWN;
				if ( event.getEvent().button.button == SDL_BUTTON_LEFT )
				{
					s = "OVERBUTTONDOWN";
				}
				else if ( event.getEvent().button.button == SDL_BUTTON_RIGHT )
				{
					s = "OVERRBUTTONDOWN";
				}
				else if ( event.getEvent().button.button == SDL_BUTTON_MIDDLE )
				{
					s = "OVERMBUTTONDOWN";
				}
				else
				{
					assert(false);
				}
				x = event.getEvent().button.x;
				y = event.getEvent().button.y;
			}
			break;
		case SDL_MOUSEBUTTONUP:
			{
				myMouseButtonDown = false;
				//t = MOUSE_OVERBUTTONUP;
				if ( event.getEvent().button.button == SDL_BUTTON_LEFT )
				{
					s = "OVERBUTTONUP";
				}
				else if ( event.getEvent().button.button == SDL_BUTTON_RIGHT )
				{
					s = "OVERRBUTTONUP";
				}
				else if ( event.getEvent().button.button == SDL_BUTTON_MIDDLE )
				{
					s = "OVERMBUTTONUP";
				}
				else
				{
					assert(false);
				}
				x = event.getEvent().button.x;
				y = event.getEvent().button.y;
			}
			break;
		}

#ifdef _DEBUG
//		IInstance::log(L_WARNING,M_RENDERMANAGER, L"mouse at %lf, %lf", x, y );
#endif
		if ( getOgreInstance() && NULL != getOgreInstance()->getCamera() )
		{
			//get Node Under Mouse
			Ogre::RaySceneQueryResult& r = getOgreInstance()->executeRaySceneQuery(x,y);

			Ogre::RaySceneQueryResult::iterator it=NULL;
			Ogre::MovableObject *m = NULL;

			for (it = r.begin( ); it != r.end( ); it++)
			{
				if (it->movable)
				{
					m = it->movable;

					//IInstance::log(L_WARNING,M_RENDERMANAGER, L"hit something !" );

					// get this object's userobject, which is a renderable
					Renderable* r = dynamic_cast<Renderable*>(m->getUserObject());

					assert(r);

					Node*	node = dynamic_cast<Node*>(r->getIObject());

					assert(node);

					// get the parent IRenderableGroup of this Renderable
					// and then get the Emma Object pointer of that RenderableGroup
					IObject* parent = r->getParent()->getObject();

					assert(parent);
					// get the node's current field value to
					// understand if this has to be ENTERED or EXITED
					Value val;
					parent->getProperty("pickEvent",val);
					String c = val.getString();

					// the event for this field may be different depending on the previous value
					String sf = s;
					if ( c == "" || c == "NONE" || c == "EXITED" )
					{
						if ( s == "OVERMOVED" )
						{
							sf = "ENTERED";
						}
					}

					parent->setProperty("pickEvent",sf);

					myLastHitNodes.removeItem(parent);

					myCurrentHitNodes.append(parent);

					Value valPickTransparent;
					if ( OK == parent->getProperty("pickTransparent", valPickTransparent) )	
					{
						if (!(valPickTransparent.getBoolean()))
						{
							// pick is not transparent for this object
							// so do not continue with the processing of the other elements in the pick list
							break;
						}
					}

				}
			}

			// if there are remaining nodes in myLastHitNodes, call "EXITED" on them !
			for ( uint32_t i=0; i<myLastHitNodes.getNum(); i++ )
			{
				myLastHitNodes[i]->setProperty("pickEvent","EXITED");
			}
			myLastHitNodes.clear();
		}

		myLastHitNodes = myCurrentHitNodes;

		// DO NOT ABORT EVENT CASCADE retValue = false;
	}
	return retValue;
}


void*
RenderManager::getMeshInfo(String filename)
{
	Ogre::Mesh* mesh = NULL;

	try
	{
        mesh = (Ogre::Mesh*)Ogre::MeshManager::getSingleton().create(filename, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME).getPointer();
		//mesh->setVertexBufferPolicy(Ogre::vertexBufferUsage, Ogre::vertexBufferShadowed);
		//mesh->setIndexBufferPolicy(Ogre::indexBufferUsage, Ogre::indexBufferShadowed);
        mesh->load();
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Mesh \"%s\" could not be loaded! : %hs",filename.c_str(), e.getFullDescription().c_str());
	}

	return (void*)mesh;
}

RendererType
RenderManager::getRendererType() const
{
	return myOgreApp ? myOgreApp->getRendererType() : EMMA_NULL;
}

