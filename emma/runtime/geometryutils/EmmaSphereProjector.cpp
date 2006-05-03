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

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This uses code extracted from SGI's OpenInventor code, from the file:
// lib/database/src/sb/projectors/SbSphereProjector.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include "EmmaSphereProjector.h"
#include "FusionRotation.h"

using namespace Emma;
using namespace Fusion;
	
SphereProjector::SphereProjector(bool orient)
	: Projector()
{
    orientToEye = false;
    setSphere(Sphere(Vec3f(0,0,0), 1.0));
    setOrientToEye(orient);
    setFront(true);
}

SphereProjector::SphereProjector(
    const Sphere &s,
    bool orient)
	: Projector()
{
    orientToEye = false;
    setSphere(s);
    setOrientToEye(orient);
    setFront(true);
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
SphereProjector::setSphere(const Sphere &s)
{
    sphere = s;
    needSetup = true;
}

void
SphereProjector::setOrientToEye(bool b)
{
    if (orientToEye != b) {
        orientToEye = b;
        needSetup = true;
    }	
}

void
SphereProjector::setFront(bool b)
{
    intersectFront = b;
    needSetup = true;
}

bool
SphereProjector::isPointInFront(const Vec3f &point ) const
{
    ViewVolume viewVol = getViewVolume();
    bool       ptInFront = true;
    if ( viewVol.getProjectionType() == ViewVolume::PERSPECTIVE ) {
	Vec3f lclProjPt;
	worldToWorking.multVecMatrix( viewVol.getProjectionPoint(), lclProjPt);
	Vec3f cntrToProj = lclProjPt - sphere.getCenter();
	Vec3f cntrToInput = point - sphere.getCenter();
	if ( cntrToInput.dot( cntrToProj ) < 0.0 )
	    ptInFront = false;
    }
    else {
	Vec3f lclZDir;
	worldToWorking.multDirMatrix( viewVol.zVector(), lclZDir );
	Vec3f cntrToInput = point - sphere.getCenter();
	if ( cntrToInput.dot( lclZDir ) < 0.0 )
	    ptInFront = false;
    }
    return ptInFront;
}

void
SphereProjector::setWorkingSpace(const Matrix &space)
{
    Projector::setWorkingSpace(space);
    needSetup = true;
}

Vec3f
SphereProjector::projectAndGetRotation(
    const Vec2f &point, Rotation &rot)
{
    Vec3f oldPoint = lastPoint;
    Vec3f newPoint = project(point);
    rot = getRotation(oldPoint, newPoint);
    return newPoint;
}
