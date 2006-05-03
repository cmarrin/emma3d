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
// lib/database/src/sb/SbView.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#define _USE_MATH_DEFINES   // get M_PI_2
#include <cmath>
#include <FusionVec2f.h>
#include <FusionRotation.h>
#include "EmmaViewVolume.h"
#include "EmmaBox2f.h"
#include "EmmaBox3f.h"
#include "EmmaLine.h"
#include "EmmaMatrix.h"
#include "EmmaPlane.h"

using namespace Emma;
using namespace Fusion;

ViewVolume::ViewVolume()
{
}

Matrix
ViewVolume::getMatrix() const
{
    Matrix affine, proj;
    getMatrices(affine, proj);

    return affine.multRight( proj );
}

void
ViewVolume::getMatrices(Matrix &affine, Matrix &proj) const
{
    Matrix skewMat;

    Vec3f right = lrfO - llfO;
    Vec3f up = ulfO - llfO;

    float width = right.length();
    float height = up.length();

    //
    // skewMat is the matrix that would take a nice orthogonal view volume
    // that is aligned with x,y and neg-z and skew it to this view volume, 
    // based on llfO being at the origin.
    //
    skewMat[0][0] = right[0]/width;
    skewMat[0][1] = right[1]/width;
    skewMat[0][2] = right[2]/width;
    skewMat[0][3] = 0;

    skewMat[1][0] = up[0]/height;
    skewMat[1][1] = up[1]/height;
    skewMat[1][2] = up[2]/height;
    skewMat[1][3] = 0;

    skewMat[2][0] = -projDir[0];
    skewMat[2][1] = -projDir[1];
    skewMat[2][2] = -projDir[2];
    skewMat[2][3] = 0;

    skewMat[3][0] = 0;    
    skewMat[3][1] = 0;    
    skewMat[3][2] = 0;    
    skewMat[3][3] = 1;

    // Therefore, its inverse takes our probably rotated and potentially
    // skewed view volume and makes it orthogonal (unskewed) and aligned
    // with neg-z axis
    Matrix skewMatInv = skewMat.inverse();

    affine.setTranslate(-(llfO+projPoint));
    affine.multRight( skewMatInv );

    Vec3f eye;
    affine.multVecMatrix(projPoint, eye);

    Matrix moveToEye;
    moveToEye.setTranslate(- eye);
    affine.multRight( moveToEye );

    Vec3f llfEye, lrfEye, ulfEye;
    skewMatInv.multVecMatrix(llfO, llfEye);
    skewMatInv.multVecMatrix(lrfO, lrfEye);
    skewMatInv.multVecMatrix(ulfO, ulfEye);

    proj = Matrix::getIdentityMatrix();

    // Convenient stuff for building the projection matrices
    float rightMinusLeft = lrfEye[0] - llfEye[0];
    float rightPlusLeft = lrfEye[0] + llfEye[0];

    float topMinusBottom = ulfEye[1] - llfEye[1];
    float topPlusBottom = ulfEye[1] + llfEye[1];

    const float & farMinusNear = nearToFar;
    float far = nearDist + nearToFar;
    float farPlusNear = far + nearDist;

    if (type == ORTHOGRAPHIC) {
		proj[0][0] =   2.0f / rightMinusLeft;
		proj[1][1] =   2.0f / topMinusBottom;
		proj[2][2] =  -2.0f / farMinusNear;

		proj[3][0] = - rightPlusLeft / rightMinusLeft;
		proj[3][1] = - topPlusBottom / topMinusBottom;
		proj[3][2] = - farPlusNear / farMinusNear;
    }
    else {			// type == PERSPECTIVE

		proj[0][0] = 2.0f * nearDist / rightMinusLeft;

		proj[1][1] = 2.0f * nearDist / topMinusBottom;

		proj[2][0] = rightPlusLeft / rightMinusLeft;
		proj[2][1] = topPlusBottom / topMinusBottom;
		proj[2][2] = - farPlusNear / farMinusNear;
		proj[2][3] = - 1.0f;

		proj[3][2] = - 2.0f * nearDist * far / farMinusNear;
		proj[3][3] = 0.0;
    }
}


