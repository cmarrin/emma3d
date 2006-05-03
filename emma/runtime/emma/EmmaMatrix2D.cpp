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

#define _USE_MATH_DEFINES
#include <cmath>
#include "EmmaMatrix2D.h"
#include "FusionVec2f.h"

using namespace Emma;
using namespace Fusion;

Matrix2D *Matrix2D::myIdentityMatrix = NULL;

const Matrix2D&
Matrix2D::getIdentityMatrix()
{
    if (myIdentityMatrix == NULL) {
	myIdentityMatrix = new Matrix2D();
	myIdentityMatrix->makeIdentity();
    }
    return *myIdentityMatrix;
}

//
// Set value from another Matrix2D
//
void 
Matrix2D::setValue(const Matrix2D& mat)
{
    setValue(mat.getValue());
}

//
// Set value from a float *
//
void 
Matrix2D::setValue(const float *mat)
{
    memcpy(myMat, mat, 6*sizeof(float));
}

//	
// Make the matrix be the identity matrix
//	  
void
Matrix2D::makeIdentity()
{
    myMat[0][0] = myMat[1][1] = 1.0f;
    myMat[0][1] = myMat[1][0] = 0.0f;
    myMat[2][0] = myMat[2][1] = 0.0f;
}

//
// set matrix to be a rotation matrix
//
void
Matrix2D::setRotate(float angle)
{
    float sinA = (float)sin(angle);
    float cosA = (float)cos(angle);
    
    myMat[0][0] = myMat[1][1] = cosA;
    myMat[0][1] = sinA;
    myMat[1][0] = -sinA;
    myMat[2][0] = myMat[2][1] = 0.0f;
}

//
// set matrix to be a translation matrix
void
Matrix2D::setTranslate(const Vec2f& trans)
{
    myMat[0][0] = myMat[1][1] = 1.0f;
    myMat[0][1] = myMat[1][0] = 0.0f;
    myMat[2][0] = trans[0];
    myMat[2][1] = trans[1];
}

//
// set matrix to be a scale matrix
//
void
Matrix2D::setScale(const Vec2f& scale)
{
    myMat[0][0] = scale[0];
    myMat[1][1] = scale[1];
    myMat[0][1] = myMat[1][0] = 0.0f;
    myMat[2][0] = myMat[2][1] = 0.0f;
}

//
// set matrix to be a skew matrix
//
void
Matrix2D::setSkew(const Vec2f& skew)
{
    myMat[0][0] = cos(skew[1]);
    myMat[0][1] = sin(skew[1]);
    myMat[1][0] = -sin(skew[0]);
    myMat[1][1] = cos(skew[0]);
    myMat[2][0] = myMat[2][1] = 0.0f;
}

#define TEST_AND_MULT_IF_NOT_ZERO(a,b,c) if ((b!=0.0f) && (c!=0.0f)) a += b*c

//
// multiplies matrix by given matrix on the right
//
Matrix2D & 
Matrix2D::multRight(const Matrix2D& mat)
{
    float tmp[3][2];
    
    tmp[0][0] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][0], myMat[0][0], mat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][0], myMat[0][1], mat[1][0]);

	tmp[0][1] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][1], myMat[0][0], mat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][1], myMat[0][1], mat[1][1]);

	tmp[1][0] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][0], myMat[1][0], mat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][0], myMat[1][1], mat[1][0]);

 	tmp[1][1] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][1], myMat[1][0], mat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][1], myMat[1][1], mat[1][1]);

	tmp[2][0] = mat[2][0];
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][0], myMat[2][0], mat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][0], myMat[2][1], mat[1][0]);

 	tmp[2][1] = mat[2][1];
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][1], myMat[2][0], mat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][1], myMat[2][1], mat[1][1]);
    
    return *this = &(tmp[0][0]);
}

//
// multiplies matrix by given matrix on the left
//
Matrix2D & 
Matrix2D::multLeft(const Matrix2D& mat)
{
    float tmp[3][2];
    
    tmp[0][0] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][0], mat[0][0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][0], mat[0][1], myMat[1][0]);

	tmp[0][1] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][1], mat[0][0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[0][1], mat[0][1], myMat[1][1]);

	tmp[1][0] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][0], mat[1][0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][0], mat[1][1], myMat[1][0]);

 	tmp[1][1] = 0.0f;
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][1], mat[1][0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[1][1], mat[1][1], myMat[1][1]);

	tmp[2][0] = myMat[2][0];
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][0], mat[2][0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][0], mat[2][1], myMat[1][0]);

 	tmp[2][1] = myMat[2][1];
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][1], mat[2][0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(tmp[2][1], mat[2][1], myMat[1][1]);
    
    return *this = &(tmp[0][0]);
}

