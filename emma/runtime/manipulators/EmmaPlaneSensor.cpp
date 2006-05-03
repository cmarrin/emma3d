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

#include "EmmaCamera.h"	
#include "EmmaEvent.h"	
#include "EmmaManipulators.h"
#include "EmmaNodeCore.h"
#include "EmmaPlane.h"
#include "EmmaViewVolume.h"
#include "EmmaPlaneSensor.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
#include "FusionVec4f.h"

using namespace Emma;	
using namespace Fusion;


ResultType
PlaneSensor::initializeClass()
{
	// fields
	registerField( "plane", "SFVec4f", Value( Vec4f( 0.0f, 0.0f, 1.0f, 0.0f  ) ) );
		
		// eventIn
	registerField( "ndcIn", "SFVec2f" );
	registerField( "startPosIn", "SFVec2f" );
		// eventOut
	registerField( "worldOut", "SFVec3f" );
	registerField( "transOut", "SFVec3f" );

	// functions
	registerFunction( "project", &PlaneSensor::project );
	
	return OK;
}

ResultType
PlaneSensor::finalizeClass()
{
	return OK;
}


PlaneSensor::PlaneSensor()
{
}

PlaneSensor::~PlaneSensor()
{
}

ResultType
PlaneSensor::initialize()
{
	IInstance::getIInstance()->registerEventHandler(Event::hookMask(CAMERABOUND), this);
	IInstance::getIInstance()->registerEventHandler(Event::hookMask(CAMERAMOVED), this);

	reset();
	return OK; 
}

void PlaneSensor::reset()
{
	// XXX Common code could go into base class

	Camera *pCamera = NodeCore::getCamera();
	if ( pCamera == NULL ) return;
	
	ViewVolume vv;
	if ( pCamera->getProjectionType() == "ORTHO" ) {
		float aspectRatio = pCamera->getAspectRatio();
		float fovy = pCamera->getFieldOfView();
		vv.ortho(-(fovy*aspectRatio)/2, (fovy*aspectRatio)/2,
				 -fovy/2, fovy/2, 
				 pCamera->getNearLimit(),
				 pCamera->getVisibilityLimit());
	}
	else if ( pCamera->getProjectionType() == "PERSPECTIVE" ) {
		vv.perspective(pCamera->getFieldOfView(),
					   pCamera->getAspectRatio(),
					   pCamera->getNearLimit(),
					   pCamera->getVisibilityLimit());

//  		IInstance::log(L_INFO, M_MANIPULATORS,
//  					   "fov=%hf ratio=%hf near=%hf far=%hf",
//  					   pCamera->getFieldOfView(),
//  					   pCamera->getAspectRatio(),
//  					   pCamera->getNearLimit(),
//  					   pCamera->getVisibilityLimit());
	}
	else {
		assert( false && "Unknown Projection Type");
	}			

	// XXX Why is this the transpose() ??
	Matrix mat = pCamera->getViewMatrix().transpose();

// 	IInstance::log(L_INFO, M_MANIPULATORS, "viewMat=%s", mat.toString().getString());
		
	myPlaneProj.setWorkingSpace(mat);
	myPlaneProj.setViewVolume( vv );
	myPlaneProj.setPlane( myPlane );
}

bool
PlaneSensor::handleEvent( const Event &event )
{
	if ( event.getHookType() == CAMERABOUND || 
		 event.getHookType() == CAMERAMOVED ) {
		reset();
	}
	return true;
}


ResultType
PlaneSensor::beginFieldFiring(const char* property, const Fusion::Value& value)
{
    if (strcmp("plane", property) == 0) {
		Vec4f val = value;
		myPlane.setValue( Vec3f( val[0], val[1], val[2] ), val[3] );
		reset();
	}
	else if (strcmp("ndcIn", property) == 0) {
		Vec2f val = value;
		setProperty("worldOut", myPlaneProj.project(val));
		setProperty("transOut", myPlaneProj.getVector(val));
	}
	else if (strcmp("startPosIn", property) == 0) {
		Vec2f val = value;
		myPlaneProj.setStartPosition(val);
	}
	return OK;
}

Fusion::Vec3f
PlaneSensor::project(const Fusion::Vec2f &point)
{
	return myPlaneProj.project(point);
}

		