Matrix
ViewVolume::getCameraSpaceMatrix() const
{
    Matrix	m, m2;

    // Translate projPoint to (0,0,0)
    m.setTranslate(- projPoint);

    // Rotate projDir into negative z axis
	m2.setRotate( Fusion::Rotation(projDir, Vec3f(0.0, 0.0, -1.0)) );
    m *= m2;

    return m;
}

void
ViewVolume::projectPointToLine(const Vec2f &pt,
							   Vec3f &line0, Vec3f &line1) const
{
    float ptx = (float)(2.0 * pt[0] - 1.0);
    float pty = (float)(2.0 * pt[1] - 1.0);
    Matrix mat = getMatrix().inverse();
    float x, y, z, w;

    /* ptz = -1 */
    x = ptx*mat[0][0] + pty*mat[1][0] - mat[2][0] + mat[3][0];
    y = ptx*mat[0][1] + pty*mat[1][1] - mat[2][1] + mat[3][1];
    z = ptx*mat[0][2] + pty*mat[1][2] - mat[2][2] + mat[3][2];
    w = ptx*mat[0][3] + pty*mat[1][3] - mat[2][3] + mat[3][3];
    line0[0] = x/w;
    line0[1] = y/w;
    line0[2] = z/w;

    /* ptz = +1 */
    x += (float)(2.0 * mat[2][0]);
    y += (float)(2.0 * mat[2][1]);
    z += (float)(2.0 * mat[2][2]);
    w += (float)(2.0 * mat[2][3]);
    line1[0] = x/w;
    line1[1] = y/w;
    line1[2] = z/w;
}

void
ViewVolume::projectPointToLine(const Vec2f &pt, Line &line) const
{
    Vec3f p0, p1;
    projectPointToLine(pt, p0, p1);
    line.setValue(p0, p1);
}

void
ViewVolume::projectToScreen(const Vec3f &src, Vec3f &dst) const
{
    Matrix mat = getMatrix();

    mat.multVecMatrix(src, dst);

    // dst will now range from -1 to +1 in x, y, and z. Normalize this
    // to range from 0 to 1.
    dst[0] = (float)((1.0 + dst[0]) / 2.0);
    dst[1] = (float)((1.0 + dst[1]) / 2.0);
    dst[2] = (float)((1.0 + dst[2]) / 2.0);
}

Plane
ViewVolume::getPlane(float distFromEye) const
{
    return Plane(-projDir, projPoint + distFromEye * projDir);
}

Vec3f
ViewVolume::getSightPoint(float distFromEye) const
{
    return projPoint + distFromEye * projDir;
}

Vec3f
ViewVolume::getPlanePoint(float distFromEye, const Vec2f &normPoint) const
{
    Line	line;
    Vec3f	point;
    Plane	plane = getPlane(distFromEye);

    // Project screen point to line through view volume
    projectPointToLine(normPoint, line);

    // This intersection should always be valid, since the plane is
    // parallel to the near plane
    plane.intersect(line, point);

    return point;
}

