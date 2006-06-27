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

#include "EmmaRenderManager.h"
#include "Emma.h"
#include "FusionBasic.h"
#include "EmmaIInstance.h"
#include "FusionValue.h"
#include "EmmaOgreInstanceSceneSurface.h"
#include "EmmaRenderableGroup.h"
#include "EmmaRenderableOgreCamera.h"

#include "OgreRenderSystem.h"

using namespace Emma;
using namespace Fusion;

OgreInstanceSceneSurface::OgreInstanceSceneSurface(Ogre::Root* r, 
												   IInstance* i, 
												   OgreInstance* p,
												   IObject* o,
												   IRenderableGroup* g,
												   String& t) :
OgreInstance(r,i,NULL),
myObject(o),
myRenderableGroup(g),
myTextureName(t),
myWidth(256),
myHeight(256),
myRenderTexture(NULL)
{
}

/// Standard destructor
OgreInstanceSceneSurface::~OgreInstanceSceneSurface()
{

}

ResultType OgreInstanceSceneSurface::_initializeFieldValues()
{
	Value val;
	if ( OK == myObject->getProperty("width", val) )
	{
		myWidth = val.getInt32();
		if ( 0 == myWidth )
		{
			myWidth = 256;
		}
	}
	if ( OK == myObject->getProperty("height", val) )
	{
		myHeight = val.getInt32();
		if ( 0 == myHeight )
		{
			myHeight = 256;
		}
	}
	return OK;
}

ResultType OgreInstanceSceneSurface::initialize(OgreApplication* app)
{
	assert(app);
	myOgreApp = app;

	// One thread at a time
	//assert(0==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->lock();

	assert(NULL==myRenderTexture);

	_initializeFieldValues();

	// create a scene manager for this instance
	//mySceneManager = new Ogre::SceneManager();
	mySceneManager = Ogre::Root::getSingleton().createSceneManager(Ogre::ST_GENERIC);

	assert(NULL!=mySceneManager);
	mySceneManager->_setDestinationRenderSystem(Ogre::Root::getSingleton().getRenderSystem());

	// make my renderable group's scene node a child of this scene manager
	Ogre::Node* rootNode = mySceneManager->getRootSceneNode();

	assert( dynamic_cast<RenderableGroup*>(myRenderableGroup) );
	assert(dynamic_cast<RenderableGroup*>(myRenderableGroup)->getSceneNode());

	rootNode->addChild( dynamic_cast<RenderableGroup*>(myRenderableGroup)->getSceneNode() );

	myRenderTexture = myRoot->getRenderSystem()->createRenderTexture( 
		Ogre::String(myTextureName), myWidth, myHeight, Ogre::TEX_TYPE_2D, Ogre::PF_R8G8B8 );

	// One thread at a time
	//assert(1==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->unlock();

	return OK;
}

ResultType OgreInstanceSceneSurface::finalize()
{
	// One thread at a time
	//assert(0==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->lock();

	if ( myRoot && myRenderTexture )
	{
		myRoot->detachRenderTarget(myRenderTexture);

		// remove the render window
		//Ogre::RenderSystem* s = myRoot->getRenderSystem();
		//s->destroyRenderTarget( myWindow->getName() );
		
		//myRenderTexture->destroy();
    }

	assert(NULL!=mySceneManager);
	if ( NULL!=mySceneManager )
	{
		delete mySceneManager;
		mySceneManager = NULL;
	}

	// One thread at a time
	//assert(1==myOgreApp->getMutex()->getLockCount());
	myOgreApp->getMutex()->unlock();

	return OK;
}


void OgreInstanceSceneSurface::createViewport( RenderableOgreCamera *c )
{
	assert(c);
	assert(myRenderTexture);
	myCamera = c;
	
	Ogre::Viewport *vp = myRenderTexture->addViewport( c->getOgreCamera() );
		
	myCamera->setWindowAspectRatio(
		Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight()));
	vp->setClearEveryFrame( true );
	//vp->setBackgroundColour( ColourValue::Blue );
	//vp->setBackgroundColour( Ogre::ColourValue::Black );
	vp->setBackgroundColour( Ogre::ColourValue(myBackgroundColor[0], myBackgroundColor[1],myBackgroundColor[2]));
	vp->setOverlaysEnabled(false);
}