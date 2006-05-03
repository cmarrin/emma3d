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
#include "EmmaEnvironment.h"
#include "EmmaViewpoint.h"
#include "EmmaIInstance.h"
#include "EmmaNodeCore.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

ResultType
Viewpoint::initializeClass()
{
	//    field SFVec3f     position
	//    field SFRotation  orientation
	//	   field SFFloat		nearLimit		1.0
	//    field SFDouble    visibilityLimit			//farClipDistance
	//    field SFDouble    aspectRatio
	//    field SFDouble    fieldOfView				//   the Y-dimension Field Of View (FOV) of the frustum. 
	//    field SFString    projectionType  "PERSPECTIVE" // or ORTHO
	//    field SFString	description ""			// used in navigation UI

	registerField("position",		"SFVec3f",		Value(Vec3f(0,0,10)) );
	registerField("orientation",	"SFRotation",	Value( Rotation(Vec3f(0,0,1),0)) );
	registerField("nearLimit",		"SFFloat",		1 );
	registerField("visibilityLimit","SFFloat",		100000 );
	registerField("aspectRatio",	"SFFloat",      Value(0.0f) );
	registerField("fieldOfView",	"SFFloat",		0.785);
	registerField("projectionType", "SFString",		Value("PERSPECTIVE"));
	registerField("description",	"SFString",		Value(""));
	registerField("isBound",		"SFBoolean",    Value(false));

	return OK;
}

ResultType
Viewpoint::finalizeClass()
{
	return OK;
}

ResultType
Viewpoint::initialize()
{
	return OK;
}

Camera*
Viewpoint::getCameraBoundFrom()
{
	Value val;
	Camera *cam = NULL;
	if ( OK == getProperty("__cameraBoundFrom", val) ) {
		cam = dynamic_cast<Camera*>(val.getObject());
	}
	return cam;
}

ResultType
Viewpoint::finalize()
{
 	Camera *pCamera = getCameraBoundFrom();
 	if ( NULL != pCamera ) {
 		pCamera->unbindViewpointIfBound(this);
 	}
 	return OK;
}

ResultType
Viewpoint::beginFieldFiring(const char *property, const Fusion::Value& value)
{
	// Don't update if the field that is firing is 'isBound'
	if ( strcmp(property, "isBound") != 0 ) {
		_updateCameraIfBound();
	}
 	return OK;
}

void
Viewpoint::parentTransformChanged(Fusion::IObject* parent)
{
 	_updateCameraIfBound();
}

void
Viewpoint::_updateCameraIfBound()
{
	Value isBound;
	getProperty("isBound", isBound);
	if ( isBound ) {
		Camera *pCamera = getCameraBoundFrom();
		assert( NULL != pCamera );
		if ( NULL != pCamera ) {
			pCamera->setViewpoint( this );
		}
	}		
}