Rotation
ViewVolume::getAlignRotation(bool rightAngleOnly) const
{
    Vec3f	yAxis(0.0, 1.0, 0.0);
    Vec3f	up    = ulfO - llfO;
    Vec3f	right = lrfO - llfO;
    Vec3f	newRight;
    Matrix	rotMat;
    Rotation	result;

    up.normalize();
    right.normalize();

    if (! rightAngleOnly) {

	// First rotate so that y-axis becomes "up".
	result.setValue(yAxis, up);

	// Then rotate about "up" so the x-axis becomes "right".
	rotMat.setRotate(result);
	rotMat.multDirMatrix(Vec3f(1.0, 0.0, 0.0), newRight);

	// Need to make certain that the rotation is phrased as a rot
	// about the y axis.  If we just use
	// Rotation(newRight,right), in the case where 'newRight' is
	// opposite direction of 'right' the algorithm gives us a 180
	// degree rot about z, not y, which screws things up.
	float thetaCos = newRight.dot(right);
	if (thetaCos < -0.99999) {
	    result *= Rotation( Vec3f(0,1,0), 3.14159f );
	}
	else {
	    result *= Rotation(newRight, right);
	}
    }

    else {
	Rotation	rotToUp, rot1, rot2;
	Vec3f		vec;
	float		d, max;
	int		i;

	// Rotate to get the best possible rotation to put Y close to "up"
	rotToUp.setValue(yAxis, up.getClosestAxis());

	// Rotate to get the best possible rotation to put X close to "right".
	rotMat.setRotate(rotToUp);
	rotMat.multDirMatrix(Vec3f(1.0, 0.0, 0.0), newRight);

	// Find which of the 4 rotations that are multiples of 90
	// degrees about the y-axis brings X closest to right

	max = -237.4f;

	for (i = 0; i < 4; i++) {

	    // Rotate by -90, 0, 90, 180 degrees
	    rot1.setValue(yAxis, (float)((i-1) * M_PI_2));

	    rot2 = rot1 * rotToUp;
	    rotMat.setRotate(rot2);
	    rotMat.multDirMatrix(newRight, vec);
	    d = vec.dot(right);
	    if (d > max) {
		result = rot2;
		max = d;
	    }
	}
    }

    return result;
}

float
ViewVolume::getWorldToScreenScale(const Vec3f &worldCenter,
								  float normRadius) const
{
    // Project worldCenter into normalized coordinates
    Vec3f normCenter3;
    projectToScreen(worldCenter, normCenter3);
    Vec2f normCenter( normCenter3[0], normCenter3[1] );


    // This method really behaves best if you keep the normalized
    // points within the (0,0) (1,1) range.  So we shift the
    // normCenter if necessary
    bool centerShifted = false;
    if ( normCenter[0] < 0.0 ) {
	 normCenter[0] = 0.0;
         centerShifted = true;
    }
    if ( normCenter[0] > 1.0 ) {
	 normCenter[0] = 1.0;
         centerShifted = true;
    }
    if ( normCenter[1] < 0.0 ) {
	 normCenter[1] = 0.0;
         centerShifted = true;
    }
    if ( normCenter[1] > 1.0 ) {
	 normCenter[1] = 1.0;
         centerShifted = true;
    }

    // We'll either take the distance between a point that's offset
    // vertically or horizontally from the original point.  This
    // depends on the aspect ratio of the view.
    //
    // If it's wider-than-tall, we'll use the vertical offset since
    // the area subtended in the world will not change vertically as
    // we stretch horizontally until we reach a square aspec.
    //
    // If it's taller-than-wide, we'll use the hozizontal offset for
    // similar reasons.  Also, we'll offset up or down depending on
    // which brings us more toward the center of the viewport, where
    // results are better.

    // Should we use a vertical or horizontal offset?
    bool goVertical = (getWidth() > getHeight());

    // Pick a point that is normRadius away from normCenter in the 
    // desired direction.,
    Vec2f     offsetPoint = normCenter;
    if ( goVertical ) {
		if (offsetPoint[1] < 0.5) {
			offsetPoint[1] += normRadius;
		}
		else {
			offsetPoint[1] -= normRadius;
		}
    }
    else {
		if (offsetPoint[0] < 0.5) {
			offsetPoint[0] += normRadius;
		}
		else {
			offsetPoint[0] -= normRadius;
		}
    }

    // The original method only works for perspective projections. The
    // problem is in construction of 'plane.' For an ortho view, this
    // should be a plane at the location worldCenter, but with a
    // normal in the direction parallel to our line.

    // Find centerLine, the line you get when you project normCenter into
    // the scene.
    Line	centerLine;
    projectPointToLine(normCenter, centerLine);

    // Find the plane that passes through worldCenter and is
    // perpendicular to the centerLine
    Vec3f	norm = centerLine.getDirection();
    norm.normalize();
    Plane plane(norm, worldCenter);

    // Project offsetPoint onto that plane and return distance from
    // worldCenter.
    Line offsetLine;
    projectPointToLine(offsetPoint, offsetLine);

    // Intersect centerLine with the plane to get the location of normCenter
    // projected onto that plane.  If we didn't need to shift the normCenter 
    // then this is just the same as worldCenter
    Vec3f worldSeedPoint = worldCenter;

    if ( centerShifted == true ) {
		bool isOk = plane.intersect(centerLine, worldSeedPoint);

		if ( !isOk ) {
			// intersection did not succeeded, just return a value of 1
			return 1.0;
		}
    }

    // Fix uninitialized memory read.  We need to check if the plane
    // intersection is successful, and if not we must not use results
    // to calculate an answer.  Instead, if the plane intersection
    // fails, we return 1.0
    Vec3f	worldOffsetPoint;
    bool isOk = plane.intersect(offsetLine, worldOffsetPoint);

    if ( !isOk ) {
		// intersection did not succeeded, just return a value of 1
		return 1.0;
    }

    // intersection succeeded. return dist from worldCenter
    float answerDist = (worldSeedPoint - worldOffsetPoint).length();

    return answerDist;
}

