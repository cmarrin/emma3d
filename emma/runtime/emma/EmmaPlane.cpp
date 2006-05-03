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
// inventor/lib/database/src/sb/SbPlane.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include <cmath>
#include "EmmaLine.h"
#include "EmmaPlane.h"
#include "EmmaMatrix.h"
#include "FusionVec4f.h"

using namespace Emma;
using namespace Fusion;

//////////////////////////////////////////////////////////////////////////////
//
// Plane class
//
//////////////////////////////////////////////////////////////////////////////

// construct a plane given 3 points 
Plane::Plane(const Vec3f &p0, const Vec3f &p1, const Vec3f &p2)
{
    myNormal = (p1 - p0).cross(p2 - p0);
    myNormal.normalize();
    myD = myNormal.dot(p0);
}

// construct a plane given normal and a point to pass through
Plane::Plane(const Vec3f &n, const Vec3f &p)
{
    myNormal = n;
    myNormal.normalize();
    myD = myNormal.dot(p);
}


// Returns normal and D
void	
Plane::getValue(Vec3f& normal, float& D) const
{
    normal = myNormal;
	D = myD;
}


// Sets the normal and D
void
Plane::setValue(const Vec3f& normal, float D)
{
    myNormal = normal;
	myD = D;
}

void
Plane::transform(const Matrix& mat, bool matIsInvTranspose)
{
	Vec4f planeEq(myNormal[0], myNormal[1], myNormal[2], myD);
	Vec4f xPlaneEq;

	if (!matIsInvTranspose) {
		Matrix transposeMatrix = mat.transpose();

		Matrix invTransposeMatrix = transposeMatrix.inverse();

		invTransposeMatrix.multVecMatrix(planeEq, xPlaneEq);
	} else {
		mat.multVecMatrix(planeEq, xPlaneEq);
	}

	myNormal.setValue(xPlaneEq[0], xPlaneEq[1], xPlaneEq[2]);
	myNormal.normalize();

	myD = xPlaneEq[3];
}

bool
Plane::isInHalfSpace(const Vec3f &point) const
{
    // Multiply point by plane equation coefficients, compare distances
    return point.dot(myNormal) >= myD;
}


bool
Plane::intersect(const Line &l, Vec3f &intersection) const
{
    float t, denom;

    // solve for t:
    //  n . (l.p + t * l.d) - d == 0

    denom = myNormal.dot(l.getDirection());
    if ( denom == 0.0 ) return false;

    //  t = - (n . l.p - d) / (n . l.d)
    t = - (myNormal.dot(l.getPosition()) - myD) / denom;

    intersection = l.getPosition() + t * l.getDirection();
    return true;
}


float
Plane::distFromPlane(const Vec3f& point)
{
	return myNormal.dot(point) + myD;
}
