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

#include "EmmaNodeCore.h"
#include "EmmaSoundNode.h"
#include "EmmaSound.h"
#include "EmmaAmbientSound.h"
#include "EmmaAudioSourceNode.h"
#include "EmmaAudioStream.h"
#include "EmmaTransformNode.h"
#include "EmmaGroup.h"
#include "EmmaShape.h"
#include "EmmaTimer.h"
#include "EmmaEnvironment.h"
#include "EmmaDeviceSensorNode.h"
#include "EmmaButtonSensor.h"
#include "EmmaValueSensor.h"
#include "EmmaWindowSensor.h"
#include "EmmaDropSensor.h"
#include "EmmaVectorInterpolatorNode.h"
#include "EmmaVectorInterpolator.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"
#include "EmmaCamera.h"
#include "EmmaViewpoint.h"
#include "EmmaMFNode.h"

using namespace Emma;
using namespace Fusion;

extern "C" {
	EMMADIRECT_EXPORT IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return NodeCore::newClassObject();
	}
}

ResultType
NodeCore::initializeClass()
{
	getEngine()->registerGlobalObject("SoundNode", SoundNode::newClassObject());
	getEngine()->registerGlobalObject("Sound", Sound::newClassObject());
	getEngine()->registerGlobalObject("AmbientSound", AmbientSound::newClassObject());
	getEngine()->registerGlobalObject("AudioSourceNode", AudioSourceNode::newClassObject());
	getEngine()->registerGlobalObject("AudioStream", AudioStream::newClassObject());
	getEngine()->registerGlobalObject("TransformNode", TransformNode::newClassObject());
	getEngine()->registerGlobalObject("Group", Group::newClassObject());
	getEngine()->registerGlobalObject("Shape", Shape::newClassObject());
	getEngine()->registerGlobalObject("Timer", Timer::newClassObject());
	getEngine()->registerGlobalObject("__Camera", Camera::newClassObject());
	getEngine()->registerGlobalObject("Environment", Environment::newClassObject());
	getEngine()->registerGlobalObject("DeviceSensorNode", DeviceSensorNode::newClassObject());
	getEngine()->registerGlobalObject("ButtonSensor", ButtonSensor::newClassObject());
	getEngine()->registerGlobalObject("ValueSensor", ValueSensor::newClassObject());
	getEngine()->registerGlobalObject("WindowSensor", WindowSensor::newClassObject());
	getEngine()->registerGlobalObject("VectorInterpolatorNode", VectorInterpolatorNode::newClassObject());
	getEngine()->registerGlobalObject("VectorInterpolator", VectorInterpolator::newClassObject());
	getEngine()->registerGlobalObject("Viewpoint",			Viewpoint::newClassObject());
	getEngine()->registerGlobalObject("DropSensor",			DropSensor::newClassObject());

	return OK;
}

ResultType
NodeCore::finalizeClass()
{
	return OK;
}


// XXX RSP: TODO: get rid if this function: it should use getSceneRoot()
Camera *
NodeCore::getCamera()
{
	// root.scene.environment.camera
	Value root;
	if ( ! IInstance::getIInstance()->getRoot(root) ) {
		return NULL;
	}
	else {
		Value scene;
		if ( OK == root.getObject()->getProperty("scene", scene) &&
			 scene.isObject() )
		{
			Node *sceneRoot = dynamic_cast<Node*>(scene.getObject());
			assert( NULL != sceneRoot );
			if ( NULL != sceneRoot ) {
				Value val;
				sceneRoot->getProperty("environment", val);
				Environment *envNode = dynamic_cast<Environment*>(val.getObject());
				if ( NULL != envNode ) {
					envNode->getProperty("camera", val);
					Camera *pCamera = dynamic_cast<Camera*>(val.getObject());
					if ( NULL != pCamera ) {
						return pCamera;
					}
				}
			}
		}
	}
	return NULL;
}