Vec2f
ViewVolume::projectBox(const Box3f &box) const
{
    Vec3f	min, max, screenPoint[8];

    box.getBounds(min, max);

    // Project points to (0 <= x,y,z <= 1) screen coordinates
    projectToScreen(Vec3f(min[0], min[1], min[2]), screenPoint[0]);
    projectToScreen(Vec3f(min[0], min[1], max[2]), screenPoint[1]);
    projectToScreen(Vec3f(min[0], max[1], min[2]), screenPoint[2]);
    projectToScreen(Vec3f(min[0], max[1], max[2]), screenPoint[3]);
    projectToScreen(Vec3f(max[0], min[1], min[2]), screenPoint[4]);
    projectToScreen(Vec3f(max[0], min[1], max[2]), screenPoint[5]);
    projectToScreen(Vec3f(max[0], max[1], min[2]), screenPoint[6]);
    projectToScreen(Vec3f(max[0], max[1], max[2]), screenPoint[7]);

    // Find the encompassing 2d box (-1 <= x,y <= 1)
    Box2f	fBox;
    for (int i = 0; i < 8; i++)
	fBox.extendBy(Vec2f(screenPoint[i][0], screenPoint[i][1]));

    // Return size of box
    Vec2f	size;
    fBox.getSize(size[0], size[1]);
    return size;
}

ViewVolume
ViewVolume::narrow(float left, float bottom, float right, float top) const
{
    ViewVolume vv;

    vv.type = type;
    vv.projPoint = projPoint;
    vv.projDir = projDir;
    vv.llfO = (lrfO - llfO) * left  + (ulfO - llfO) * bottom + llfO;
    vv.lrfO = (lrfO - llfO) * right + (ulfO - llfO) * bottom + llfO;
    vv.ulfO = (lrfO - llfO) * left  + (ulfO - llfO) * top    + llfO;
    vv.llf = vv.llfO + vv.projPoint;  // For compatibility
    vv.lrf = vv.lrfO + vv.projPoint;
    vv.ulf = vv.ulfO + vv.projPoint;
    vv.nearDist  = nearDist;
    vv.nearToFar = nearToFar;

    return vv;
}

void
ViewVolume::ortho(float left, float right,
		    float bottom, float top,
		    float near, float far)
{
    type = ORTHOGRAPHIC;
    projPoint	= Vec3f(0.0, 0.0, 0.0);
    projDir	= Vec3f(0.0, 0.0, -1.0);
    llfO	= Vec3f(left,  bottom, -near);
    lrfO	= Vec3f(right, bottom, -near);
    ulfO	= Vec3f(left,  top,    -near);
    llf		= llfO + projPoint;  // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;
    nearDist	= near;
    nearToFar	= far - near;
}

void
ViewVolume::perspective(float fovy, float aspect,
			  float near, float far)
{
    float tanfov = (float)(tan(fovy / 2.0));

    type = PERSPECTIVE;

    projPoint.setValue(0.0, 0.0, 0.0);
    projDir.setValue(0.0, 0.0, -1.0);
    llfO[2] = lrfO[2] = ulfO[2] = - near;

    ulfO[1] = near * tanfov;
    llfO[1] = lrfO[1] = - ulfO[1];
    ulfO[0] = llfO[0] = aspect * llfO[1];
    lrfO[0] = - llfO[0];

    llf		= llfO + projPoint; // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;

    nearDist  = near;
    nearToFar = far - near;
}

