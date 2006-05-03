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

	class Line;
	class Fusion::String;
	
	/**
	 *  Matrix specification. It is stored internally as a 4x4 array 
	 *  of floats
	 */
	class EMMA_EXPORT Matrix {
	public:
	    
		/**
		 * Default constructor 
		 */
		Matrix() { makeIdentity(); }
	    
		/**
		 * Copy constructor 
		 */
		Matrix(const Matrix& mat) { setValue(mat); }

		Matrix(const Matrix2D& mat);
	    
		/**
		 * Get a pointer to the matrix values
		 */
		const float *getValue() const { return &(myMat[0][0]); }

		/**
		 * decompose the matrix into the passed values, return false if
		singular
		*/
		bool getValue(Fusion::Vec3f& translation, Fusion::Rotation& rotation, Fusion::Vec3f& scale, Fusion::Vec3f& shear);

		/**
		 * Set value from another Matrix
		 */
		void setValue(const Matrix& mat);
	    
		/**
		 * Set value from an array of floats
		 */
		void setValue(const float *mat);
	    
		/**
		 * Set value from translation, rotation, scale, scaleOrientation,
		center
		*/
		void setValue(const Fusion::Vec3f& translation, const Fusion::Rotation& rotation, const Fusion::Vec3f& scale, 
			const Fusion::Rotation& scaleOrientation, const Fusion::Vec3f& center);
	    
		/**
		 * Set value from eye point, center, up (lookAt)
		 */
		void setValue(const Fusion::Vec3f& eye, const Fusion::Vec3f& center, const Fusion::Vec3f& up);
	    
		/**
		 * Make the matrix be the identity matrix
		 */
		void makeIdentity();
	    
		/**
		 * set matrix to be a rotation matrix
		 */
		void setRotate(const Fusion::Rotation& rot);
	    
		/**
		 * set matrix to be a translation matrix
		 */
		void setTranslate(const Fusion::Vec3f& trans);
	    
		/**
		 * set matrix to be a scale matrix
		 */
		void setScale(const Fusion::Vec3f& scale);
	    
		/**
		 * set matrix to be a texture rotation matrix
		 */
		void setTexRotate(float angle);
	    
		/**
		 * set matrix to be a texture translation matrix
		 */
		void setTexTranslate(const Fusion::Vec2f& trans);
	    
		/**
		 * set matrix to be a texture scale matrix
		 */
		void setTexScale(const Fusion::Vec2f& scale);
	    
		/**
		 * [] operator to make it look like a normal matrix
		 */
		float* operator [](int i) { return &myMat[i][0]; }
		const float* operator [](int i) const { return &myMat[i][0]; }
	    
		/**
		 * multiplies matrix by given matrix on the right
		 */
		Matrix & multRight(const Matrix& mat);
		Matrix & multRight(const Matrix2D& mat);
		Matrix & operator *=(const Matrix& mat) { return multRight(mat); }
	    
		/**
		 * multiplies matrix by given matrix on the left
		 */
		Matrix & multLeft(const Matrix& mat);
		Matrix & multLeft(const Matrix2D& mat);
	    
		/**
		 * Multiplies given row vector by matrix, giving vector result
		 */
		void	multVecMatrix(const Fusion::Vec3f &src, Fusion::Vec3f &dst) const;
		void	multVecMatrix(const Fusion::Vec2f &src, Fusion::Vec2f &dst) const;
		void	multVecMatrix(const Fusion::Vec3f &src, Fusion::Vec4f &dst) const;  
		void	multVecMatrix(const Fusion::Vec2f &src, Fusion::Vec4f &dst) const;  
		void	multVecMatrix(const Fusion::Vec4f &src, Fusion::Vec4f &dst) const;

		/**
		 * Multiplies given column vector by matrix, giving vector result
		 */
		void	multMatrixVec(const Fusion::Vec3f &src, Fusion::Vec3f &dst) const;

		/**
		 * Multiplies given row vector by matrix, giving vector result
		 * src is assumed to be a direction vector, so translation part of
		 * matrix is ignored.
		 */
		void	multDirMatrix(const Fusion::Vec3f &src, Fusion::Vec3f &dst) const;
	    
		/**
		 * Multiplies the given line by the matrix resulting in a new
		 * line. The origin of the line is transformed by the whole matrix.
		 * The translation part of the matrix is ignored when transforming
		 * the direction of the line.
		 */
		void multLineMatrix(const Line &src, Line &dst) const;

		/**
		 * multiplies two matrices
		 */
		FUSION_EXPORT friend Matrix	operator *(const Matrix& mat1, const Matrix& mat2)
		{
			Matrix product = mat1;
		    
			product *= mat2;
		    
			return product;
		}

		/**
		 * assignment operators
		 */
		Matrix &	operator =(const Matrix &mat) { setValue(mat); return *this; }
		Matrix &	operator =(const float *mat) { setValue(mat); return *this; }

		/**
		 * Equality comparison operator
		 */
		FUSION_EXPORT friend int		operator ==(const Matrix &m1, const Matrix &m2)
		{
			return (m1.myMat[0][0] == m2.myMat[0][0] &&
					m1.myMat[0][1] == m2.myMat[0][1] &&
					m1.myMat[0][2] == m2.myMat[0][2] &&
					m1.myMat[0][3] == m2.myMat[0][3] &&
					m1.myMat[1][0] == m2.myMat[1][0] &&
					m1.myMat[1][1] == m2.myMat[1][1] &&
					m1.myMat[1][2] == m2.myMat[1][2] &&
					m1.myMat[1][3] == m2.myMat[1][3] &&
					m1.myMat[2][0] == m2.myMat[2][0] &&
					m1.myMat[2][1] == m2.myMat[2][1] &&
					m1.myMat[2][2] == m2.myMat[2][2] &&
					m1.myMat[2][3] == m2.myMat[2][3] &&
					m1.myMat[3][0] == m2.myMat[3][0] &&
					m1.myMat[3][1] == m2.myMat[3][1] &&
					m1.myMat[3][2] == m2.myMat[3][2] &&
					m1.myMat[3][3] == m2.myMat[3][3]);
		}

		FUSION_EXPORT friend int		operator !=(const Matrix &m1, const Matrix &m2)
		{ return !(m1 == m2); }

		FUSION_EXPORT friend int		operator <(const Matrix &m1, const Matrix &m2)
		{
			return (m1.myMat[0][0] < m2.myMat[0][0] &&
					m1.myMat[0][1] < m2.myMat[0][1] &&
					m1.myMat[0][2] < m2.myMat[0][2] &&
					m1.myMat[0][3] < m2.myMat[0][3] &&
					m1.myMat[1][0] < m2.myMat[1][0] &&
					m1.myMat[1][1] < m2.myMat[1][1] &&
					m1.myMat[1][2] < m2.myMat[1][2] &&
					m1.myMat[1][3] < m2.myMat[1][3] &&
					m1.myMat[2][0] < m2.myMat[2][0] &&
					m1.myMat[2][1] < m2.myMat[2][1] &&
					m1.myMat[2][2] < m2.myMat[2][2] &&
					m1.myMat[2][3] < m2.myMat[2][3] &&
					m1.myMat[3][0] < m2.myMat[3][0] &&
					m1.myMat[3][1] < m2.myMat[3][1] &&
					m1.myMat[3][2] < m2.myMat[3][2] &&
					m1.myMat[3][3] < m2.myMat[3][3]);
		}

		/**
		 * returns inverse of matrix
		 */
		Matrix	inverse() const;

		/**
		 * returns the transpose of the matrix
		 */
		Matrix	transpose() const;

		static const Matrix& getIdentityMatrix();
	    
		static void cleanSingletons();

		Fusion::String toString();
		
	private:
		// LU decomposition routines
		bool	ludcmp(Matrix& a, uint32_t indx[4], float& d) const;
		void	lubksb(Matrix& a, uint32_t indx[4], float b[4]) const; 
	    
		float	myMat[4][4];

		static Matrix *myIdentityMatrix;
	};

}
