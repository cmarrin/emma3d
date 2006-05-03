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
#include "EmmaLine.h"
#include "EmmaPlane.h"
#include "EmmaSphereSectionProjector.h"
#include "FusionRotation.h"

using namespace	Emma;
using namespace	Fusion;

SphereSectionProjector::SphereSectionProjector(
    float tol,
    bool orient)
	: SphereProjector(orient)
{
    setTolerance(tol);
    setRadialFactor(0.0);
}

SphereSectionProjector::SphereSectionProjector(
    const Sphere &s,
    float tol,
    bool orient)
	: SphereProjector(s, orient)
{
    setTolerance(tol);
    setRadialFactor(0.0);
}

Vec3f
SphereSectionProjector::project(const Vec2f &point)
{
    Vec3f result;
    Line workingLine = getWorkingLine(point);

    if (needSetup) {
		setupTolerance();
	}
	
    Vec3f planeIntersection;
    Vec3f sphereIntersection, dontCare;

    bool hitSphere;

    // Depending on whether we are intersecting front or rear, we care 
    // about different arguments returned from intersect
    if ( intersectFront ) {
		hitSphere = sphere.intersect(workingLine, sphereIntersection, dontCare);
	}
    else {
		hitSphere = sphere.intersect(workingLine, dontCare, sphereIntersection);
	}

    if (hitSphere) {
		// drop the sphere intersection onto the tolerance plane

		Line projectLine(sphereIntersection, sphereIntersection + planeDir);
		if (! tolPlane.intersect(projectLine, planeIntersection)) {
			// XXX ERROR: Couldn't intersect working line with plane
		}
	}
    else if (! tolPlane.intersect(workingLine, planeIntersection)) {
		// XXX ERROR: Couldn't intersect working line with plane
	}
    float dist = (planeIntersection - planePoint).length();

    if (dist < tolDist) {
		if (! hitSphere) {
			// XXX ERROR: "Couldn't intersect with sphere"
		}
		result = sphereIntersection;
    }
    else {
		result = planeIntersection;
    }

    lastPoint = result;
    return result;
}


void
SphereSectionProjector::setTolerance(float t)
{
    if (t < 0.0) {
		// XXX ERROR Tolerance cannot be less than 0.0
		assert( false );
		t = 0.0;
    }
    else if (t > 1.0) {
		// XXX ERROR: Tolerance cannot be greater than 1.0
		assert( false );
		t = 1.0;
    }

    tolerance = t;
    needSetup = true;
}


bool
SphereSectionProjector::isWithinTolerance(const Vec3f &point)
{
    if (needSetup) {
		setupTolerance();
	}

    // Drop a perpendicular from the point to the tolerance
    // plane
    Vec3f planeIntersection;
    Line line(point, point + planeDir);

    if (! tolPlane.intersect(line, planeIntersection)) {
		// XXX ERROR: Couldn't intersect with plane
		return false;
    }

    float dist = (planeIntersection - planePoint).length();

    // Need to give a little slack to allow for fp precision
    // Err on the side of returning this point out of tolerance
    // so that it is easier to get pure roll.
    // ??? Seems like a lot of fudge, doesn't it? Perhaps this
    // should relate to the radius of the sphere, or be
    // a percentage of the tolerance.
    return (dist < (tolDist - .001));
}

void
SphereSectionProjector::setupTolerance()
{
    // Find the intersection point on the tolerance plane.
    // The plane may either be in working space, or always
    // oriented towards the eye.

    // find orientation of the tolerance plane, in working space
    if (orientToEye) {
		if (viewVol.getProjectionType() == ViewVolume::PERSPECTIVE) {
			// find the projection point in working space coords
			Vec3f workingProjPoint;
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

    // distance from planePoint to edge of tolerance ring
    tolDist = sphere.getRadius() * tolerance;

    // find disntance from the center of the sphere to the tolerance
    // plane
    planeDist =
		sqrtf((sphere.getRadius()*sphere.getRadius()) -
			  (tolDist * tolDist));

    // If we are intersecting with the back half of the sphere, then
    // face the plane the other way.
    if ( intersectFront == false )
		planeDir *= -1.0;

    // plane given direction and point to pass through
    planePoint = sphere.getCenter() + planeDist*planeDir;

    tolPlane = Plane(planeDir, planePoint);

    needSetup = false;
}

Rotation
SphereSectionProjector::getRotation(const Vec3f &p1, const Vec3f &p2)
{
    bool tol1 = isWithinTolerance(p1);
    bool tol2 = isWithinTolerance(p2);

    if (tol1 && tol2) {
		// both points in tolerance, rotate about
		// sphere center
		return Rotation(p1 - sphere.getCenter(),
						p2 - sphere.getCenter());
    }
    else if (!tol1 && !tol2) {
		// both points out of tolerance, rotate about
		// plane point

		// Would like to just use this:
		Rotation badRot = Rotation(p1 - planePoint, p2 - planePoint);
		// but fp instablity gives back a goofy axis, so we don't get
		// pure roll.

		// So we need to snap the axis to be parallel to plane dir
		Vec3f badAxis; float goodAngle;
		badRot.getValue(badAxis, goodAngle);

		Vec3f goodAxis;
		if (badAxis.dot(planeDir) > 0.0)
			goodAxis = planeDir;
		else 	    
			goodAxis = -planeDir;

		Rotation rollRot(goodAxis, goodAngle);

		//Now find rotation in the direction perpendicular to this:
		Vec3f diff1 = p1 - planePoint;
		Vec3f diff2 = p2 - planePoint;
		float d = diff2.length() - diff1.length();

		// Check for degenerate cases
		float theta = d / sphere.getRadius();
		if ( fabs(theta) < 0.000001 || fabs(theta) > 1.0 )
			return rollRot;

		diff1.normalize();
		Vec3f pullAxis = planeDir.cross( diff1 );
		pullAxis.normalize();
		Rotation pullRot(pullAxis, getRadialFactor() * theta );

		Rotation totalRot = rollRot * pullRot;
		return totalRot;

    }
    else {
		// one point in, one point out, so rotate about
		// the center of the sphere from the point on the
		// sphere to the intersection of the plane and the
		// sphere closest to the point off the sphere

		Line planeLine;
		Vec3f intersection;

		if (tol1) {
			planeLine.setValue(planePoint, p2);
		}
		else {
			planeLine.setValue(planePoint, p1);
		}

		if (! sphere.intersect(planeLine, intersection)) {
			// XXX ERROR: Couldn't intersect plane line with sphere
		}
		if (tol1) {
			// went off sphere
			return Rotation(
				p1 - sphere.getCenter(),
				intersection - sphere.getCenter());
		}
		else {
			// came on to sphere
			// "Hey cutie. You've got quite a radius..."
			return Rotation(
				intersection - sphere.getCenter(),
				p2 - sphere.getCenter());
		}
    }
}
