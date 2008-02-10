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

#include "FusionMatrix.h"
#include "FusionVec2f.h"
#include "FusionVec3f.h"
#include "FusionVec4f.h"
#include "FusionRotation.h"
#include "FusionString.h"
#include "FusionArgs.h"

using namespace Fusion;

Matrix *Matrix::myIdentityMatrix = NULL;

//========== Lua Support ==========

static int
__multRight(lua_State* L)
{
	Args args(L);
	Matrix m1, m2;
	args[-2].getValue(m1);
	args[-1].getValue(m2);
	m1.multRight(m2);
	args.push(m1);
	return 1;
}

static int
__multLeft(lua_State* L)
{
	Args args(L);
	Matrix m1, m2;
	args[-2].getValue(m1);
	args[-1].getValue(m2);
	m1.multLeft(m2);
	args.push(m1);
	return 1;
}

static int
__multVecMatrix(lua_State* L)
{
	Args args(L);
	Matrix m;
	Value v;
	args[-2].getValue(m);
	v = args[-1];
	if (v.isVec2f()) {
		Vec2f vec;
		v.getValue(vec);
		m.multVecMatrix(vec, vec);
		v = vec;
	}
	else if (v.isVec3f()) {
		Vec3f vec;
		v.getValue(vec);
		m.multVecMatrix(vec, vec);
		v = vec;
	}
	else if (v.isVec4f()) {
		Vec4f vec;
		v.getValue(vec);
		m.multVecMatrix(vec, vec);
		v = vec;
	}
	args.push(v);
	return 1;
}

static int
__multMatrixVec(lua_State* L)
{
	Args args(L);
	Matrix m;
	Vec3f v;
	args[-2].getValue(m);
	args[-1].getValue(v);
	m.multMatrixVec(v, v);
	args.push(v);
	return 1;
}

static int
__inverse(lua_State* L)
{
	Args args(L);
	Matrix m;
	args[-1].getValue(m);
	m = m.inverse();
	args.push(m);
	return 1;
}

static int
__transpose(lua_State* L)
{
	Args args(L);
	Matrix m;
	args[-1].getValue(m);
	m = m.transpose();
	args.push(m);
	return 1;
}

static int
__equals(lua_State* L)
{
	Args args(L);
	Matrix m1, m2;
	args[-2].getValue(m1);
	args[-1].getValue(m2);
	args.push(m1 == m2);
	return 1;
}

static int __mul(lua_State* L)
{
	Args args(L);
	Matrix m1;
	args[-2].getValue(m1);
	Value val = args[-1];
	if (val.isMatrix()) {
		Matrix m2;
		args[-1].getValue(m2);
		m1.multRight(m2);
		val = m1;
	}
	else if (val.isVec2f()) {
		Vec2f v;
		args[-1].getValue(v);
		m1.multVecMatrix(v, v);
		val = v;
	}
	else if (val.isVec3f()) {
		Vec3f v;
		args[-1].getValue(v);
		m1.multVecMatrix(v, v);
		val = v;
	}
	else if (val.isVec4f()) {
		Vec4f v;
		args[-1].getValue(v);
		m1.multVecMatrix(v, v);
		val = v;
	}
	
	args.push(val);
	return 1;
}

static int __index(lua_State* L)
{
	Args args(L);
	int i = -1;
	
	if (args.isNumber(-1))
		i = (int) args.getNumber(-1);
	
	if (i > 15) {
		args.push("index out of range for Matrix");
		args.error();
		return 0;
	}
	
	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Matrix_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Matrix m;
		args[-2].getValue(m);
		args.push(m[0][i]);
	}
	return 1;
}

static int __newindex(lua_State* L)
{
	Args args(L);
	int i = -1;
	
	if (args.isNumber(-2))
		i = (int) args.getNumber(-2);
	
	if (i > 2) {
		args.push("index out of range for Matrix");
		args.error();
		return 0;
	}
	
	if (i < 0) {
		args.push("invalid property for Matrix");
		args.error();
	}
	else {
		Matrix m;
		args[-3].getValue(m);
		
		
		m[0][i] = (float) args[-1].getNumber();
	}
	return 0;
}

static int
__concat(lua_State* L)
{
	// convert both sides to strings
	Args args(L);
	String s = args[1].getString();
	s += args[2].getString();
	args.push(s);
	return 1;
}

static int __call(lua_State* L) { Args args(L); Matrix::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Matrix m;
	args[1].getValue(m);
	args.push(Value(m).getString());
	return 1;
}

