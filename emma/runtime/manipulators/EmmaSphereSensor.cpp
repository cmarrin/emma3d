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
#include "EmmaNodeCore.h"
#include "EmmaPlane.h"
#include "EmmaSphere.h"
#include "EmmaViewVolume.h"
#include "EmmaSphereSensor.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
#include "FusionVec4f.h"

using namespace Emma;	
using namespace Fusion;


ResultType
SphereSensor::initializeClass()
{
	// fields
	registerField( "type", "SFString", "SHEET" );
	registerField( "sphere", "SFVec4f", Value( Vec4f(0.0f, 0.0f, 0.0f, 1.0f) ) );
	registerField( "radialFactor", "SFFloat", 1.0f);
		
		// eventIn
	registerField( "ndcIn", "SFVec2f" );
	registerField( "startPosIn", "SFVec2f" );
		// eventOut
	registerField( "worldOut", "SFVec3f" );
	registerField( "rotOut", "SFRotation" );

	return OK;
}

ResultType
SphereSensor::finalizeClass()
{
	return OK;
}


SphereSensor::SphereSensor()
{
}

SphereSensor::~SphereSensor()
{
}

ResultType
SphereSensor::initialize()
{
	IInstance::getIInstance()->registerEventHandler(Event::hookMask(CAMERABOUND), this);
	IInstance::getIInstance()->registerEventHandler(Event::hookMask(CAMERAMOVED), this);

	reset();
	
	return OK; 
}

void SphereSensor::reset()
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
	}
	else {
		assert( false && "Unknown Projection Type");
	}			

	// XXX Why is this the transpose() ??
	Matrix mat = pCamera->getViewMatrix().transpose();
	// workingSpace is world space

	mySphereSheetProj.setViewVolume( vv );
	mySphereSheetProj.setSphere( mySphere );
	mySphereSheetProj.setWorkingSpace(mat);
	mySpherePlaneProj.setViewVolume( vv );
	mySpherePlaneProj.setRadialFactor(0.0);
	mySpherePlaneProj.setSphere( mySphere );
	mySpherePlaneProj.setWorkingSpace(mat);
	mySphereSectionProj.setViewVolume( vv );
	mySphereSectionProj.setRadialFactor(0.0);
	mySphereSectionProj.setSphere( mySphere );
	mySphereSectionProj.setWorkingSpace(mat);
}

bool
SphereSensor::handleEvent( const Event &event )
{
	if ( event.getHookType() == CAMERABOUND ||
		 event.getHookType() == CAMERAMOVED ) {
		reset();
	}
	return true;
}


ResultType
SphereSensor::beginFieldFiring(const char* property, const Fusion::Value& value)
{
    if (strcmp("sphere", property) == 0) {
		Vec4f val = value;
		mySphere.setValue( Vec3f( val[0], val[1], val[2] ), val[3] );
		reset();
	}
	else if (strcmp("ndcIn", property) == 0) {
		Vec2f val = value;
		Vec3f resultPoint;
		Rotation resultRot;
		Value typeVal;
		getProperty("type", typeVal);
		
		if ( typeVal.getString() == "SHEET" ) {
			resultPoint = mySphereSheetProj.project(val);
			resultRot = mySphereSheetProj.getRotation(
				mySphereSheetProj.project( myStartPos ), resultPoint);
		}
		else if ( typeVal.getString() == "SECTION" ) {
			resultPoint = mySphereSectionProj.project(val);
			resultRot = mySphereSectionProj.getRotation(
				mySphereSectionProj.project( myStartPos ), resultPoint);
		}
		else if ( typeVal.getString() == "PLANE" ) {
			resultPoint = mySpherePlaneProj.project(val);
			resultRot = mySpherePlaneProj.getRotation(
				mySpherePlaneProj.project( myStartPos ), resultPoint);
		}
		
		setProperty("rotOut", resultRot);
		setProperty("worldOut", resultPoint);
	}
	else if (strcmp("startPosIn", property) == 0) {
		myStartPos = value;
	}
	else if (strcmp("radialFactor", property) == 0) {
		mySphereSectionProj.setRadialFactor(value);
		mySpherePlaneProj.setRadialFactor(value);
	}
	return OK;
}
