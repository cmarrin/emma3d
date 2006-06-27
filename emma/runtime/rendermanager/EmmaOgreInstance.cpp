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
#include "EmmaOgreInstance.h"
#include "EmmaRenderManager.h"
#include "FusionBasic.h"
#include "EmmaIInstance.h"
#include "FusionValue.h"
#include "EmmaRenderableGroup.h"
#include "EmmaRenderableOgreCamera.h"

#include "OgreRenderSystem.h"
#include "OgreRenderWindow.h"
#include "OgreStringConverter.h"
#include "OgreCamera.h"
#include <OgreMaterialManager.h> 

using namespace Emma;
using namespace Fusion;

void OgreInstance::postRender()
{
	myWindow->setActive(false);
	myWindow->setAutoUpdated(false);

	// One thread at a time
	//assert(1==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->unlock();
}

ResultType OgreInstance::preRender()
{
	if ( NULL == myWindow )
	{
		return FAILED;
	}
	// One thread at a time
	//assert(0==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->lock();

	Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME = myOgreResourceGroupName;

	myWindow->setActive(true);
	myWindow->setAutoUpdated(true);

	return OK;
}


OgreInstance::OgreInstance(Ogre::Root* r, IInstance* i, IWindow* w) :
	myRoot(r),
	myIInstance(i),
	myIWindow(w),
	mySceneManager(NULL),
	myWindow(NULL),
	myCamera(NULL),
	myAmbientColor(0.5,0.5,0.5),
	myBackgroundColor(0,0,0),
	myOgreApp(NULL),
	myRaySceneQuery(NULL),
	mySceneType(Ogre::ST_GENERIC)
{
}

/// Standard destructor
OgreInstance::~OgreInstance()
{
}


void OgreInstance::createViewport(RenderableOgreCamera* c)
{
	assert(c);
	assert(myWindow);
	myCamera = c;

	Ogre::Viewport* vp = myWindow->addViewport(c->getOgreCamera());

	myCamera->setWindowAspectRatio(
		Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight()));
	vp->setBackgroundColour(Ogre::ColourValue(myBackgroundColor[0],myBackgroundColor[1],myBackgroundColor[2]));
	vp->setOverlaysEnabled(false);

//	IInstance::getIInstance()->processEvent(Event(CAMERABOUND, IInstance::getIInstance()->getCurrentTime()));

	// now, if there is world geometry waiting to be set, set i
	if ( myWorldGeometryUrl.length() > 0 )
	{
		_setWorldGeometry(myWorldGeometryUrl);
		myWorldGeometryUrl.empty();
	}
}

void OgreInstance::windowMovedOrResized(const Event& e) 
{
	if ( NULL != myWindow && NULL != myCamera )
	{
		// One thread at a time
		myOgreApp->getMutex()->lock();

		// Tell Ogre to resize the rendering buffers
		myWindow->windowMovedOrResized();

		// Adjust camera's aspect ratio, too 
		if ( NULL != myCamera && 0 != myIWindow->getHeight() )
		{
			myCamera->setWindowAspectRatio((Ogre::Real)myIWindow->getWidth() / (Ogre::Real)myIWindow->getHeight()); 
		}

		// One thread at a time
		myOgreApp->getMutex()->unlock();
	}
}