void
ViewVolume::translateCamera(const Vec3f &v)
{
    projPoint	+= v;
    llf		+= v;
    lrf		+= v;
    ulf		+= v;
}

void
ViewVolume::rotateCamera(const Rotation &r)
{
    Matrix	m;
    m.setRotate(r);

    m.multDirMatrix(projDir, projDir);

    m.multDirMatrix(llfO, llfO);
    m.multDirMatrix(lrfO, lrfO);
    m.multDirMatrix(ulfO, ulfO);

    llf		= llfO + projPoint; // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;
}

Vec3f
ViewVolume::zVector() const
{
    Plane	plane;

    // note dependency on how the plane is calculated: we want the
    // returned vector to point away from the projDir
    plane = Plane(llfO, ulfO, lrfO);

    // If we wanted a world-space plane, would also have to translate
    // it to projPoint.  But all we're interested in here is the normal:
    return - plane.getNormal();
}

ViewVolume
ViewVolume::zNarrow(float near, float far) const
{
    Plane		plane;
    ViewVolume	narrowed;
    Vec3f		zVec = zVector();

    // make sure we aren't expanding the volume
    if (near > 1.0)
		near = 1.0;
    if (far < 0.0)
		far = 0.0;

    narrowed.type	= type;
    narrowed.projPoint	= projPoint;
    narrowed.projDir	= projDir;

    // the near-to-far distance can be calculated from the new near
    // and far values
    narrowed.nearDist	= near;
    narrowed.nearToFar	= (near - far) * nearToFar;

    // the new near plane
    // find the old near plane
    plane = Plane(zVec, llfO);
    // offset it
    plane.offset((float)((near - 1.0) * nearToFar));

    // intersect various lines with the new near plane to find the new
    // info for the view volume
    if (type == ORTHOGRAPHIC) {
		plane.intersect(Line(llfO, llfO + projDir), narrowed.llfO);
		plane.intersect(Line(lrfO, lrfO + projDir), narrowed.lrfO );
		plane.intersect(Line(ulfO, ulfO + projDir), narrowed.ulfO );
    }
    else {				// type == PERSPECTIVE
		Vec3f origin(0,0,0);
		plane.intersect(Line(origin, llfO), narrowed.llfO );
		plane.intersect(Line(origin, lrfO), narrowed.lrfO );
		plane.intersect(Line(origin, ulfO), narrowed.ulfO );
    }

    narrowed.llf = narrowed.llfO+narrowed.projPoint;  // For compatibility
    narrowed.lrf = narrowed.lrfO+narrowed.projPoint;
    narrowed.ulf = narrowed.ulfO+narrowed.projPoint;

    return narrowed;
}

void
ViewVolume::scale(float factor)
{
    // Don't like negative factors:
    if (factor < 0) factor = -factor;

    // Compute amount to move corners
    float	diff = (float)((1.0 - factor) / 2.0);

    // Find vectors from lower left corner to lower right corner and
    // to upper left corner and scale them
    Vec3f	widthVec  = diff * (lrfO - llfO);
    Vec3f	heightVec = diff * (ulfO - llfO);

    // Move all corners in correct direction
    llfO += ( heightVec + widthVec);
    lrfO += ( heightVec - widthVec);
    ulfO += (-heightVec + widthVec);

    llf		= llfO + projPoint;  // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;
}

void
ViewVolume::scaleWidth(float ratio)
{
    // Don't like negative ratios:
    if (ratio < 0) ratio = -ratio;

    // Find vector from lower left corner to lower right corner
    Vec3f	widthVec = lrfO - llfO;

    // Compute amount to move corners left or right and scale vector
    widthVec *= (float)((1.0 - ratio) / 2.0);

    // Move all corners in correct direction
    llfO += widthVec;
    ulfO += widthVec;
    lrfO -= widthVec;

    llf		= llfO + projPoint;  // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;
}

