/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
-------------------------------------------------------------------------*/

#pragma once

#include "Fusion.h"

namespace Fusion {

	class String;
	
	/**
	 *  Matrix specification. It is stored internally as a 4x4 array 
	 *  of floats
	 */
	class FUSION_EXPORT Matrix {
	public:
		static void create(Args& args, int32_t nargs);
	    
		/**
		 * Default constructor 
		 */
		Matrix() { makeIdentity(); }
	    
		/**
		 * Copy constructor 
		 */
		Matrix(const Matrix& mat) { setValue(mat); }
		
		Matrix(const float* mat)	{ setValue(mat); }

		/**
		 * Get a pointer to the matrix values
		 */
		const float *getValue() const { return &(myMat[0][0]); }

		/**
		 * decompose the matrix into the passed values, return false if
		singular
		*/
		bool getValue(Vec3f& translation, Rotation& rotation, Vec3f& scale, Vec3f& shear);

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
		void setValue(const Vec3f& translation, const Rotation& rotation, const Vec3f& scale, 
			const Rotation& scaleOrientation, const Vec3f& center);
	    
		/**
		 * Set value from eye point, center, up (lookAt)
		 */
		void setValue(const Vec3f& eye, const Vec3f& center, const Vec3f& up);
	    
		/**
		 * Make the matrix be the identity matrix
		 */
		void makeIdentity();
	    
		/**
		 * set matrix to be a rotation matrix
		 */
		void setRotate(const Rotation& rot);
	    
		/**
		 * set matrix to be a translation matrix
		 */
		void setTranslate(const Vec3f& trans);
	    
		/**
		 * set matrix to be a scale matrix
		 */
		void setScale(const Vec3f& scale);
	    
		/**
		 * set matrix to be a texture rotation matrix
		 */
		void setTexRotate(float angle);
	    
		/**
		 * set matrix to be a texture translation matrix
		 */
		void setTexTranslate(const Vec2f& trans);
	    
		/**
		 * set matrix to be a texture scale matrix
		 */
		void setTexScale(const Vec2f& scale);
	    
		/**
		 * [] operator to make it look like a normal matrix
		 */
		float* operator [](int i) { return &myMat[i][0]; }
		const float* operator [](int i) const { return &myMat[i][0]; }
	    
		/**
		 * multiplies matrix by given matrix on the right
		 */
		Matrix & multRight(const Matrix& mat);
		Matrix & operator *=(const Matrix& mat) { return multRight(mat); }
	    
		/**
		 * multiplies matrix by given matrix on the left
		 */
		Matrix & multLeft(const Matrix& mat);
	    
		/**
		 * Multiplies given row vector by matrix, giving vector result
		 */
		void	multVecMatrix(const Vec3f &src, Vec3f &dst) const;
		void	multVecMatrix(const Vec2f &src, Vec2f &dst) const;
		void	multVecMatrix(const Vec3f &src, Vec4f &dst) const;  
		void	multVecMatrix(const Vec2f &src, Vec4f &dst) const;  
		void	multVecMatrix(const Vec4f &src, Vec4f &dst) const;

		/**
		 * Multiplies given column vector by matrix, giving vector result
		 */
		void	multMatrixVec(const Vec3f &src, Vec3f &dst) const;

		/**
		 * Multiplies given row vector by matrix, giving vector result
		 * src is assumed to be a direction vector, so translation part of
		 * matrix is ignored.
		 */
		void	multDirMatrix(const Vec3f &src, Vec3f &dst) const;
	    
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