ResultType OgreInstance::initialize(OgreApplication* app)
{
	ResultType ret = OK;

	assert(app);
	myOgreApp = app;

	// One thread at a time
	myOgreApp->getMutex()->lock();


	double t = IInstance::getIInstance()->getCurrentTime();

	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Setting Ogre Renderer");

	if ( OK != _createWindow() ) 
	{
		//assert(1==myOgreApp->getMutex()->getLockCount());
		myOgreApp->getMutex()->unlock();
		return FAILED;
	}

	// add the render target listener
	// this is not so useful for us
	//myWindow->addListener(&myRenderTargetListener);

	// Set default mipmap level (NB some APIs ignore this)
	Ogre::TextureManager::getSingleton().setDefaultNumMipmaps(5);

	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Setting Ogre Scene Manager");
	
	// create a scene manager for this instance

	//The following has problems with multiple instances...
	{
		Value rootValue;
		if ( IInstance::getIInstance()->getRoot(rootValue) )
		{
			Value val;
			rootValue.getObject()->getProperty("sceneManagerType", val);
			
			// set mySceneManagerType
			String s = val.getString();

			if ( s == "GENERIC" )
			{
				mySceneType = Ogre::ST_GENERIC;
			}
			else if ( s == "EXTERIOR_CLOSE" )
			{
				mySceneType = Ogre::ST_EXTERIOR_CLOSE;
			}
			else if ( s == "EXTERIOR_FAR" )
			{
				mySceneType = Ogre::ST_EXTERIOR_FAR;
			}
			else if ( s == "EXTERIOR_REAL_FAR" )
			{
				mySceneType = Ogre::ST_EXTERIOR_REAL_FAR;
			}
			else if ( s == "INTERIOR" )
			{
				mySceneType = Ogre::ST_INTERIOR;
			}
			else
			{
				IInstance::log(L_WARNING,M_RENDERMANAGER,"Unknown sceneManagerType \"%s\"! Using GENERIC instead.",s.getString() );
				mySceneType = Ogre::ST_GENERIC;
			}
		}
	}

	/*
	switch (mySceneType) 
	{
	case Ogre::ST_GENERIC :
				mySceneManager = new Ogre::SceneManager();
				break;
	case Ogre::ST_EXTERIOR_CLOSE :
	case Ogre::ST_EXTERIOR_FAR :
	case Ogre::ST_EXTERIOR_REAL_FAR :
				//mySceneManager = new Ogre::OctreeSceneManager();
				try { 
					myRoot->loadPlugin("Plugin_OctreeSceneManager.dll");  
				} 
				catch(Ogre::Exception& e) { 
					IInstance::log(L_WARNING,M_RENDERMANAGER,"Unable to load the Octree Scene Manager : %hs",e.getFullDescription().c_str()); 
					ret = FAILED;
				}
				if ( FAILED != ret )
				{
					mySceneManager = myRoot->getSceneManager(mySceneType);
				}
				break;
	case Ogre::ST_INTERIOR :
				//mySceneManager = new Ogre::BSPSceneManager();
				try { 
					myRoot->loadPlugin("Plugin_BSPSceneManager.dll");  
				} 
				catch(Ogre::Exception& e) { 
					IInstance::log(L_WARNING,M_RENDERMANAGER,"Unable to load the BSP Scene Manager : %hs",e.getFullDescription().c_str()); 
					ret = FAILED;
				}
				if ( FAILED != ret )
				{
					mySceneManager = myRoot->getSceneManager(mySceneType);
				}
				break;
	default:
				assert(false);
	}*/
	mySceneManager = Ogre::Root::getSingleton().createSceneManager(mySceneType);

	// we cannot use the plugin mechanism because it would return the same
	// scene manager for different instances

	assert(NULL!=mySceneManager);

	mySceneManager->_setDestinationRenderSystem(Ogre::Root::getSingleton().getRenderSystem());

	// now set the root path for this asset in the ogre resource manager
	const String root = IInstance::getIInstance()->getRootFileBase();

	myOgreResourceGroupName = Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this));

	// Still do this in case there is a reference from a material to an image file
	Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
														Ogre::String(root),	
														( root.getSubString( 0, 3) == "http" ) ? "Http" : "FileSystem", 
														myOgreResourceGroupName ); 
	
	Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME = myOgreResourceGroupName;

	// Create materials that will be used by Emma manual meshes
	// this will be used by meshes that have vertex colors specified
	assert( myVertexColorMaterial.isNull() );
	myVertexColorMaterial = Ogre::MaterialManager::getSingleton().create( myOgreResourceGroupName+"VertexColor",myOgreResourceGroupName);
	//     enum TrackVertexColourEnum {
	// TVC_NONE        = 0x0,
	// TVC_AMBIENT     = 0x1,        
	// TVC_DIFFUSE     = 0x2,
	// TVC_SPECULAR    = 0x4,
	// TVC_EMISSIVE    = 0x8
	myVertexColorMaterial.getPointer()->getTechnique(0)->getPass(0)->setVertexColourTracking( Ogre::TVC_AMBIENT | Ogre::TVC_DIFFUSE );
	
	// Hardware culling modes based on vertex winding.
	// This setting applies to how the hardware API culls triangles it is sent.
	// Enumeration values:
    // CULL_NONE 	Hardware never culls triangles and renders everything it receives.
    // CULL_CLOCKWISE 	Hardware culls triangles whose vertices are listed clockwise in the view (default).
    // CULL_ANTICLOCKWISE 	Hardware culls triangles whose vertices are listed anticlockwise in the view.	

	//this disables culling
	//myVertexColorMaterial.getPointer()->getTechnique(0)->getPass(0)->setCullingMode( Ogre::CULL_NONE );

	// Create the scene
	// Set ambient light
	mySceneManager->setAmbientLight(Ogre::ColourValue(myAmbientColor[0], myAmbientColor[1],myAmbientColor[2]));

	//_createFrameListener();

	myWindow->setActive(true);

	//Sets whether this target should be automatically updated if Ogre's rendering loop or Root::_updateAllRenderTargets is being used. 
	myWindow->setAutoUpdated(true);

	t = IInstance::getIInstance()->getCurrentTime() - t;
	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Ogre instance initialization took %lf seconds",t);


	const Ogre::RenderSystemCapabilities* caps = myRoot->getRenderSystem()->getCapabilities();
	if (!caps->hasCapability(Ogre::RSC_VERTEX_PROGRAM)
		|| !(caps->hasCapability(Ogre::RSC_FRAGMENT_PROGRAM)))
	{
		IInstance::log(L_WARNING,M_RENDERMANAGER,"Your card does not support vertex and fragment programs");
	}

	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Max vertex program version: %s", caps->getMaxVertexProgramVersion().c_str());
	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Max fragment program version: %s", caps->getMaxFragmentProgramVersion().c_str());

	// this will come with Dagon, next version of Ogre
	//if (caps->numMultiRenderTargets()<2)
	//{
	//	IInstance::log(L_WARNING,M_RENDERMANAGER,L"Your card does not support more than one simulataneous render targets");
	//}

	// One thread at a time
	//assert(1==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->unlock();

	return ret;
}