void
ViewVolume::scaleHeight(float ratio)
{
    // Don't like negative ratios:
    if (ratio < 0) ratio = -ratio;

    // Find vector from lower left corner to upper left corner
    Vec3f	heightVec = ulfO - llfO;

    // Compute amount to move corners up or down and scale vector
    heightVec *= (float)((1.0 - ratio) / 2.0);

    // Move all corners in correct direction
    llfO += heightVec;
    lrfO += heightVec;
    ulfO -= heightVec;

    llf		= llfO + projPoint;  // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;
}

ViewVolume
ViewVolume::narrow(const Box3f &box) const
{
    ViewVolume	view;
    const Vec3f	&max = box.getMax(), &min = box.getMin();

    view = narrow(min[0], min[1], max[0], max[1]);

    return view.zNarrow(max[2], min[2]);
}

void
ViewVolume::transform(const Matrix &matrix)
{
    ViewVolume xfVol;
    Vec3f nearPt, farPt;

    xfVol.type = type;
    matrix.multVecMatrix(projPoint, xfVol.projPoint);
    matrix.multDirMatrix(projDir, xfVol.projDir);
    xfVol.projDir.normalize();

    // Matrices that translate to/from origin-centered space.
    // We want to find llf', and we know that:
    // llf'+projPoint' = matrix*(llf+projPoint)

    matrix.multVecMatrix((llfO+projPoint), xfVol.llfO);
    xfVol.llfO -= xfVol.projPoint;
    matrix.multVecMatrix((lrfO+projPoint), xfVol.lrfO);
    xfVol.lrfO -= xfVol.projPoint;
    matrix.multVecMatrix((ulfO+projPoint), xfVol.ulfO);
    xfVol.ulfO -= xfVol.projPoint;

    matrix.multVecMatrix(projPoint + nearDist * projDir, nearPt);
    matrix.multVecMatrix(projPoint + (nearDist + nearToFar) * projDir, farPt);
    xfVol.nearDist = (nearPt - xfVol.projPoint).length();
    if (nearDist < 0)
	xfVol.nearDist = -xfVol.nearDist;
    xfVol.nearToFar = (farPt - xfVol.projPoint).length() - xfVol.nearDist;

    *this = xfVol;

    // Check for inside-out view volume:
    Vec3f wVec = lrfO-llfO;
    Vec3f hVec = ulfO-llfO;
    if ((hVec.cross(wVec)).dot(projDir) <= 0.0) {
	// Swap left and right:
	Vec3f temp = llfO;
	llfO = lrfO;
	lrfO = temp;
	ulfO = llfO+hVec;
    }

    llf		= llfO + projPoint;  // For compatibility
    lrf		= lrfO + projPoint;
    ulf		= ulfO + projPoint;
}

