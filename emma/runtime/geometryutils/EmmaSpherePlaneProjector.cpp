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
// lib/database/src/sb/projectors/SbSpherePlaneProjector.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include "EmmaSpherePlaneProjector.h"
#include "EmmaLine.h"
#include "FusionRotation.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
	
using namespace Emma;
using namespace Fusion;

SpherePlaneProjector::SpherePlaneProjector(
    float tol,
    bool orient)
: SphereSectionProjector(tol, orient)
{
}

SpherePlaneProjector::SpherePlaneProjector(
    const Sphere &s,
    float tol,
    bool orient)
: SphereSectionProjector(s, tol, orient)
{
}

Vec3f
SpherePlaneProjector::project(const Vec2f &point)
{
    Vec3f result;
    Line workingLine = getWorkingLine(point);

    if (needSetup)
	setupTolerance();

    Vec3f planeIntersection;
    if (! tolPlane.intersect(workingLine, planeIntersection)) {
		// XXX ERROR: Couldn't intersect working line with plane
	}

    Vec3f frontIntersect, rearIntersect, sphereIntersection;

    if (! sphere.intersect(workingLine, frontIntersect, rearIntersect)) {
		// missed the sphere, so hit the plane
		result = planeIntersection;
    }
    else {
		if ( intersectFront == true )
			sphereIntersection = frontIntersect;
		else 
			sphereIntersection = rearIntersect;

		// See if the hit on the sphere is within tolerance.
		// Project it onto the plane, and find the distance to
		// the planeLine.

		Line projectLine(sphereIntersection, sphereIntersection + planeDir);
		Vec3f projectIntersection;
		if (! tolPlane.intersect(projectLine, projectIntersection)) {
			// XXX ERROR Couldn't intersect working line with plane
		}

		float dist = (planeIntersection - planePoint).length();
	
		if (dist < tolDist)
			result = sphereIntersection;
		else
			result = planeIntersection;
    }
    
    lastPoint = result;
    return result;
}

Rotation
SpherePlaneProjector::getRotation(const Vec3f &p1, const Vec3f &p2)
{
    bool tol1 = isWithinTolerance(p1);
    bool tol2 = isWithinTolerance(p2);
    return getRotation(p1, tol1, p2, tol2);
}

Rotation
SpherePlaneProjector::getRotation( const Vec3f &p1, bool tol1,
								   const Vec3f &p2, bool tol2 )
{
    if (tol1 && tol2) {
		// both points in tolerance, rotate about
		// sphere center
	
		return Rotation( p1 - sphere.getCenter(),
						 p2 - sphere.getCenter());
    }
    else if (!tol1 && !tol2) {
		// ??? Code copied from SphereSheet::getRotation
	
		// both points out of tolerance, rotate
		// as if string drawn from p1 to p2

		Vec3f diff = p2 - p1;
		float d = diff.length();
	
		float angle = (sphere.getRadius()==0.0) 
			? 0 : (d / sphere.getRadius());

		Vec3f axis = planeDir.cross(diff);
		axis.normalize();

		return Rotation(axis, angle);
    }
    else {
		// one point in, one point out, so rotate about
		// the center of the sphere from the point on the
		// sphere to the intersection of the plane and the
		// sphere closest to the point off the sphere

		Line planeLine;

		// find the line that lies in the tolerance
		// plane and goes to the point off the sphere
		if (tol1)
			planeLine.setValue(planePoint, p2);
		else
			planeLine.setValue(planePoint, p1);

		// find the point on the sphere along that line
		Vec3f intersection;
		if (! sphere.intersect(planeLine, intersection)) {
			// XXX ERROR: Couldn't intersect plane line with sphere
		}

		if (tol1) {
			// went off sphere
			return
				getRotation(p1, true, intersection, true) *
				getRotation(intersection, false, p2, false);
		}
		else {
			// came on to sphere
			// "Hey cutie. You've got quite a radius..."
			return
				getRotation(p1, false, intersection, false) *
				getRotation(intersection, true, p2, true);
		}
    }
}