static void
__setargs(Args& args, int32_t nargs)
{
	// stack: ..., obj
	if (nargs >= 2) {
		Value val;
		if (nargs >= 16) {
			Matrix m;
			for (uint32_t i = 0; i < 16; ++i) {
				m[0][i] = (float) args[i-17].getNumber();
			}
			val = m;
		}
		else if (nargs == 2)
			val = args[-2];
		else
			return;
		
		args[-1].setValue(val);
	}
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Matrix::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Matrix));
	args.pushProperty("__Matrix_mt");
	if (args.isNil(-1)) {
		// create the metatable
		args.pop();
		args.createTable();
		args.push(__index);
		args.setProperty("__index", -2);
		args.push(__newindex);
		args.setProperty("__newindex", -2);
		args.push(__call);
		args.setProperty("__call", -2);
		args.push(__multRight);
		args.setProperty("multRight", -2);
		args.push(__multLeft);
		args.setProperty("multLeft", -2);
		args.push(__multVecMatrix);
		args.setProperty("multVecMatrix", -2);
		args.push(__multMatrixVec);
		args.setProperty("multMatrixVec", -2);
		args.push(__inverse);
		args.setProperty("inverse", -2);
		args.push(__transpose);
		args.setProperty("transpose", -2);
		args.push(__equals);
		args.setProperty("equals", -2);
		args.push(__mul);
		args.setProperty("__mul", -2);
		args.push(__concat);
		args.setProperty("__concat", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);
		
		// get the type from Value
		Matrix m;
		Value val(m);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Matrix_mt");
	}
	
	args.setMetatable(-2);
	__setargs(args, nargs+1);
}

const Matrix&
Matrix::getIdentityMatrix()
{
    if (myIdentityMatrix == NULL) {
		myIdentityMatrix = new Matrix();
		myIdentityMatrix->makeIdentity();
    }
    return *myIdentityMatrix;
}

void 
Matrix::cleanSingletons() 
{ 
	if (myIdentityMatrix) 
	{ 
		delete myIdentityMatrix; 
		myIdentityMatrix=NULL; 
	} 
}

//
// Set value from another Matrix
//
void 
Matrix::setValue(const Matrix& mat)
{
    setValue(mat.getValue());
}

//
// Set value from a float *
//
void 
Matrix::setValue(const float *mat)
{
    memcpy(myMat, mat, 16*sizeof(float));
}

//	
// Make the matrix be the identity matrix
//	  
void
Matrix::makeIdentity()
{
    myMat[0][0] = myMat[1][1] = myMat[2][2] = myMat[3][3] = 1.0f;
    myMat[0][1] = myMat[0][2] = myMat[0][3] = 0.0f;
    myMat[1][0] = myMat[1][2] = myMat[1][3] = 0.0f;
    myMat[2][0] = myMat[2][1] = myMat[2][3] = 0.0f;
    myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
}