bool
ViewVolume::intersect(const Vec3f &point) const
{
    // Transform point to origin:
    Vec3f pt = point - projPoint;

    // Compare the point with all 6 planes of the view volume
    Vec3f origin(0,0,0);

    if (type == PERSPECTIVE) {
	// Left plane is formed from origin, llfO, ulfO
	Plane leftPlane(origin, llfO, ulfO);
	if (! leftPlane.isInHalfSpace(pt))
	    return false;

	// Figure out urf point:
	Vec3f urfO = lrfO + (ulfO - llfO);
	// Right is origin, urfO, lrfO
	Plane rightPlane(origin, urfO, lrfO);
	if (! rightPlane.isInHalfSpace(pt))
	    return false;

	// Near is lrfO, llfO, ulfO:
	Plane nearPlane(lrfO, llfO, ulfO);
	if (! nearPlane.isInHalfSpace(pt))
	    return false;

	// Far is near points in opposite order, translated to far plane:
	Vec3f farOffset = nearToFar * projDir;
	Plane farPlane(ulfO+farOffset, llfO+farOffset, lrfO+farOffset);
	if (! farPlane.isInHalfSpace(pt))
	    return false;

	// Bottom is origin, lrfO, llfO
	Plane bottomPlane(origin, lrfO, llfO);
	if (! bottomPlane.isInHalfSpace(pt))
	    return false;

	// Finally, top is origin, ulfO, urfO
	Plane topPlane(origin, ulfO, urfO);
	if (! topPlane.isInHalfSpace(pt))
	    return false;
    }

    else {			// type == ORTHOGRAPHIC
	// Left plane is formed from llfO, lff+projDir, ulfO
	Plane leftPlane(llfO, llfO+projDir, ulfO);
	if (! leftPlane.isInHalfSpace(pt))
	    return false;

	// Figure out urfO point:
	Vec3f urfO = lrfO + (ulfO - llfO);
	// Right is urfO+projDir, lrfO, urfO
	Plane rightPlane(urfO+projDir, lrfO, urfO);
	if (! rightPlane.isInHalfSpace(pt))
	    return false;

	// Near is lrfO, llfO, ulfO:
	Plane nearPlane(lrfO, llfO, ulfO);
	if (! nearPlane.isInHalfSpace(pt))
	    return false;

	// Far is near points in opposite order, translated to far plane:
	Vec3f farOffset = nearToFar * projDir;
	Plane farPlane(ulfO+farOffset, llfO+farOffset, lrfO+farOffset);
	if (! farPlane.isInHalfSpace(pt))
	    return false;

	// Bottom is lrfO, lrfO+projDir, lrfO, llfO
	Plane bottomPlane(lrfO, lrfO+projDir, llfO);
	if (! bottomPlane.isInHalfSpace(pt))
	    return false;

	// Finally, top is urfO, ulfO, ulfO+projDir
	Plane topPlane(urfO, ulfO, ulfO+projDir);
	if (! topPlane.isInHalfSpace(pt))
	    return false;
    }

    return true;
}

bool
ViewVolume::intersect(const Vec3f &p0, const Vec3f &p1,
					  Vec3f &closestPoint) const
{
    Line	line(p0, p1);
    Line	projLine;
    Vec3f	centerPt, ptOnProjLine;

    // Use line from projection point through center of near rectangle
    centerPt = llfO+projPoint + 0.5 * ((ulfO - llfO) + (lrfO - llfO));
    if (type == ORTHOGRAPHIC)
		// projDir is normalized, so it might not be in the same
		// ballpark as centerPt. To fix this, use the vector from the
		// near plane to the far plane.
		projLine.setValue(centerPt - nearToFar * projDir, centerPt);
    else
		projLine.setValue(projPoint, centerPt);

    bool validIntersection =

		// Find point on segment that's closest to projection line.
		// (If they are parallel, no intersection.)
		(line.getClosestPoints(projLine, closestPoint, ptOnProjLine) &&

		 // Make sure this point is within the ends of the segment
		 ((closestPoint - p0).dot(p1 - p0) >= 0.0 &&
		  (closestPoint - p1).dot(p0 - p1) >= 0.0) &&

		 // Also make sure that the intersection is within the view volume
		 intersect(closestPoint));

    return validIntersection;
}

