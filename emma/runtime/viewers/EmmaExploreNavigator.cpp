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
#include "EmmaExploreNavigator.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
#include "FusionRotation.h"

using namespace Emma;	
using namespace Fusion;

#define ROT_BUFF_SIZE 3


ResultType
ExploreNavigator::initializeClass()
{
	registerFunction( "forward", forward );
	registerFunction( "sideways", sideways );
	registerFunction( "upward", upward );
	registerFunction( "tilt", tilt );
	registerFunction( "turn", turn );
	registerFunction( "twist", twist );

	return OK;
}

ResultType
ExploreNavigator::finalizeClass()
{
	return OK;
}


ExploreNavigator::ExploreNavigator()
{
}

ExploreNavigator::~ExploreNavigator()
{
}

//Explore.Go.forward(step)   +step = move eyePoint forward [+z], -step = move eyePoint back [-z]
void 
ExploreNavigator::forward(float step)
{
	Camera *pCamera = NodeCore::getCamera();
	if ( NULL != pCamera ) 
	{
		// Move the camera relative to its current orientation by "step" in z
		pCamera->moveRelative( Vec3f( 0, 0, step ) );
	}
}

//Explore.Go.sideways(step)  +step = move eyePoint right [+x],   -step = move eyePoint left [-x]
void 
ExploreNavigator::sideways(float step)
{
	Camera *pCamera = NodeCore::getCamera();
	if ( NULL != pCamera ) 
	{
		// Move the camera relative to its current orientation by "step" in x
		pCamera->moveRelative( Vec3f( step, 0, 0 ) );
	}
}

//Explore.Go.upward(step)    +step = move eyePoint up [+y],      -step = move eyePoint down [-y]
void 
ExploreNavigator::upward(float step)
{
	Camera *pCamera = NodeCore::getCamera();
	if ( NULL != pCamera ) 
	{
		// Move the camera relative to its current orientation by "step" in y
		pCamera->moveRelative( Vec3f( 0, step, 0 ) );
	}
}

//Explore.Look.tilt(angle)  +angle = look up [+ around x],         -angle = look down [-x]
void 
ExploreNavigator::tilt(float step)
{
}

//Explore.Look.turn(angle)  +angle = look right [+ around y],      -angle = look left [-y]
void 
ExploreNavigator::turn(float step)
{
}

//Explore.Look.twist(angle) +angle = twist clockwise [+ around z], -angle = twist counterclockwise [-z]
void
ExploreNavigator::twist(float step)
{
}