//
// set matrix to be a rotation matrix
//
void
Matrix::setRotate(const Rotation& rot)
{
    Vec3f axis;
    float   angle;
    
    rot.getValue(axis, angle);

    angle /= 2.0f;
    float sinA = (float)sinf(angle);
    float cosA = (float)cosf(angle);
    float sinA2 = sinA * sinA;
    
	// optimize case where axis is along major axis
	if (axis[0] == 1.0f && axis[1] == 0.0f && axis[2] == 0.0f) {
		myMat[0][0] = 1.0f;
		myMat[0][1] = 0.0f;
		myMat[0][2] = 0.0f;
		myMat[1][0] = 0.0f;
		myMat[1][1] = 1.0f - 2.0f * sinA2;
		myMat[1][2] = 2.0f * sinA * cosA;
		myMat[2][0] = 0.0f;
		myMat[2][1] = -2.0f * sinA * cosA;
		myMat[2][2] = 1.0f - 2.0f * sinA2;
		myMat[0][3] = myMat[1][3] = myMat[2][3] = 0.0f;
		myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
		myMat[3][3] = 1.0f;
	}
	else if (axis[0] == 0.0f && axis[1] == 1.0f && axis[2] == 0.0f) {
		myMat[0][0] = 1.0f - 2.0f * sinA2;
		myMat[0][1] = 0.0f;
		myMat[0][2] = -2.0f * sinA * cosA;
		myMat[1][0] = 0.0f;
		myMat[1][1] = 1.0f;
		myMat[1][2] = 0.0f;
		myMat[2][0] = 2.0f * sinA * cosA;
		myMat[2][1] = 0.0f;
		myMat[2][2] = 1.0f - 2.0f * sinA2;
		myMat[0][3] = myMat[1][3] = myMat[2][3] = 0.0f;
		myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
		myMat[3][3] = 1.0f;
	}
	else if (axis[0] == 0.0f && axis[1] == 0.0f && axis[2] == 1.0f) {
		myMat[0][0] = 1.0f - 2.0f * sinA2;
		myMat[0][1] = 2.0f * sinA * cosA;
		myMat[0][2] = 0.0f;
		myMat[1][0] = -2.0f * sinA * cosA;
		myMat[1][1] = 1.0f - 2.0f * sinA2;
		myMat[1][2] = 0.0f;
		myMat[2][0] = 0.0f;
		myMat[2][1] = 0.0f;
		myMat[2][2] = 1.0f;
		myMat[0][3] = myMat[1][3] = myMat[2][3] = 0.0f;
		myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
		myMat[3][3] = 1.0f;
	}
	else {
		Vec3f axis2(axis[0]*axis[0], axis[1]*axis[1], axis[2]*axis[2]);
    
		myMat[0][0] = 1.0f - 2.0f * (axis2[1] + axis2[2]) * sinA2;
		myMat[0][1] = 2.0f * (axis[0] * axis[1] * sinA2 + axis[2] * sinA * cosA);
		myMat[0][2] = 2.0f * (axis[0] * axis[2] * sinA2 - axis[1] * sinA * cosA);
		myMat[1][0] = 2.0f * (axis[1] * axis[0] * sinA2 - axis[2] * sinA * cosA);
		myMat[1][1] = 1.0f - 2.0f * (axis2[2] + axis2[0]) * sinA2;
		myMat[1][2] = 2.0f * (axis[1] * axis[2] * sinA2 + axis[0] * sinA * cosA);
		myMat[2][0] = 2.0f * (axis[2] * axis[0] * sinA2 + axis[1] * sinA * cosA);
		myMat[2][1] = 2.0f * (axis[2] * axis[1] * sinA2 - axis[0] * sinA * cosA);
		myMat[2][2] = 1.0f - 2.0f * (axis2[0] + axis2[1]) * sinA2;
		myMat[0][3] = myMat[1][3] = myMat[2][3] = 0.0f;
		myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
		myMat[3][3] = 1.0f;
	}
}

//
// set matrix to be a translation matrix
void
Matrix::setTranslate(const Vec3f& trans)
{
    myMat[0][0] = myMat[1][1] = myMat[2][2] = myMat[3][3] = 1.0f;
    myMat[0][1] = myMat[0][2] = myMat[0][3] = 0.0f;
    myMat[1][0] = myMat[1][2] = myMat[1][3] = 0.0f;
    myMat[2][0] = myMat[2][1] = myMat[2][3] = 0.0f;
    myMat[3][0] = trans[0];
    myMat[3][1] = trans[1];
    myMat[3][2] = trans[2];
    myMat[3][3] = 1.0f;
}

//
// set matrix to be a scale matrix
//
void
Matrix::setScale(const Vec3f& scale)
{
    myMat[0][0] = scale[0];
    myMat[1][1] = scale[1];
    myMat[2][2] = scale[2];
    myMat[3][3] = 1.0f;
    myMat[0][1] = myMat[0][2] = myMat[0][3] = 0.0f;
    myMat[1][0] = myMat[1][2] = myMat[1][3] = 0.0f;
    myMat[2][0] = myMat[2][1] = myMat[2][3] = 0.0f;
    myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
}


//
// set matrix to be a texture rotation matrix
//
void
Matrix::setTexRotate(float angle)
{    
    float sinA = (float)sin(angle);
    float cosA = (float)cos(angle);
    
    myMat[0][0] = cosA;
    myMat[0][1] = sinA;
    myMat[0][2] = 0.0f;
    myMat[1][0] = -sinA;
    myMat[1][1] = cosA;
    myMat[1][2] = 0.0f;
    myMat[2][0] = myMat[2][1] = 0.0f;
    myMat[2][2] = 1.0f;
    myMat[0][3] = myMat[1][3] = myMat[2][3] = 0.0f;
    myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
    myMat[3][3] = 1.0f;
}

