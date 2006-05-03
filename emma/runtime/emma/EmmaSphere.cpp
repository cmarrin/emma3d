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
// inventor/lib/database/src/sb/SbSphere.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include <cmath>
#include "EmmaSphere.h"
#include "EmmaLine.h"
#include "EmmaBox3f.h"

using namespace Emma;	
using namespace Fusion;

//////////////////////////////////////////////////////////////////////////////
//
// Sphere class
//
//////////////////////////////////////////////////////////////////////////////

// construct a sphere given a center and radius
Sphere::Sphere(const Vec3f &c, float r)
{
	setValue(c, r);
}

// Change the center and radius
void
Sphere::setValue(const Vec3f &c, float r)
{
    center = c;
    radius = r;
}

//
// Change just the center
//
void
Sphere::setCenter(const Vec3f &c)
{
    center = c;
}

//
// Change just the radius
//
void
Sphere::setRadius(float r)
{
    radius = r;
}

//
// Return a sphere containing a given box
//
void
Sphere::circumscribe(const Box3f &box)
{
    center = 0.5 * (box.getMin() + box.getMax());
    radius = (box.getMax() - center).length();
}

//
// Sphere line intersection - this sets the parameter intersection,
// and returns true if the line and sphere really do intersect.
//
// line-sphere intersection algorithm lifted from Eric Haines chapter in 
// Glassner's "Introduction to Ray Tracing", pp. 35-7
//
bool
Sphere::intersect(const Line &l, Vec3f &intersection) const
{
    float   B,C;	// At^2 + Bt + C = 0, but A is 1 since we normalize Rd
    float   discr;	// discriminant (B^2 - 4AC)
    Vec3f v;
    float   t,sqroot;
    bool  doesIntersect = true;

    // setup B,C
    v = l.getPosition() - center;
    B = 2.0f * (l.getDirection().dot(v));
    C = v.dot(v) - (radius * radius);

    // compute discriminant
    // if negative, there is no intersection
    discr = B*B - 4.0f*C;
    if (discr < 0.0) {
	// line and sphere do not intersect
	doesIntersect = false;
    }
    else {
	// compute t0: (-B - sqrt(B^2 - 4AC)) / 2A  (A = 1)
	sqroot = sqrtf(discr);
	t = (-B - sqroot) * 0.5f;
	if (t < 0.0) {
	    // no intersection, try t1: (-B + sqrt(B^2 - 4AC)) / 2A  (A = 1)
	    t = (-B + sqroot) * 0.5f;
	}

	if (t < 0.0) {
	    // line and sphere do not intersect
	    doesIntersect = false;
	}
	else {
	    // intersection! point is (point + (dir * t))
	    intersection = l.getPosition() + (l.getDirection() * t);
	}
    }

    return doesIntersect;
}

//
// Sphere line intersection - this sets the parameter intersection,
// and returns true if the line and sphere really do intersect.
//
// line-sphere intersection algorithm lifted from Eric Haines chapter in 
// Glassner's "Introduction to Ray Tracing", pp. 35-7
//
bool
Sphere::intersect(const Line &l, Vec3f &enter, Vec3f &exit) const
{
    float   B,C;	// At^2 + Bt + C = 0, but A is 1 since we normalize Rd
    float   discr;	// discriminant (B^2 - 4AC)
    Vec3f v;
    float   sqroot;
    bool  doesIntersect = true;

    // setup B,C
    v = l.getPosition() - center;
    B = 2.0f * (l.getDirection().dot(v));
    C = v.dot(v) - (radius * radius);

    // compute discriminant
    // if negative, there is no intersection
    discr = B*B - 4.0f*C;

    if (discr < 0.0) {
	// line and sphere do not intersect
	doesIntersect = false;
    }
    else {
	sqroot = sqrtf(discr);
	    
	float t0 = (-B - sqroot) * 0.5f;
	enter = l.getPosition() + (l.getDirection() * t0);
	
	float t1 = (-B + sqroot) * 0.5f;
	exit = l.getPosition() + (l.getDirection() * t1);
    }

    return doesIntersect;
}
