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

#include "EmmaCameraHelper.h"
#include "FusionIObject.h"
#include "FusionVec3f.h"
#include "FusionRotation.h"
#include "FusionValue.h"

using namespace Emma;	
using namespace Fusion;	
	
ResultType
CameraHelper::setViewpointHelper( ICamera *cam, const IObject *vp )
{
	ResultType result = NO_CHANGE;
	Value val;
	if ( OK == vp->getProperty("position", val) )	{
		Vec3f v;
		if ( val.getValue(v) ) {
			cam->setPosition(v);
			result = OK;
		}
	}
	if ( OK == vp->getProperty("orientation", val) )	{
		Rotation v;
		if ( val.getValue(v) ) {
			cam->setOrientation( v );
			result = OK;
		}
	}
	if ( OK == vp->getProperty("nearLimit", val) ) {
		cam->setNearLimit(val);
		result = OK;
	}
	if ( OK == vp->getProperty("visibilityLimit", val) ) {
		cam->setVisibilityLimit(val);
		result = OK;
	}
	if ( OK == vp->getProperty("aspectRatio", val) ) {
		if ( ! IS_NAN(val) ) {
			cam->setAspectRatio(val);
			result = OK;
		}
	}
	if ( OK == vp->getProperty("fieldOfView", val) ) {
		cam->setFieldOfView(val);
		result = OK;
	}
	if ( OK == vp->getProperty("projectionType", val) ) {
		cam->setProjectionType(val);
		result = OK;
	}
	return result;
}				

ResultType
CameraHelper::bindToViewpointHelper( ICamera *cam, IObject *vp )
{
	boundVP = vp;
	if ( vp != NULL ) {
		return setViewpointHelper(cam, vp); 
	}
	else {
		return NO_CHANGE;
	}
}
	