//
// set matrix to be a texture translation matrix
void
Matrix::setTexTranslate(const Vec2f& trans)
{
    myMat[0][0] = myMat[1][1] = myMat[2][2] = myMat[3][3] = 1.0f;
    myMat[0][1] = myMat[0][2] = myMat[0][3] = 0.0f;
    myMat[1][0] = myMat[1][2] = myMat[1][3] = 0.0f;
    myMat[2][0] = myMat[2][1] = myMat[2][3] = 0.0f;
    myMat[3][0] = trans[0];
    myMat[3][1] = trans[1];
    myMat[3][2] = 0.0f;
    myMat[3][3] = 1.0f;
}

//
// set matrix to be a texture scale matrix
//
void
Matrix::setTexScale(const Vec2f& scale)
{
    myMat[0][0] = scale[0];
    myMat[1][1] = scale[1];
    myMat[2][2] = 1.0f;
    myMat[3][3] = 1.0f;
    myMat[0][1] = myMat[0][2] = myMat[0][3] = 0.0f;
    myMat[1][0] = myMat[1][2] = myMat[1][3] = 0.0f;
    myMat[2][0] = myMat[2][1] = myMat[2][3] = 0.0f;
    myMat[3][0] = myMat[3][1] = myMat[3][2] = 0.0f;
}

#define TEST_AND_MULT_IF_NOT_ZERO(a,b,c) if ((b!=0.0f) && (c!=0.0f)) a += b*c

//
// multiplies matrix by given matrix on the right
//
Matrix & 
Matrix::multRight(const Matrix& mat)
{
    float tmp[4][4];

	// unroll these loops for speed    
    for (uint32_t i=0; i<4; i++) {
		for (uint32_t j=0; j<4; j++) {
			tmp[i][j] = 0.0f;
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], myMat[i][0], mat[0][j]);
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], myMat[i][1], mat[1][j]);
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], myMat[i][2], mat[2][j]);
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], myMat[i][3], mat[3][j]);
		}
    }
    
    return *this = &(tmp[0][0]);
}

//
// multiplies matrix by given matrix on the left
//
Matrix & 
Matrix::multLeft(const Matrix& mat)
{
    float tmp[4][4];
    
	// unroll these loops for speed
    for (uint32_t i=0; i<4; i++) {
		for (uint32_t j=0; j<4; j++) {
			tmp[i][j] = 0.0f;
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], mat[i][0], myMat[0][j]);
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], mat[i][1], myMat[1][j]);
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], mat[i][2], myMat[2][j]);
			TEST_AND_MULT_IF_NOT_ZERO(tmp[i][j], mat[i][3], myMat[3][j]);
		}
	}

    return *this = &(tmp[0][0]);
}

