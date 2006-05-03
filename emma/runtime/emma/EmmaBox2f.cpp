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
// inventor/lib/database/src/sb/SbBox.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include <cfloat>
#include <cmath>

#include "EmmaBox2f.h"

using namespace Emma;
using namespace Fusion;

//
// Return the center of a box
//

Vec2f
Box2f::getCenter() const
{
    return Vec2f(0.5f * (min[0] + max[0]),
				 0.5f * (min[1] + max[1]));
}

//
//  Extends Box2f (if necessary) to contain given 2D point
//
void
Box2f::extendBy(const Vec2f &pt)
{
    if (pt[0] < min[0]) min[0] = pt[0];
    if (pt[0] > max[0]) max[0] = pt[0];

    if (pt[1] < min[1]) min[1] = pt[1];
    if (pt[1] > max[1]) max[1] = pt[1];
}

//
// Extends Box2f (if necessary) to contain given Box2f
//
void
Box2f::extendBy(const Box2f &r)
{
    if (r.min[0] < min[0]) min[0] = r.min[0];
    if (r.max[0] > max[0]) max[0] = r.max[0];
    if (r.min[1] < min[1]) min[1] = r.min[1];
    if (r.max[1] > max[1]) max[1] = r.max[1];
}

//
// Returns TRUE if intersection of given point and Box2f is not empty
//
bool
Box2f::intersect(const Vec2f &pt) const
{
    return ((pt[0] >= min[0]) &&
	    (pt[1] >= min[1]) &&
	    (pt[0] <= max[0]) &&
	    (pt[1] <= max[1]));
}

//
// Returns TRUE if intersection of given Box2f and Box2f is not empty
//
bool
Box2f::intersect(const Box2f &r) const
{
    return ((r.max[0] >= min[0]) && (r.min[0] <= max[0]) &&
	    (r.max[1] >= min[1]) && (r.min[1] <= max[1]));
}

//
// Sets Box2f to contain nothing
//
void
Box2f::makeEmpty()
{
    min.setValue( FLT_MAX,  FLT_MAX);
    max.setValue(-FLT_MAX, -FLT_MAX);
}