//
// Multiplies given vector by matrix, giving vector result
//
void
Matrix2D::multVecMatrix(const Vec2f &src, Vec2f &dst) const
{
	dst[0] = myMat[2][0];
	TEST_AND_MULT_IF_NOT_ZERO(dst[0], src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[0], src[1], myMat[1][0]);

	dst[1] = myMat[2][1];
	TEST_AND_MULT_IF_NOT_ZERO(dst[1], src[0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[1], src[1], myMat[1][1]);
}

//
// multiplies two matrices
//
Matrix2D	
operator*(const Matrix2D& mat1, const Matrix2D& mat2)
{
    Matrix2D product = mat1;
    
    product *= mat2;
    
    return product;
}

void 
Matrix2D::setValue(const Vec2f& translation, float rotation, const Vec2f& scale, 
		     float scaleOrientation, const Vec2f& center)
{
    // this is not optimal code speed-wise, but it's easy to understand
    Matrix2D tmpMat;
    
    Vec2f zeroVec(0.0f, 0.0f);
    Vec2f oneVec(1.0f, 1.0f);
    
    if (translation != zeroVec) {
	setTranslate(translation);
    } else {
	makeIdentity();
    }
    
    int useScale = (scale != oneVec);  // using int instead of bool
    // to avoid compiler warning,
    // since != returns an int
    bool useRotation = (rotation != 0.0f);
    
    // center only matters if scale or rotation is non-identity
    bool useCenter = (center != zeroVec) && (useScale || useRotation);
    
    if (useCenter) {
	tmpMat.setTranslate(center);
	multLeft(tmpMat);
    }
    
    if (useRotation) {
	tmpMat.setRotate(rotation);
	multLeft(tmpMat);
    }
        
    if (useScale) {
	// scaleOrientation only matters if scale is non-identity
	bool useScaleOrientation = (scaleOrientation != 0.0f);
	
	if (useScaleOrientation) {
	    tmpMat.setRotate(scaleOrientation);
	    multLeft(tmpMat);
	}

	if (scale != zeroVec) {
		tmpMat.setScale(scale);
	} else {
		Vec2f verySmallScale(0.00000001f, 0.00000001f);
		tmpMat.setScale(verySmallScale);
	}

	multLeft(tmpMat);
	
	if (useScaleOrientation) {
	    tmpMat.setRotate(-scaleOrientation);
	    multLeft(tmpMat);
	}
    }
    
    if (useCenter) {
	tmpMat.setTranslate(-center);
	multLeft(tmpMat);
    }
}

//
// Equality comparison operator. Componenents must match exactly.
//
int
operator ==(const Matrix2D &m1, const Matrix2D &m2)
{
    return ((m1[0][0] == m2[0][0]) &&
	    (m1[0][1] == m2[0][1]) &&
	    (m1[1][0] == m2[1][0]) &&
    	    (m1[1][1] == m2[1][1]) &&
	    (m1[2][0] == m2[2][0]) &&
	    (m1[2][1] == m2[2][1]));

}

// decompose matrix into translation, scale, and skew
// return false if matrix cannot be decomposed
const float TOLERANCE = 0.001f;
bool 
Matrix2D::getValue(Vec2f& translation, Vec2f& scale, Vec2f& skew)
{
    translation[0] = myMat[2][0];
    translation[1] = myMat[2][1];

    // check if the rest of the matrix is identity
    bool m00IsOne  = (fabs(myMat[0][0] - 1.0f) < TOLERANCE);
    bool m01IsZero = (fabs(myMat[0][1]) < TOLERANCE);
    bool m10IsZero = (fabs(myMat[1][0]) < TOLERANCE);
    bool m11IsOne  = (fabs(myMat[1][1] - 1.0f) < TOLERANCE);

    if (m00IsOne && m01IsZero && m10IsZero && m11IsOne) {
	// if so, return
	scale[0] = scale[1] = 1.0f;
	skew[0] = skew[1] = 0.0f;

	return true;
    }

    // figure out if there's any skew
    float scaleX2 = myMat[0][0] * myMat[0][0] + myMat[0][1] * myMat[0][1];
    float scaleY2 = myMat[1][0] * myMat[1][0] + myMat[1][1] * myMat[1][1];

    if ((scaleX2 != 0) && (scaleY2 != 0)) {
	float cosXAngle = myMat[0][0] / scaleX2;
	float sinXAngle = myMat[0][1] / scaleX2;

	float sinYAngle = -myMat[1][0] / scaleY2;
	float cosYAngle =  myMat[1][1] / scaleY2;

	scale[0] = sqrt(scaleX2);
	scale[1] = sqrt(scaleY2);

	skew[0] = atan2(sinXAngle, cosXAngle);
	if (skew[0] < 0) skew[0] += 2.0f * (float)M_PI;

	skew[1] = atan2(sinYAngle, cosYAngle);
	if (skew[1] < 0) skew[1] += 2.0f * (float)M_PI;

	return true;
    }

    // matrix can't be decomposed
    assert(false);

    return false;
}