//
// Multiplies given row vector by matrix, giving vector result
//
void
Matrix::multVecMatrix(const Vec3f &src, Vec3f &dst) const
{
    float	x,y,z,w;
    
	x = myMat[3][0];
	TEST_AND_MULT_IF_NOT_ZERO(x, src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[1], myMat[1][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[2], myMat[2][0]);

	y = myMat[3][1];
	TEST_AND_MULT_IF_NOT_ZERO(y, src[0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[1], myMat[1][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[2], myMat[2][1]);

	z = myMat[3][2];
	TEST_AND_MULT_IF_NOT_ZERO(z, src[0], myMat[0][2]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[1], myMat[1][2]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[2], myMat[2][2]);

	w = myMat[3][3];
	TEST_AND_MULT_IF_NOT_ZERO(w, src[0], myMat[0][3]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[1], myMat[1][3]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[2], myMat[2][3]);

	if (w != 1.0f) {
		w = 1.0f / w;
		dst.setValue(x*w, y*w, z*w);
	} else 
		dst.setValue(x,y,z);
}


//
// Multiplies given row vector by matrix, giving vector result
//
void
Matrix::multVecMatrix(const Vec2f &src, Vec2f &dst) const
{
    float	x,y,w;

    // don't need to include src[2] * MATRIX terms since src[2] is zero
	x = myMat[3][0];
	TEST_AND_MULT_IF_NOT_ZERO(x, src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[1], myMat[1][0]);

	y = myMat[3][1];
	TEST_AND_MULT_IF_NOT_ZERO(y, src[0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[1], myMat[1][1]);

	w = myMat[3][3];
	TEST_AND_MULT_IF_NOT_ZERO(w, src[0], myMat[0][3]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[1], myMat[1][3]);

	if (w != 1.0f) {
		w = 1.0f / w;
		dst.setValue(x*w, y*w);
	} else 
		dst.setValue(x,y);
}

//
// Multiplies given row vector by matrix, giving vector result
//
void
Matrix::multVecMatrix(const Vec3f &src, Vec4f &dst) const
{
    float	x,y,z,w;

	x = myMat[3][0];
	TEST_AND_MULT_IF_NOT_ZERO(x, src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[1], myMat[1][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[2], myMat[2][0]);

	y = myMat[3][1];
	TEST_AND_MULT_IF_NOT_ZERO(y, src[0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[1], myMat[1][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[2], myMat[2][1]);

	z = myMat[3][2];
	TEST_AND_MULT_IF_NOT_ZERO(z, src[0], myMat[0][2]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[1], myMat[1][2]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[2], myMat[2][2]);

	w = myMat[3][3];
	TEST_AND_MULT_IF_NOT_ZERO(w, src[0], myMat[0][3]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[1], myMat[1][3]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[2], myMat[2][3]);

	dst.setValue(x,y,z,w);
}

//
// Multiplies given row vector by matrix, giving vector result
//
void
Matrix::multVecMatrix(const Vec2f &src, Vec4f &dst) const
{
    float	x,y,z,w;

    // don't need to include src[2] * MATRIX terms since src[2] is zero
	x = myMat[3][0];
	TEST_AND_MULT_IF_NOT_ZERO(x, src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[1], myMat[1][0]);

	y = myMat[3][1];
	TEST_AND_MULT_IF_NOT_ZERO(y, src[0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[1], myMat[1][1]);

	z = myMat[3][2];
	TEST_AND_MULT_IF_NOT_ZERO(z, src[0], myMat[0][2]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[1], myMat[1][2]);

	w = myMat[3][3];
	TEST_AND_MULT_IF_NOT_ZERO(w, src[0], myMat[0][3]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[1], myMat[1][3]);

	dst.setValue(x,y,z,w);
}

void
Matrix::multVecMatrix(const Vec4f &src, Vec4f &dst) const
{
	// unlike the above methods, don't assume src[3] is 1 !!
	dst[0] = 0.0;
	TEST_AND_MULT_IF_NOT_ZERO(dst[0], src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[0], src[1], myMat[1][0]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[0], src[2], myMat[2][0]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[0], src[3], myMat[3][0]);

	dst[1] = 0.0;
	TEST_AND_MULT_IF_NOT_ZERO(dst[1], src[0], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[1], src[1], myMat[1][1]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[1], src[2], myMat[2][1]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[1], src[3], myMat[3][1]);

	dst[2] = 0.0;
	TEST_AND_MULT_IF_NOT_ZERO(dst[2], src[0], myMat[0][2]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[2], src[1], myMat[1][2]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[2], src[2], myMat[2][2]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[2], src[3], myMat[3][1]);

	dst[3] = 0.0;
	TEST_AND_MULT_IF_NOT_ZERO(dst[3], src[0], myMat[0][3]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[3], src[1], myMat[1][3]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[3], src[2], myMat[2][3]);
	TEST_AND_MULT_IF_NOT_ZERO(dst[3], src[3], myMat[3][3]);
}

//
// Multiplies given row vector by matrix, giving vector result
// src is assumed to be a direction vector, so translation part of
// matrix is ignored.
//

void
Matrix::multDirMatrix(const Vec3f &src, Vec3f &dst) const
{
    float	x,y,z;
    
    x = src[0]*myMat[0][0] + src[1]*myMat[1][0] + src[2]*myMat[2][0];
    y = src[0]*myMat[0][1] + src[1]*myMat[1][1] + src[2]*myMat[2][1];
    z = src[0]*myMat[0][2] + src[1]*myMat[1][2] + src[2]*myMat[2][2];
    
    dst.setValue(x, y, z);
}

//
// Multiplies given column vector by matrix, giving vector result
//
void
Matrix::multMatrixVec(const Vec3f &src, Vec3f &dst) const
{
    float	x,y,z,w;

	x = myMat[0][3];
	TEST_AND_MULT_IF_NOT_ZERO(x, src[0], myMat[0][0]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[1], myMat[0][1]);
	TEST_AND_MULT_IF_NOT_ZERO(x, src[2], myMat[0][2]);

	y = myMat[1][3];
	TEST_AND_MULT_IF_NOT_ZERO(y, src[0], myMat[1][0]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[1], myMat[1][1]);
	TEST_AND_MULT_IF_NOT_ZERO(y, src[2], myMat[1][2]);

	z = myMat[2][3];
	TEST_AND_MULT_IF_NOT_ZERO(z, src[0], myMat[2][0]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[1], myMat[2][1]);
	TEST_AND_MULT_IF_NOT_ZERO(z, src[2], myMat[2][2]);

	w = myMat[3][3];
	TEST_AND_MULT_IF_NOT_ZERO(w, src[0], myMat[3][0]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[1], myMat[3][1]);
	TEST_AND_MULT_IF_NOT_ZERO(w, src[2], myMat[3][2]);

	if (w != 1.0f) {
		w = 1.0f / w;
		dst.setValue(x*w, y*w, z*w);
	} else 
		dst.setValue(x,y,z);
}

//
// returns transpose of matrix
//
// transpose rotation portion of matrix
//
Matrix
Matrix::transpose() const
{
    Matrix mat;
    for (int i=0; i<4; i++)
		for (int j=0; j<4; j++)
			mat[i][j] = myMat[j][i];
		return mat;
}

//
// returns inverse of matrix
//
Matrix
Matrix::inverse() const 
{
    Matrix invMat;
    
    // use LU decomposition from Numerical Recipes
    Matrix tmpMat;
    tmpMat.setValue(&(myMat[0][0]));
    
    uint32_t indx[4];
    float d;
    float col[4];
    uint32_t i, j;
    
    if (!ludcmp(tmpMat, indx, d)) {
		tmpMat.makeIdentity();
		return tmpMat;
    }
	
    for (j=0; j<4; j++) {
		for (i=0; i<4; i++) {
			col[i] = 0.0f;
		}
		col[j] = 1.0f;
		lubksb(tmpMat, indx, col);
		for (i=0; i<4; i++) {
			invMat[i][j] = col[i];
		}
    }
    
    return invMat;
}

#define TINY 1e-20f
// from Numerical Recipes
bool
Matrix::ludcmp(Matrix& a, uint32_t indx[4], float& d) const
{
    int i, imax = 0, j, k;
    float big, dum, sum, temp;
    float vv[4];
   
    d = 1.0;
    for (i=0; i<4; i++) {
		big = 0.0f;
		for (j=0; j<4; j++) {
			if ((temp = (float)fabs(a[i][j])) > big) big = temp;
		}
		if (big == 0.0f) {
			return false;
		}
		
		vv[i] = 1.0f / big;
    }
    
    for (j=0; j<4; j++) {
		for (i=0; i<j; i++) {
			sum = a[i][j];
			for (k=0; k<i; k++) {
				sum -= a[i][k] * a[k][j];
			}
			a[i][j] = sum;
		}
		big = 0.0f;
		for (i=j; i<4; i++) {
			sum = a[i][j];
			for (k=0; k<j; k++) {
				sum-= a[i][k] * a[k][j];
			}
			a[i][j] = sum;
			if ((dum = vv[i] * (float)fabs(sum)) >= big) {
				big = dum;
				imax = i;
			}
		}
		if (j != imax) {
			for (k=0; k<4; k++) {
				dum = a[imax][k];
				a[imax][k] = a[j][k];
				a[j][k] = dum;
			}
			d = -d;
			vv[imax] = vv[j];
		}
		indx[j] = imax;
		if (a[j][j] == 0.0f) {
			a[j][j] = TINY;
		}
		if (j != 3) {
			dum = 1.0f / (a[j][j]);
			for (i=j+1; i<4; i++) {
				a[i][j] *= dum;
			}
		}
    }
    return true;
}
#undef TINY

// from Numerical Recipes
void
Matrix::lubksb(Matrix& a, uint32_t indx[4], float b[4]) const
{
    int i;
    int ii=-1;
    int ip;
    int j;
    float sum;
    
    for (i=0;i<4;i++) {
		ip = indx[i];
		sum = b[ip];
		b[ip]=b[i];
		if (ii >= 0) {
			for (j=ii; j<=i-1; j++) {
				sum -= a[i][j] * b[j];
			}
		} else {
			if (sum) {
				ii = i;
			}
		}
		b[i] = sum;
    }
    for (i=3; i>=0; i--) {
		sum = b[i];
		for (j=i+1; j<4; j++) {
			sum -= a[i][j] * b[j];
		}
		b[i] = sum / a[i][i];
    }
}

void 
Matrix::setValue(const Vec3f& translation, const Rotation& rotation, const Vec3f& scale, 
				   const Rotation& scaleOrientation, const Vec3f& center)
{
    // this is not optimal code speed-wise, but it's easy to understand
    // it could be improved by not doing 4x4 matrix multiplies, but
    // instead directly setting only those elements of the matrix
    // that are affected
    // I doubt that speed here matters very much though, as doing
    // all the per vertex calculations and pixel filling should swamp
    // the cost of the few extra multiplies
    // The cost is further diminished by the fact that these calculations
    // are only performed one time, unless the Transform node is
    // changing.  There should be relatively few modified Transform
    // nodes per frame
    
    Matrix tmpMat;
    
    Vec3f zeroVec(0.0f, 0.0f, 0.0f);
    Vec3f oneVec(1.0f, 1.0f, 1.0f);
    
    if (translation != zeroVec) {
		setTranslate(translation);
    } else {
		makeIdentity();
    }
    
    int useScale = (scale != oneVec);	// using int instead of bool
										// to avoid compiler warning,
										// since != returns an int
    bool useRotation = (rotation.getAngle() != 0.0f);
    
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
		bool useScaleOrientation = (scaleOrientation.getAngle() != 0.0f);
		
		if (useScaleOrientation) {
			tmpMat.setRotate(scaleOrientation);
			multLeft(tmpMat);
		}
		
		// if the scale vector is exactly zero, 
		// that will cause the matrix to be singular,
		// so set the scale to a very small value
		if (scale != zeroVec) {
			tmpMat.setScale(scale);
		} else {
			Vec3f verySmallScale(0.00000001f, 0.00000001f, 0.00000001f);
			tmpMat.setScale(verySmallScale);
		}
		multLeft(tmpMat);
		
		if (useScaleOrientation) {
			tmpMat.setRotate(scaleOrientation.inverse());
			multLeft(tmpMat);
		}
    }
    
    if (useCenter) {
		tmpMat.setTranslate(-center);
		multLeft(tmpMat);
    }
}

void
Matrix::setValue(const Vec3f& eye, const Vec3f& center, const Vec3f& up)
{
    // perform lookAt operation
    Vec3f f = center - eye;
    f.normalize();
    Vec3f tmpUp = up;
    tmpUp.normalize();
    Vec3f s = tmpUp.cross(f);
    Vec3f u = s.cross(f);
    s.normalize();
    u.normalize();
	
    myMat[0][0] =   s[0]; myMat[0][1] =   s[1]; myMat[0][2] =   s[2]; myMat[0][3] = 0.0F; 
    myMat[1][0] =   u[0]; myMat[1][1] =   u[1]; myMat[1][2] =   u[2]; myMat[1][3] = 0.0F; 
    myMat[2][0] =  -f[0]; myMat[2][1] =  -f[1]; myMat[2][2] =  -f[2]; myMat[2][3] = 0.0F;
    myMat[3][0] = eye[0]; myMat[3][1] = eye[1]; myMat[3][2] = eye[2]; myMat[3][3] = 1.0F;
}

/* unmatrix - Decompose a non-degenerate 4x4 transformation matrix into
* 	the sequence of transformations that produced it.
* [Sx][Sy][Sz][Shearx/y][Sx/z][Sz/y][Rx][Ry][Rz][Tx][Ty][Tz][P(x,y,z,w)]
*
* The coefficient of each transformation is returned in the corresponding
* element of the vector tran.
*
* Returns 1 upon success, 0 if the matrix is singular.
*
* Author:	Spencer W. Thomas
* 		University of Michigan
*
* Converted to Blendo by Chris Marrin
*/

Vec3f
combineVec(const Vec3f& a, const Vec3f& b, float ascl, float bscl) 
{
    Vec3f result;
    result[0] = (ascl * a[0]) + (bscl * b[0]);
    result[1] = (ascl * a[1]) + (bscl * b[1]);
    result[2] = (ascl * a[2]) + (bscl * b[2]);
    return result;
}

bool
Matrix::getValue(Vec3f& translation, Rotation& rotation, Vec3f& scale, Vec3f& shear)
{
    int i, j;
    Matrix locmat;
    Matrix pmat;
	
    /* Vector4 type and functions need to be added to the common set. */
    Vec3f row[3];
	
    locmat = *this;
	
    /* Normalize the matrix. */
    if ( locmat[3][3] == 0 )
		return false;
    for ( i=0; i<4;i++ )
		for ( j=0; j<4; j++ )
			locmat[i][j] /= locmat[3][3];
	
	/* pmat is used to solve for perspective, but it also provides
	 * an easy way to test for singularity of the upper 3x3 component.
	 */
	pmat = locmat;
	for ( i=0; i<3; i++ )
		pmat[i][3] = 0;
	pmat[3][3] = 1;
	
	if ((pmat[0][0] == 0 && pmat[0][1] == 0 && pmat[0][2] == 0) ||
		(pmat[1][0] == 0 && pmat[1][1] == 0 && pmat[1][2] == 0) ||
	(pmat[2][0] == 0 && pmat[2][1] == 0 && pmat[2][2] == 0))
	return false;
	
	/* First, isolate perspective.  This is the messiest. */
	locmat[0][3] = locmat[1][3] = locmat[2][3] = 0;
	locmat[3][3] = 1;
	
	/* Next take care of translation (easy). */
	for ( i=0; i<3; i++ ) {
		translation[i] = locmat[3][i];
		locmat[3][i] = 0;
	}
	
	/* Now get scale and shear. */
	for ( i=0; i<3; i++ ) {
		row[i][0] = locmat[i][0];
		row[i][1] = locmat[i][1];
		row[i][2] = locmat[i][2];
	}
	
	/* Compute X scale factor and normalize first row. */
	scale[0] = row[0].length();
	row[0].normalize();
	
	/* Compute XY shear factor and make 2nd row orthogonal to 1st. */
	shear[0] = row[0].dot(row[1]);
	row[1] = combineVec(row[1], row[0], 1.0, -shear[0]);
	
	/* Now, compute Y scale and normalize 2nd row. */
	scale[1] = row[1].length();
	row[1].normalize();
	shear[0] /= scale[1];
	
	/* Compute XZ and YZ shears, orthogonalize 3rd row. */
	shear[1] = row[0].dot(row[2]);
	row[2] = combineVec(row[2], row[0], 1.0, -shear[1]);
	shear[2] = row[1].dot(row[2]);
	row[2] = combineVec(row[2], row[1], 1.0, -shear[2]);
	
	/* Next, get Z scale and normalize 3rd row. */
	scale[2] = row[2].length();
	row[2].normalize();
	shear[1] /= scale[2];
	shear[2] /= scale[2];
	
	/* At this point, the matrix (in rows[]) is orthonormal.
	 * Check for a coordinate system flip.  If the determinant
	 * is -1, then negate the matrix and the scaling factors.
	 */
	if (row[0].dot(row[1].cross(row[2])) < 0)
		for ( i = 0; i < 3; i++ ) {
			scale[i] *= -1;
			row[i][0] *= -1;
			row[i][1] *= -1;
			row[i][2] *= -1;
		}
	
	/* Now, get the rotations out, as described in the gem. */
	float anglex, angley, anglez;
	angley = asin(-row[0][2]);
	if ( cos(angley) != 0 ) {
		anglex = atan2(row[1][2], row[2][2]);
		anglez = atan2(row[0][1], row[0][0]);
	} else {
		anglex = atan2(row[1][0], row[1][1]);
		anglez = 0;
	}
	
	float qu[4];
	float ti = anglex*0.5F;
	float tj = angley*0.5F;
	float th = anglez*0.5F;
	float ci = cos(ti); 
	float cj = cos(tj);
	float ch = cos(th);
	float si = sin(ti);
	float sj = sin(tj);
	float sh = sin(th);
	float cc = ci*ch;
	float cs = ci*sh;
	float sc = si*ch;
	float ss = si*sh;
	qu[0] = cj*sc - sj*cs;
	qu[1] = cj*ss + sj*cc;
	qu[2] = cj*cs - sj*sc;
	qu[3] = cj*cc + sj*ss;
	rotation.setQuaternion(qu);
	
	/* All done! */
	return true;
}

		
String
Matrix::toString()
{
	return String::format("[ %hf %hf %hf %hf , %hf %hf %hf %hf , %hf %hf %hf %hf , %hf %hf %hf %hf ]",
							  myMat[0][0], myMat[0][1], myMat[0][2], myMat[0][3],
							  myMat[1][0], myMat[1][1], myMat[1][2], myMat[1][3],
							  myMat[2][0], myMat[2][1], myMat[2][2], myMat[2][3],
							  myMat[3][0], myMat[3][1], myMat[3][2], myMat[3][3]);
}