ResultType OgreInstance::finalize()
{
	// One thread at a time
	//assert(0==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->lock();

	if ( myRoot && myWindow )
	{
		myWindow->removeAllViewports();

		myRoot->detachRenderTarget(myWindow);

		// remove the render window
		//Ogre::RenderSystem* s = myRoot->getRenderSystem();
		//s->destroyRenderTarget( myWindow->getName() );
		
		myWindow->setActive(false);
		myWindow->destroy();
		
		// the render window HAS TO BE deleted after the Ogre root
		// Ogre root still tries to access the D3D9Device while shutting down
		// and the render window deletes the D3D9Device
		// so tell the OgreApp object to delete this window after it shuts down the root
		delete myWindow;

		myWindow = NULL;
    }

	//assert(NULL!=mySceneManager);
	if ( NULL!=mySceneManager && Ogre::ST_GENERIC == mySceneType )
	{
		//TODO !!! 
		delete mySceneManager;
		mySceneManager = NULL;
	}

	// One thread at a time
	//assert(1==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->unlock();

	return OK;
}

ResultType  OgreInstance::_createWindow()
{
	//SetExternalWindowHandle and friends have been removed. The way to do this is now
	//http://www.ogre3d.org/wiki/index.php/AzathothNotes#RenderSystem_Changes
	Ogre::NameValuePairList misc;
	misc["externalWindowHandle"] = Ogre::StringConverter::toString( (unsigned int)(myIWindow->getHandle()) );

	misc["vsync"] = "true";

	misc["FSAA"] = "0";

	char strName[64];
	sprintf(strName,"Emma:%d ",Basic::getCurrentThreadId());

	assert( NULL != myRoot );

	try 
	{
		myWindow = myRoot->createRenderWindow(strName, myIWindow->getWidth(), myIWindow->getHeight(), false, &misc);
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Could not create Render Window! \"%hs\"", e.getFullDescription().c_str());
		return FAILED;
	}

	//myWindow->addListener(&myEmmaRenderWindowListener);

	return OK;
}

ResultType OgreInstance::_createFrameListener()
{
	//myFrameListener= new OgreFrameListener(myWindow, myCamera); //, true, true );
	
	//myFrameListener->showDebugOverlay(true);
	
	//myRoot->addFrameListener(myFrameListener);
	
	return OK;
}

