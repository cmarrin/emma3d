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

#include "EmmaCamera.h"	
#include "EmmaEnvironment.h"	
#include "EmmaSphere.h"
#include "EmmaViewVolume.h"
#include "EmmaViewers.h"
#include "EmmaExamineNavigator.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
#include "FusionRotation.h"

using namespace Emma;	
using namespace Fusion;

#define ROT_BUFF_SIZE 3


ResultType
ExamineNavigator::initializeClass()
{
	registerFunction( "rotateCamera", rotateCamera );
	registerFunction( "trackballRotateCamera", trackballRotateCamera );
	registerFunction( "dollyCamera", dollyCamera );
	registerFunction( "startTrackball", startTrackball );
	registerFunction( "startSpinning", startSpinning );
	registerFunction( "stopSpinning", stopSpinning );
	registerFunction( "doSpin", doSpin );

	return OK;
}

ResultType
ExamineNavigator::finalizeClass()
{
	return OK;
}


ExamineNavigator::ExamineNavigator()
{
    ViewVolume vv;
    vv.ortho(-1, 1, -1, 1, -10, 10);
    sphereSheet.setViewVolume( vv );
    sphereSheet.setSphere( Sphere( Vec3f(0, 0, 0), 0.7f) );
	
    pRotBuffer = new Rotation[ROT_BUFF_SIZE];
	iRotBufferFirst = 0;
	iRotBufferLast = -1;
}

ExamineNavigator::~ExamineNavigator()
{
	delete [] pRotBuffer;
}

void
ExamineNavigator::rotateCamera( const Rotation &rot )
{
	Camera *pCamera = NodeCore::getCamera();
	if ( NULL != pCamera )
	{
// 		IInstance::log(L_DEBUG,M_VIEWERS, "ExamineNavigator::rotateCamera to (%f, %f, %f) %f", 
// 			rot.getAxis()[0], rot.getAxis()[1], rot.getAxis()[2], rot.getAngle());
		
		// get center of rotation
		Rotation camRot = pCamera->getOrientation();
		//XXX Using camera position in space as the "radius" for now.  In the
		//XXX future, this needs to be the distance to the "look at" point 
		float radius = pCamera->getPosition().length();
		Matrix mx;
		mx.setRotate( camRot );
		Vec3f forward;
		mx.multDirMatrix( Vec3f(0, 0, -1), forward );//( -mx[2][0], -mx[2][1], -mx[2][2]);

		Vec3f center = pCamera->getPosition() + radius * forward;
    
		// apply new rotation to the camera
		camRot = rot * camRot;
		pCamera->setOrientation( camRot );
    
		// reposition camera to look at point of interest
		mx.setRotate(camRot);
		mx.multDirMatrix( Vec3f(0, 0, -1), forward );//( -mx[2][0], -mx[2][1], -mx[2][2]);
		pCamera->setPosition( center - radius * forward );
	}
}

void 
ExamineNavigator::trackballRotateCamera( const Vec2f &location )
{
	Rotation rot;
// 	IInstance::log(L_DEBUG,M_VIEWERS, "ExamineNavigator::spinCamera to (%f, %f)", location[0], location[1]);

	(void)sphereSheet.projectAndGetRotation( location, /*returns*/rot );
	rot.invert();
	
	rotateCamera(rot);
	
	// save rotation for animation
	iRotBufferLast = ((iRotBufferLast+1) % ROT_BUFF_SIZE);
	pRotBuffer[iRotBufferLast] = rot;
	
	// check if the circular buffer is full
	if (((iRotBufferLast+1) % ROT_BUFF_SIZE) == iRotBufferFirst) {
		iRotBufferFirst = ((iRotBufferFirst+1) % ROT_BUFF_SIZE);
	}
}


void
ExamineNavigator::dollyCamera( float step )
{
	Camera *pCamera = NodeCore::getCamera();
	if ( NULL != pCamera ) 
	{
		// Move the camera relative to its current orientation by "step" in z
		pCamera->moveRelative( Vec3f( 0, 0, step ) );
	}
}


void
ExamineNavigator::startTrackball()
{
	sphereSheet.resetLastPoint();
}


void
ExamineNavigator::startSpinning()
{
	fAnimating = true;
	fComputeAverage = true;
}

void
ExamineNavigator::stopSpinning()
{
	fAnimating = false;
}

void
ExamineNavigator::doSpin()
{
    //
    // check if average rotation needs to be computed
    //
    
    if (fComputeAverage) {
		float averageAngle, angle;
		Vec3f averageAxis, axis;
	
		// get number of samples
		int num = (((iRotBufferLast - iRotBufferFirst) + 1 + 
					ROT_BUFF_SIZE) % ROT_BUFF_SIZE);
	
		// check for not enough samples
		if (num < 2) {
			return;
		}
	
		// get average axis & angle of rotation
		averageAngle = 0;
		for (int i=0; i<num; i++) {
			int n = (iRotBufferFirst + i) % ROT_BUFF_SIZE;
			pRotBuffer[n].getValue(axis, angle);
			averageAngle += angle;
			averageAxis += axis;
		}
		averageAngle /= float(num);
		averageAxis /= float(num);
	
		averageRotation.setValue(averageAxis, averageAngle);
		fComputeAverage = false;
    }
    
    //
    // rotate camera by average rotation
    //
    rotateCamera(averageRotation);
}


