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

#include "EmmaSceneSurface.h"
#include "EmmaViewpoint.h"
#include "EmmaEnvironment.h"
#include "EmmaNode3D.h"
#include "EmmaMFNode.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"

using namespace Emma;
using namespace Fusion;

ResultType
SceneSurface::initializeClass()
{
	/// 	field SRChildNode scene NULL				  // scene to be rendered goes in here
	registerField("scene", "SFNode", NULL);

	registerFunction("get_IRenderableGroup", &IParent::get_IRenderableGroup);
	registerFunction("setContent", &IParent::setContent);
	registerFunction("getNumChildren", &IParent::getNumChildren);
	registerFunction("getChild", &IParent::getChild);

	registerInterface("IParent",IPARENT, "");

	return OK;
}

ResultType
SceneSurface::finalizeClass()
{
	return OK;
}

ResultType
SceneSurface::preInitialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "SceneSurface::initialize");

	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	assert(NULL!=IInstance::getIInstance()->getRenderManager()->getRootRenderableGroup());

	// call the render manager to create a corresponding renderable group
	myRenderableGroup = IInstance::getIInstance()->getRenderManager()->getRootRenderableGroup()->
		createRenderableGroup(IInstance::getIInstance(), this);

	// This is a root group!
	myRenderableGroup->setIsRoot(true);

	// this renderable group should NOT be attached to the main scene graph
	// it should be attached to the renderToTexture's scene manager
	// this will remove its current parent
	myRenderableGroup->reparentRenderableGroup(NULL);

	myTextureName = String::format("Emma%d",(unsigned int)(dynamic_cast<IObject*>(this) ) );

#ifdef _DEBUG
	IInstance::log(L_DEBUG,M_RENDERMANAGER, "SceneSurface texture name \"%s\" ", myTextureName.getString()  );
#endif

	return (NULL!=myRenderableGroup) ? OK : FAILED;
}

ResultType
SceneSurface::initialize()
{
	// now we have the base renderable group pointer and the texture name,
	// create the ogreInstanceSceneSurface
	myScene = IInstance::getIInstance()->getRenderManager()->
		createRenderToTexture(IInstance::getIInstance(),this,myRenderableGroup,myTextureName);
	if ( NULL == myScene ) return FAILED;

	if ( ! myInitialized ) {
		Value val;
		getProperty("scene", val);
		Node *sceneNode = dynamic_cast<Node*>(val.getObject());
		if ( sceneNode != NULL ) {
			// Now, use helper class to initialize this guy's scene root.
			ResultType s = mySceneRootHelper.initialize(getEngine(), sceneNode, myScene);
			myInitialized = (OK == s);
			return s;
		}
	}
	return OK;
}

ResultType
SceneSurface::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( 0 == strcmp( property, "scene" ) && NULL != myScene && ! myInitialized ) {
		ResultType s = mySceneRootHelper.initialize(getEngine(), value.getObject(), myScene);
		myInitialized = (OK == s);
	}
	if ( NULL!= myRenderableGroup )
	{
		myRenderableGroup->beginFieldFiring(property, value);
	}
	return OK;
}