ResultType  OgreInstance::_destroyScene()
{
	return OK;
}

ResultType OgreInstance::setProperty(const Id& p, const Value& v)
{
	if ( !strcmp(p.getBuffer(),"shadowTechnique") )
	{

		Ogre::ShadowTechnique s = Ogre::SHADOWTYPE_NONE;
		/*
			An enumeration of broad shadow techniques.
			Enumeration values:
				SHADOWTYPE_NONE 	No shadows.
				SHADOWTYPE_STENCIL_MODULATIVE 	Stencil shadow technique which renders all shadow volumes as a modulation after all the non-transparent areas have been rendered.
				This technique is considerably less fillrate intensive than the additive stencil shadow approach when there are multiple lights, but is not an accurate model.
				SHADOWTYPE_STENCIL_ADDITIVE 	Stencil shadow technique which renders each light as a separate additive pass to the scene.
				This technique can be very fillrate intensive because it requires at least 2 passes of the entire scene, more if there are multiple lights. However, it is a more accurate model than the modulative stencil approach and this is especially apparant when using coloured lights or bump mapping.
				SHADOWTYPE_TEXTURE_MODULATIVE 	Texture-based shadow technique which involves a monochrome render-to-texture of the shadow caster and a projection of that texture onto the shadow receivers as a modulative pass.
		*/
		if ( v.getString() == "SHADOWTYPE_NONE" )
		{
			s = Ogre::SHADOWTYPE_NONE;
		}
		else if ( v.getString() == "SHADOWTYPE_STENCIL_MODULATIVE" )
		{
			s = Ogre::SHADOWTYPE_STENCIL_MODULATIVE;
		}
		else if ( v.getString() == "SHADOWTYPE_STENCIL_ADDITIVE" )
		{
			s = Ogre::SHADOWTYPE_STENCIL_ADDITIVE;
		}
		else if ( v.getString() == "SHADOWTYPE_TEXTURE_MODULATIVE" )
		{
			s = Ogre::SHADOWTYPE_TEXTURE_MODULATIVE;
		}
		else
		{
			IInstance::getIInstance()->log(L_ERROR,M_RENDERMANAGER,"ShadowTechnique \"%s\" is not recognized!",v.getString().getString());
		}

		IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set ShadowTechnique to \"%s\"",v.getString().getString());

		assert(mySceneManager);
		if ( mySceneManager )
		{
			mySceneManager->setShadowTechnique(s);
		}
	}
	else if ( !strcmp(p.getBuffer(),"sceneDetailLevel") )
	{
		// if v is -1, rotate through rasterization modes
		if ( -1.0 == v.getNumber() )
		{
			Ogre::Camera *ogreCamera = myCamera->getOgreCamera();
			assert( NULL != ogreCamera );
			Ogre::PolygonMode d = (Ogre::PolygonMode)( ( (int)(ogreCamera->getPolygonMode ()) + 1 < 3 ) ? 
				(int)(ogreCamera->getPolygonMode ()) + 1 : 0 );
			ogreCamera->setPolygonMode(d);
		}

	}
	else if ( !strcmp(p.getBuffer(),"shadingModel") )
	{
		Ogre::ShadeOptions s = Ogre::SO_GOURAUD;
		/*
		SO_FLAT 	
		SO_GOURAUD 	
		SO_PHONG 
		*/
		if ( v.getString() == "FLAT" )
		{
			s = Ogre::SO_FLAT;
		}
		else if ( v.getString() == "GOURAUD" )
		{
			s = Ogre::SO_GOURAUD;
		}
		else if ( v.getString() == "PHONG" )
		{
			s = Ogre::SO_PHONG;
		}
		else
		{
			IInstance::getIInstance()->log(L_ERROR,M_RENDERMANAGER,"ShadingModel \"%s\" is not recognized!",v.getString().getString());
		}

		IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set ShadingModel to \"%s\"",v.getString().getString());

		Ogre::Root::getSingleton().getRenderSystem()->setShadingType(s);
	}
	//		field	SFColor3f			backgroundColor black
	else if ( !strcmp(p.getBuffer(),"backgroundColor") )
	{
		Color3f c;
		if ( v.getValue(c) )
		{
			myBackgroundColor = c;
			if ( NULL != myCamera && NULL != myCamera->getOgreCamera() && NULL != myCamera->getOgreCamera()->getViewport() )
			{
				myCamera->getOgreCamera()->getViewport()->setBackgroundColour(Ogre::ColourValue(myBackgroundColor[0], myBackgroundColor[1],myBackgroundColor[2]));
			}
		}
	}
	//		field	SFColor3f			ambientColor	0.5,0.5,0.5
	else if ( !strcmp(p.getBuffer(),"ambientColor") )
	{
		Color3f c;
		if ( v.getValue(c) )
		{
			myAmbientColor = c;
			if ( mySceneManager )
			{
				mySceneManager->setAmbientLight(Ogre::ColourValue(myAmbientColor[0], myAmbientColor[1],myAmbientColor[2]));
			}
		}
	}
	//		field	SFBoolean			headlight		true
	else if ( !strcmp(p.getBuffer(),"headlight") )
	{
	}
	else if ( !strcmp(p.getBuffer(),"fogMode") )
	{
		Ogre::FogMode s = Ogre::FOG_NONE;
		/*
			FOG_NONE 	No fog.
			FOG_EXP 	Fog density increases exponentially from the camera (fog = 1/e^(distance * density)).
			FOG_EXP2 	Fog density increases at the square of FOG_EXP, i.e. even quicker (fog = 1/e^(distance * density)^2).
			FOG_LINEAR 	Fog density increases linearly between the start and end distances.		
		*/

		if ( v.getString() == "FOG_NONE" )
		{
			s = Ogre::FOG_NONE;
		}
		else if ( v.getString() == "FOG_EXP" )
		{
			s = Ogre::FOG_EXP;
		}
		else if ( v.getString() == "FOG_EXP2" )
		{
			s = Ogre::FOG_EXP2;
		}
		else if ( v.getString() == "FOG_LINEAR" )
		{
			s = Ogre::FOG_LINEAR;
		}
		else
		{
			IInstance::getIInstance()->log(L_ERROR,M_RENDERMANAGER,"Fog mode \"%s\" is not recognized!",v.getString().getString());
		}
		IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set Fog mode to \"%s\"",v.getString().getString());

		mySceneManager->setFog(s);
	}
	else if ( !strcmp(p.getBuffer(),"fogColor") )
	{
		Color3f c;
		if ( v.getValue(c) )
		{
			mySceneManager->setFog( mySceneManager->getFogMode(), Ogre::ColourValue(c[0],c[1],c[2]) );
			IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set Fog color to %f %f %f",c[0],c[1],c[2]);
		}
	}
	else if ( !strcmp(p.getBuffer(),"expDensity") )
	{
		mySceneManager->setFog( mySceneManager->getFogMode(), mySceneManager->getFogColour(), v.getNumber() );
		IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set Fog exponential density to %f",v.getNumber());
	}	
	else if ( !strcmp(p.getBuffer(),"linearStart") )
	{
		mySceneManager->setFog( mySceneManager->getFogMode(), mySceneManager->getFogColour(), mySceneManager->getFogDensity(), v.getNumber() );
		IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set Fog linear start to %f",v.getNumber());
	}	
	else if ( !strcmp(p.getBuffer(),"linearEnd") )
	{
		mySceneManager->setFog( mySceneManager->getFogMode(), mySceneManager->getFogColour(), mySceneManager->getFogDensity(), mySceneManager->getFogStart(), v.getNumber() );
		IInstance::getIInstance()->log(L_INFO,M_RENDERMANAGER,"Set Fog linear end to %f",v.getNumber());
	}	
	else if ( !strcmp(p.getBuffer(),"worldGeometry") )
	{
		// set the world resource group name
		Ogre::ResourceGroupManager::getSingleton().setWorldResourceGroupName(Ogre::String(IInstance::getIInstance()->getRenderManager()->getResourceGroupName()));

		String name = v.getString();

		// resolve the url, and then tell Ogre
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


		if ( NULL == myCamera )
		{
			// camera not created yet, cache the name and continue
			myWorldGeometryUrl = Ogre::String(url);
		}
		else
		{
			_setWorldGeometry( Ogre::String(url) );
		}

	}
	else if ( !strcmp(p.getBuffer(),"__camera") )
	{
		// myCamera should be NULL, otherwise this should not be called
		assert(NULL==myCamera);
		// means there is nothing renderable in the scene, create a dummy camera
		// and a dummy viewport
		Ogre::Camera* pCamera = mySceneManager->createCamera(
										Ogre::String("Emma") +
										Ogre::StringConverter::toString(Basic::getCurrentThreadId() ) );
		Ogre::Viewport* vp = myWindow->addViewport(pCamera);
		pCamera->setAspectRatio(Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight()));
		vp->setBackgroundColour(Ogre::ColourValue(myBackgroundColor[0],myBackgroundColor[1],myBackgroundColor[2]));
		vp->setOverlaysEnabled(false);
	}
	return OK;
}