bool
ViewVolume::intersect(const Box3f &box) const
{
    // Empty bboxes can cause problems:
    if (box.isEmpty()) return false;

    //
    // The bounding box is the set of all points between its bounds;
    // that is, all points (x,y,z) such that:
    //		x_min <= x <= x_max
    //		y_min <= y <= y_max
    //		z_min <= z <= z_max
    // (Inventor bounding boxes are axis-aligned)
    //
    // We will consider there to be no intersection if all of those
    // points are on the 'outside' side of any of the view-volume
    // planes (this may pass some things that could be culled, but
    // will never cull things that are visible). So we want to see if
    // any point is on the inside, in which case the intersection
    // returns true.
    //
    // The equation of the view-volume planes is Ax+By+Cz=D, where
    // (A,B,C) is the plane normal and D is the distance from the
    // origin. The condition for a point (x,y,z) being on the
    // 'outside' side is Ax+By+Cz-D < 0. We need to test the largest
    // value of Ax+By+Cz-D to see if it is negative. If it is, then we
    // know all points are outside.
    //
    // We can minimize the number of point/plane checks we do by
    // noticing that Ax+By+Cx-D will be greatest when each of its
    // terms is greatest; for example, if A is positive, Ax will be
    // greatest when x is x_max. If A is negative, Ax will be greatest
    // when x is x_min.
    // So, we can reduce the test to a check of one point against each
    // of the 6 plane equations. The outsideTest() method does this.
    //

    Vec3f min, max;
    box.getBounds(min, max);

    // Transform bbox to origin:
    min -= projPoint;
    max -= projPoint;

    // OPPORTUNITY FOR OPTIMIZATION HERE:  We could precompute planes
    // and save some work.

    Vec3f origin(0,0,0);

    if (type == PERSPECTIVE) {
	// Left plane is formed from origin, llfO, ulfO
	Plane leftPlane(origin, llfO, ulfO);
	if (outsideTest(leftPlane, min, max))
	    return false;

	// Figure out urf point:
	Vec3f urfO = lrfO + (ulfO - llfO);
	// Right is origin, urfO, lrfO
	Plane rightPlane(origin, urfO, lrfO);
	if (outsideTest(rightPlane, min, max))
	    return false;

	// Near is lrfO, llfO, ulfO:
	Plane nearPlane(lrfO, llfO, ulfO);
	if (outsideTest(nearPlane, min, max))
	    return false;

	// Far is near points in opposite order, translated to far plane:
	Vec3f farOffset = nearToFar * projDir;
	Plane farPlane(ulfO+farOffset, llfO+farOffset, lrfO+farOffset);
	if (outsideTest(farPlane, min, max))
	    return false;

	// Bottom is origin, lrfO, llfO
	Plane bottomPlane(origin, lrfO, llfO);
	if (outsideTest(bottomPlane, min, max))
	    return false;

	// Finally, top is origin, ulfO, urfO
	Plane topPlane(origin, ulfO, urfO);
	if (outsideTest(topPlane, min, max))
	    return false;
    }

    else {			// type == ORTHOGRAPHIC
	// Left plane is formed from llfO, lff+projDir, ulfO
	Plane leftPlane(llfO, llfO+projDir, ulfO);
	if (outsideTest(leftPlane, min, max))
	    return false;

	// Figure out urfO point:
	Vec3f urfO = lrfO + (ulfO - llfO);
	// Right is urfO+projDir, lrfO, urfO
	Plane rightPlane(urfO+projDir, lrfO, urfO);
	if (outsideTest(rightPlane, min, max))
	    return false;

	// Near is lrfO, llfO, ulfO:
	Plane nearPlane(lrfO, llfO, ulfO);
	if (outsideTest(nearPlane, min, max))
	    return false;

	// Far is near points in opposite order, translated to far plane:
	Vec3f farOffset = nearToFar * projDir;
	Plane farPlane(ulfO+farOffset, llfO+farOffset, lrfO+farOffset);
	if (outsideTest(farPlane, min, max))
	    return false;

	// Bottom is lrfO, lrfO+projDir, lrfO, llfO
	Plane bottomPlane(lrfO, lrfO+projDir, llfO);
	if (outsideTest(bottomPlane, min, max))
	    return false;

	// Finally, top is urfO, ulfO, ulfO+projDir
	Plane topPlane(urfO, ulfO, ulfO+projDir);
	if (outsideTest(topPlane, min, max))
	    return false;
    }

    return true;
}

bool
ViewVolume::outsideTest(const Plane &p,
						const Vec3f &min, 
						const Vec3f &max) const
{
    const Vec3f	&abc = p.getNormal();
    float		sum;

    // Compute the greatest value of Ax+By+Cz-D
    sum = -p.getDistanceFromOrigin();				// -D
    sum += abc[0] > 0.0 ? max[0] * abc[0] : min[0] * abc[0];	// Ax
    sum += abc[1] > 0.0 ? max[1] * abc[1] : min[1] * abc[1];	// By
    sum += abc[2] > 0.0 ? max[2] * abc[2] : min[2] * abc[2];	// Cz

    // Box is outside only if largest value is negative
    return (sum < 0.0 ? true : false);
}
