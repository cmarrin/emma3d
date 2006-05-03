/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006 Manyone Foundation http://www.manyone.net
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

#include "EmmaSceneRootHelper.h"
#include "EmmaIInstance.h"
#include "EmmaIScene.h"
#include "EmmaMFNode.h"
#include "EmmaNode.h"
#include "FusionEngine.h"

using namespace Emma;	
using namespace Fusion;	
	
SceneRootHelper::SceneRootHelper() :
	myEngine(NULL),
	mySceneRootNode(NULL),
	myScene(NULL),
	myEnv(NULL),
	myEnvChangedIndex(-1),
	myVPChangedIndex(-1),
	myCameraObj(NULL),
	myViewerObj(NULL)
{
}

SceneRootHelper::~SceneRootHelper()
{
}

ResultType
SceneRootHelper::initialize(IEngine* engine, IObject *sceneRootNode, IScene *scene)
{
	//
	// First, squirrel away these...
	//
	myEngine = engine;
	mySceneRootNode = sceneRootNode;
	myScene = scene;

	// make sure the root has an environment property
	Node* srn = dynamic_cast<Node*>(mySceneRootNode);
	if (srn != NULL && ! srn->hasOwnProperty("environment")) {
		srn->registerField("environment", "SFNode");
	}

	//
	// Next, initialize Environment and Camera
	//
	
	// Make Camera
	myCameraObj = myEngine->createObject("__Camera");
	// HACK ALERT: This weird code is the only way I can think of to tell the 
	// Camera about the IScene that it is rendering.  Camera exposes a function
	// called setIScene() that is not "typed" such that I can stuff my IScene
	// into it as a void*.  There must be a better way.
	if (myCameraObj != NULL) {
		Args args(myEngine);
		args.push(Value((void*)myScene));
		Value dummy;
		myCameraObj->callProperty("setIScene", dummy, args, 1);
	} 
	
	// Either use the Environment node in the scene node's 'environment' field,
	// or make a default one. 
	Value val;
	ResultType s = mySceneRootNode->getProperty("environment", val);
	IObject *env = val.getObject();

	// Check to make sure this is an environment node, by checking protos
	s = myEngine->getProperty("Environment", val);
	
	assert( OK == s );	
	if ( OK != s ) 
	{
		return OK;
	}

	if ( ! val.isObject() )
	{
		return OK;
	}

	Object *environmentPrototype = val.getObject();

   	if ( NULL == env || ! environmentPrototype->isPrototypeOf(env) ) {
		// If env is NULL or it isn't an Environment, create one.  
		// (This means that we might clobber anything there that isn't
		// an Environment node!)
		env = myEngine->createObject("Environment");
		mySceneRootNode->setProperty("environment", env);
	}

	// squirrel away this Environment
	myEnv = env;

	{
		Args args(myEngine);
		args.push(Value((void*)myScene));
		Value dummy;
		env->callProperty("setIScene", dummy, args, 1);
	}

	// set the camera on the environment object
	env->setProperty("camera", myCameraObj );

	//
	// Now, put a listener on the 'environment' field of sceneRootNode
	//
	{
		Args args(myEngine);
		args.push(this);				// First is this class
		args.push(mySceneRootNode);		// Next is the sceneRootNode
		args.push(SceneRootHelper::processEnvironmentChanged, 2);  // Now callback func
		Value f = args[-1]; // top of stack

		if (srn != NULL) {
			srn->addEvent(mySceneRootNode, "environment", f);
		}
		args.pop();
	}
	_connectToEnvironment(env);

	return OK;
}