ResultType OgreInstance::_setWorldGeometry(Ogre::String& url)
{
	assert( NULL != myCamera );
	try 
	{
		mySceneManager -> setWorldGeometry( url );
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Path %s\" could not be found! Or world geometry needs another type of scene manager! : %s", url.c_str(), e.getFullDescription().c_str() );
		return FAILED;
	}
	return OK;
}

void OgreInstance::saveScreenshotToFile(String name)
{
	if ( myWindow )
	{
		if ( name == "" )
		{
			myWindow->writeContentsToTimestampedFile("Emma",".jpg");
		}
		else
		{
			myWindow->writeContentsToFile( Ogre::String(String(name)) );
		}
	}
}

bool MyEmmaDataSortPredicate(const Ogre::RaySceneQueryResultEntry& lhs, const Ogre::RaySceneQueryResultEntry& rhs)
{
  return lhs.distance < rhs.distance;
}

Ogre::RaySceneQueryResult&	OgreInstance::executeRaySceneQuery(Ogre::Real x, Ogre::Real y)
{
	// free the previous ray query object
	if ( myRaySceneQuery )
	{
		myRaySceneQuery->clearResults( );
		mySceneManager->destroyQuery( myRaySceneQuery ); 
		myRaySceneQuery = NULL;
	}

	//Gets a world space ray as cast from the camera through a viewport position.
    //screenx,screeny 	The x and y position at which the ray should intersect the viewport, in normalised screen coordinates [0,1]
	Ogre::Camera *ogreCamera = myCamera->getOgreCamera();
	assert( ogreCamera != NULL );
	Ogre::Ray cameraRay = ogreCamera->getCameraToViewportRay( x/myIWindow->getWidth(), y/myIWindow->getHeight() );
	myRaySceneQuery = mySceneManager->createRayQuery( cameraRay );

	// only return the trackable items
	myRaySceneQuery->setQueryMask(RenderableGroup::TRACKING_MASK);
	//raySceneQuery->setSortByDistance(true,10);

	myRaySceneQueryResult = myRaySceneQuery->execute(); 


	// add emma custom meshes
    for (uint32_t i = 0 ; i < mySimpleRenderables.getNum(); i++)
    {
        if( (mySimpleRenderables[i]->getQueryFlags() & RenderableGroup::TRACKING_MASK ) &&
		     mySimpleRenderables[i]->isInScene() )
        {
            // Do ray / box test
			std::pair<bool, Ogre::Real> result = cameraRay.intersects(mySimpleRenderables[i]->getWorldBoundingBox());

            if (result.first)
            {
		        // Add to internal list
				Ogre::RaySceneQueryResultEntry dets;
				dets.distance = result.second;
				dets.movable = mySimpleRenderables[i];
				dets.worldFragment = NULL;
				myRaySceneQueryResult.push_back(dets);
			}
		}
	}

	// sort by distance
	//myRaySceneQueryResult.sort();
	std::sort(myRaySceneQueryResult.begin(), myRaySceneQueryResult.end(),MyEmmaDataSortPredicate);

	return myRaySceneQueryResult;
}

ICamera*
OgreInstance::createCamera(IObject *obj)
{
	// call the render manager to create a corresponding renderable (camera)
	IRenderable *renderable = IInstance::getIInstance()->getRenderManager()->
		createRenderable(IInstance::getIInstance(), obj, EMMA_CAMERA_ASSET);
	myCamera = dynamic_cast<RenderableOgreCamera *>(renderable);
	assert( NULL != myCamera );
	
	myCamera->setOgreInstance(this);
	
	return myCamera;
}
