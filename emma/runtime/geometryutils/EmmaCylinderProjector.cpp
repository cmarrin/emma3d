/*
 *
 *  Copyright (C) 2000, 2005 Silicon Graphics, Inc.  All Rights Reserved. 
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  Further, this software is distributed without any warranty that it is
 *  free of the rightful claim of any third person regarding infringement
 *  or the like.  Any license provided herein, whether implied or
 *  otherwise, applies only to this software file.  Patent licenses, if
 *  any, provided herein do not apply to combinations of this program with
 *  other software, or any other product whatsoever.
 * 
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 *  Contact information: Silicon Graphics, Inc., 1600 Amphitheatre Pkwy,
 *  Mountain View, CA  94043, or:
 * 
 *  http://www.sgi.com 
 * 
 *  For further information regarding this notice, see: 
 * 
 *  http://oss.sgi.com/projects/GenInfo/NoticeExplan/
 *
 */

/*
 * Copyright (C) 1990,91,92   Silicon Graphics, Inc.
 *
 _______________________________________________________________________
 ______________  S I L I C O N   G R A P H I C S   I N C .  ____________
 |
 |   $Revision: 1.1.1.1 $
 |
 |   Classes:
 |	EmmaCylinderProjector
 |
 |   Author(s)		: Howard Look
 |
 ______________  S I L I C O N   G R A P H I C S   I N C .  ____________
 _______________________________________________________________________
 */

#include <EmmaCylinderProjector.h>
#include <stdio.h>

////////////////////////////////////////////////////////////////////////
//
// Description:
//    Constructors
//
// Use: protected
//
////////////////////////////////////////////////////////////////////////

EmmaCylinderProjector::EmmaCylinderProjector(EmmaBool orient)
: EmmaProjector()
{
    orientToEye = FALSE;
    setCylinder(EmmaCylinder(EmmaLine(EmmaVec3f(0,0,0), EmmaVec3f(0,1,0)), 1.0));
    setOrientToEye(orient);
    setFront(TRUE);
}

EmmaCylinderProjector::EmmaCylinderProjector(
    const EmmaCylinder &c,
    EmmaBool orient)
: EmmaProjector()
{
    orientToEye = FALSE;
    setCylinder(c);
    setOrientToEye(orient);
    setFront(TRUE);
}

////////////////////////////////////////////////////////////////////////
//
// Description:
// Misc set routines.
//
// Use: public
//
////////////////////////////////////////////////////////////////////////

void
EmmaCylinderProjector::setCylinder(const EmmaCylinder &c)
{
    cylinder = c;
    needSetup = TRUE;
}

void
EmmaCylinderProjector::setOrientToEye(EmmaBool b)
{
    if (orientToEye != b) {
        orientToEye = b;
        needSetup = TRUE;
    }	
}

void
EmmaCylinderProjector::setFront(EmmaBool b)
{
    intersectFront = b;
    needSetup = TRUE;
}

EmmaBool
EmmaCylinderProjector::isPointInFront(const EmmaVec3f &point ) const
{
    EmmaViewVolume viewVol = getViewVolume();
    EmmaBool       ptInFront = TRUE;

    EmmaVec3f closestPtOnAxis, axisPtToInput;

    closestPtOnAxis = cylinder.getAxis().getClosestPoint( point );
    axisPtToInput = point - closestPtOnAxis;

    if ( viewVol.getProjectionType() == EmmaViewVolume::PERSPECTIVE ) {
	EmmaVec3f lclProjPt;
	worldToWorking.multVecMatrix( viewVol.getProjectionPoint(), lclProjPt);
	EmmaVec3f cylPtToProj = lclProjPt - closestPtOnAxis;
	if ( axisPtToInput.dot( cylPtToProj ) < 0.0 ) 
	    ptInFront = FALSE;
    }
    else {
	EmmaVec3f lclZDir;
	worldToWorking.multDirMatrix( viewVol.zVector(), lclZDir );
	if ( axisPtToInput.dot( lclZDir ) < 0.0 ) 
	    ptInFront = FALSE;
    }
    return ptInFront;	
}

void
EmmaCylinderProjector::setWorkingSpace(const EmmaMatrix &space)
{
    EmmaProjector::setWorkingSpace(space);
    needSetup = TRUE;
}

EmmaVec3f
EmmaCylinderProjector::projectAndGetRotation(
    const EmmaVec2f &point, EmmaRotation &rot)
{
    EmmaVec3f oldPoint = lastPoint;
    EmmaVec3f newPoint = project(point);
    rot = getRotation(oldPoint, newPoint);
    return newPoint;
}

