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

#pragma once

#include "Emma.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Matrix2D
	//
	//  Matrix specfication. It is stored internally as a 3x2 array 
	//  of floats
	//
	//////////////////////////////////////////////////////////////////////////////

	class Matrix2D {
	public:
	    
		// Default constructor 
		Matrix2D() { makeIdentity(); }
	    
		// Copy constructor 
		Matrix2D(const Matrix2D& mat) { setValue(mat); }

		Matrix2D(float v00, float v01, float v10, float v11, float v20, float v21)
		{
		myMat[0][0] = v00; myMat[0][1] = v01;
		myMat[1][0] = v10; myMat[1][1] = v11;
		myMat[2][0] = v20; myMat[2][1] = v21;
		}
	    
		// Get a pointer to the matrix values
		const float *getValue() const { return &(myMat[0][0]); }
	    
		// Set value from another Matrix2D
		void setValue(const Matrix2D& mat);
	    
		// Set value from an array of floats
		void setValue(const float *mat);
	    
		// Set value from translation, rotation, scale, scaleOrientation, center
		void setValue(const Fusion::Vec2f& translation, float rotation, const Fusion::Vec2f& scale, 
			float scaleOrientation, const Fusion::Vec2f& center);
	    
		// Get the translation, scale, and skew components, returning FALSE if the matrix
		// can't be decomposed.
		// Note that for pure rotation matrices, skew[0] and skew[1] are equal 
		bool getValue(Fusion::Vec2f& translation, Fusion::Vec2f& scale, Fusion::Vec2f& skew);

		// Make the matrix be the identity matrix
		void makeIdentity();
	    
		// set matrix to be a rotation matrix
		void setRotate(float rot);
	    
		// set matrix to be a translation matrix
		void setTranslate(const Fusion::Vec2f& trans);
	    
		// set matrix to be a scale matrix
		void setScale(const Fusion::Vec2f& scale);
	    
		// set matrix to be a skew matrix
		void setSkew(const Fusion::Vec2f& skew);

		// [] operator to make it look like a normal matrix
		float* operator [](int i) { return &myMat[i][0]; }
		const float* operator [](int i) const { return &myMat[i][0]; }
	    
		// multiplies matrix by given matrix on the right
		Matrix2D & multRight(const Matrix2D& mat);
		Matrix2D & operator *=(const Matrix2D& mat) { return multRight(mat); }
	    
		// multiplies matrix by given matrix on the left
		Matrix2D & multLeft(const Matrix2D& mat);
	    
		// Multiplies given vector by matrix, giving vector result
		void	multVecMatrix(const Fusion::Vec2f &src, Fusion::Vec2f &dst) const;
	    
		// multiplies two matrices
		FUSION_EXPORT friend Matrix2D	operator *(const Matrix2D& mat1, const Matrix2D& mat2);
	    
		// assignment operators
		Matrix2D &	operator =(const Matrix2D &mat) { setValue(mat); return *this; }
		Matrix2D &	operator =(const float *mat) { setValue(mat); return *this; }

		// Equality comparison operator
		FUSION_EXPORT friend int		operator ==(const Matrix2D &m1, const Matrix2D &m2);
		FUSION_EXPORT friend int		operator !=(const Matrix2D &m1, const Matrix2D &m2)
		{ return !(m1 == m2); }

		// needed to make sort work (nop for this type
		FUSION_EXPORT friend bool		operator <(const Matrix2D &v1, const Matrix2D &v2)	{ return false; }

		static const Matrix2D& getIdentityMatrix();
	    
	private:    
		float	myMat[3][2];

		static Matrix2D *myIdentityMatrix;
	};

}