// set the default viewer on this environment object
ResultType 
SceneRootHelper::setDefaultViewer()
{
	if (myEnv == NULL) {
		return FAILED;
	}

	Value val;
	myEnv->getProperty("viewer", val);
	if (!val.isNil()) {
		myViewerObj = val.getObject();
		return OK;
	}

	ResultType retValue = FAILED;

	// get the name of the default viewer
	Value rootValue;
	if ( IInstance::getIInstance()->getRoot(rootValue) )
	{
		ResultType ret = rootValue.getObject()->getProperty("defaultViewer", val);
		if ( OK == ret )
		{
			char szLoadBuffer[512];
			sprintf(szLoadBuffer,"root.defaultViewerProto = require \"%s\"",val.getString().getString());

			//  now execute that string
			Value retVal;
			ret = myEngine->eval(szLoadBuffer, retVal, Value(), Value(), "", false);

			assert(OK==ret);

			if ( OK == ret )
			{
				ret = rootValue.getObject()->getProperty("defaultViewerProto", val);
				if ( OK == ret )
				{
					Object* p = val.getObject();
					if ( p != NULL )
					{
						myViewerObj = p->create();
						myEnv->setProperty("viewer", myViewerObj );
						retValue = OK;
					}
				}
			}
		}
	}
	return retValue;
}



/*static*/ int
SceneRootHelper::processEnvironmentChanged(lua_State *s)
{
	Args args(s);
	
	// args.getNum();
	SceneRootHelper *This = reinterpret_cast<SceneRootHelper*>(
		args[Args::getUpValueIndex(1)].getUserData());
	
	IObject* sceneRootNodeObj = args[Args::getUpValueIndex(2)].getObject();
	
	Value val;
	if (OK == sceneRootNodeObj->getProperty("environment", val)) {
		This->_connectToEnvironment(val.getObject());
	}
	return 0;
}

/*static*/ int
SceneRootHelper::processViewpointsChanged(lua_State *s)
{
	Args args(s);
	SceneRootHelper *This = reinterpret_cast<SceneRootHelper*>(
		args[Args::getUpValueIndex(1)].getUserData());

	IObject *envNodeObj = args[Args::getUpValueIndex(2)].getObject();
	assert(NULL != envNodeObj);
	This->_viewpointsChanged(envNodeObj);
	return 0;
}

void
SceneRootHelper::_connectToEnvironment( IObject *envNode )
{	
	if ( -1 != myVPChangedIndex && NULL != myEnv ) {
		// Remove from existing environment
		Node* env = dynamic_cast<Node*>(myEnv);
		if (env != NULL) {
			env->removeEvent("viewpoints", myVPChangedIndex);
			env = NULL; 
			myVPChangedIndex = -1;
		}
	}
	
	if ( NULL != envNode ) {
		Node* en = dynamic_cast<Node*>(envNode);
		if ( NULL != en ) {
			//
			// Now, put a listener on the 'viewpoints' field of environment
			//
			Args args(myEngine);
			args.push(this);
			args.push(envNode);
			args.push(SceneRootHelper::processViewpointsChanged, 2);
			Value f = args[-1]; // top of stack
			myVPChangedIndex = en->addEvent(envNode, "viewpoints", f);
			args.pop();
		}
		myEnv = envNode;
		_viewpointsChanged(myEnv);
	}
}


void
SceneRootHelper::_viewpointsChanged( IObject *envNode )
{
	//
	// Bind the first viewpoint
	//
	// XXXTODO: this policy should only be executed if the 'viewer' field is
	// NULL.  If it is not NULL, then we should instead tell the viewer of the
	// viewpoint field change, and it should act appropriately.
	//
	
	Value val;
	if ( OK == envNode->getProperty("viewpoints", val) ) {
		MFNode *vpField = dynamic_cast<MFNode*>(val.getObject());
		assert( NULL != vpField );
		if ( NULL != vpField ) {
			IObject *firstViewpoint = vpField->get1Value(0);
			if ( NULL != firstViewpoint ) {
				Args args(myEngine);
				args.push(firstViewpoint);
				Value dummy;
				if (myCameraObj != NULL) {
					myCameraObj->callProperty("bindToViewpoint", dummy, args, 1);
				}
			}
		}
	}
}
