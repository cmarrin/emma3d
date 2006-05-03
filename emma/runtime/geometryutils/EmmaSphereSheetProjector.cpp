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
// lib/database/src/sb/projectors/SbSphereSheetProjector.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#define _USE_MATH_DEFINES
#include <cmath>
#include "EmmaSphereSheetProjector.h"
#include "EmmaLine.h"
#include "EmmaMatrix.h"
#include "EmmaPlane.h"
#include "EmmaSphere.h"
#include "FusionRotation.h"

using namespace	Emma;
using namespace	Fusion;
	
SphereSheetProjector::SphereSheetProjector(bool orient)
	: SphereProjector(orient)
{
}

SphereSheetProjector::SphereSheetProjector(
    const Sphere &s,
    bool orient)
	: SphereProjector(s, orient)
{
}

Vec3f
SphereSheetProjector::project(const Vec2f &point)
{
    Vec3f result;
    Line workingLine = getWorkingLine(point);

    if (needSetup) {
		setupPlane();
	}

    Vec3f planeIntersection;

    Vec3f sphereIntersection, dontCare;
    bool hitSphere;
    if ( intersectFront == true ) {
		hitSphere = sphere.intersect(workingLine, sphereIntersection, dontCare);
	}
    else {
		hitSphere = sphere.intersect(workingLine, dontCare, sphereIntersection);
	}

    if (hitSphere) {
		// drop the sphere intersection onto the tolerance plane
	
		Line projectLine(sphereIntersection, sphereIntersection + planeDir);

		if (! tolPlane.intersect(projectLine, planeIntersection)) {
			//XXX ERROR: Couldn't intersect working line with plane!!
		}
    }
    else if (! tolPlane.intersect(workingLine, planeIntersection))
	{
		// XXX ERROR: Couldn't intersect with plane
	}
    
    // Two possibilities:
    // (1) Intersection is on the sphere inside where the sheet
    //	    hits it
    // (2) Intersection is off sphere, or on sphere but on the sheet
    float dist = (planeIntersection - planePoint).length();
	
    // distance on the plane from the center
    // to the projection of the point where 
    // the sphere meets the hyperbolic sheet
    float sphereSheetDist = (float)(sphere.getRadius() * M_SQRT1_2);

    if (dist < sphereSheetDist) {
		// project onto sphere
		if (! hitSphere) {
			// XXX ERROR: Couldn't intersect with sphere
		}
		result = sphereIntersection;
    }
    else {
		// The equation of a hyperbola in the first quadrant with the
		// axes as its limits is :  y = f * 1/x
		// At the 45 degree point of both the sphere and the
		// hyperbola, x and y will be equal, and sqrt(x^2+y^2) will
		// equal radius.  Therefore, letting x = y:
		// sqrt(2 * x^2) = r --> r^2 / 2 = x^2
		// and:
		// x = f / x --> f = x^2 = r^2 / 2
		//
		// , the equation of the hyperbola is just:
		// y = r^2 / 2 * 1/x
		//
		// In terms of a sphere in working space, y
		// is the offsetDist from the plane,
		// and x is dist from the planePoint.
		float r = sphere.getRadius();
		float f = r*r/2.0f;
		float offsetDist = f / dist;
	    
		Vec3f offset;
		if (orientToEye) {
			if (viewVol.getProjectionType() == ViewVolume::PERSPECTIVE)
				offset = workingProjPoint - planeIntersection;
			else
				worldToWorking.multDirMatrix(viewVol.zVector(), offset);
		
			offset.normalize();
		}
		else {
			offset.setValue(0,0,1);
		}

		if ( intersectFront == false ) {
			offset *= -1.0;
		}
	    
		offset *= offsetDist;
		result = planeIntersection + offset;
    }

    lastPoint = result;
    return result;
}


void
SphereSheetProjector::setupPlane()
{
    // Find the intersection point on the tolerance plane.
    // The plane may either be in working space, or always
    // oriented towards the eye.

    // find orientation of the tolerance plane
    if (orientToEye) {
		if (viewVol.getProjectionType() == ViewVolume::PERSPECTIVE) {
			// find the projection point in working space coords
			worldToWorking.multVecMatrix(
				viewVol.getProjectionPoint(), workingProjPoint);
	
			planeDir = workingProjPoint - sphere.getCenter();
		}
		else {
			// Use the projection direction in an orthographic
			// view vol
			worldToWorking.multDirMatrix(viewVol.zVector(), planeDir);
		}	 
		planeDir.normalize();
    }
    else {
		planeDir.setValue(0,0,1);
    }

    if ( intersectFront == false ) {
		planeDir *= -1.0;
	}

    // for SphereSheetProjectors, the plane always passed
    // through the origin
    planeDist = 0.0;

    // plane given direction and distance to origin
    planePoint = sphere.getCenter();
    tolPlane = Plane(planeDir, planePoint);
    
    needSetup = false;
}


Rotation
SphereSheetProjector::getRotation(const Vec3f &p1, const Vec3f &p2)
{
    // Bad Method - 
    // Makes the amount of rotation falls off as you travel along
    // the hyperbolic sheet, which makes z-rotations more and more
    // dominant as you get farther away from the center of the window.
    // return Rotation(
    //    p1 - sphere.getCenter(),
    //    p2 - sphere.getCenter());

    // Good Method -	
    // Use the axis defined by the vectors (p1, p2),
    // but use the 2D distance between the points (p1, p2) to generate
    // the angle to rotate through.  The amount to rotate will be
    // equivalent to the rotation that would occur if both p1 and p2
    // were on the ballSize-sized sphere, so the equation is:
    // sin(1/2 angle) = (1/2 d) / ballSize
    // angle = 2 * asin(d / (2 * ballSize))
    //
    // Caveat: The angle gets so small as you
    // move away from the sphere, the cross product becomes
    // unreliable. Thus this projector is only really good
    // for large trackballs.

    Vec3f diff = p2 - p1;
    float d = diff.length();
	
    // Check for degenerate cases
    float t = (float)(d / (2.0 * sphere.getRadius()));
    if (t < 0.000001) {
		return Rotation::identity(); // Too close; no rotation
	}
    else if (t > 1.0) {
		return Rotation::identity(); // Too much; bag it
	}

    float angle = (float)(2.0 * asin(t));

    Vec3f v1(p1 - planePoint);
    Vec3f v2(p2 - planePoint);
    Vec3f axis = v1.cross(v2);
    axis.normalize();

    return Rotation(axis, angle);
}
