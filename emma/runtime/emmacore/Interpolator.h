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

#include "luafusion/FusionObject.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Interpolator
//
//  Interpolates key frames
//
//////////////////////////////////////////////////////////////////////////////

#ifdef CDK
/// Interpolator interpolates key frames.
#endif //CDK

#ifdef SDK
/// Interpolator interpolates key frames.
/// @remarks Base class <i>Object</i>
/// @author Chris Marrin @date 7/3/2006
#endif // SDK

class Interpolator : public Fusion::Object {
	enum Type { T_LINEAR, T_SPHERICAL, T_RGB, T_RGBA, T_NORMAL, T_FAST_NORMAL, T_MATRIX2D };

	protected:
	virtual ~Interpolator() { }
	
	public:
	Interpolator();
	DECLARE_CLASS(Interpolator, Object);
	
	virtual int		setIndex(lua_State* l);

	virtual void onValue(Fusion::Value& func)		{ myOnValueFunc = func; setProperty("__onValueFunc", myOnValueFunc); }
	virtual void evaluate(Fusion::Value& vertex, int32_t offset, int32_t nelts, int32_t stride, float fraction);
	
	protected:
	virtual void _setKey(const Fusion::Value& key);
	virtual void _setKeyValue(const Fusion::Value& keyval);
	virtual void _setType(const Fusion::String& type);

	// Main evaluation function. Pass in an object or table where the output values are to be placed.
	// This is assumed to something like a FloatArray, but could also be an Array or other Object.
	// Starting at offset elements into this array, interpolated values are placed
	// in the array with stride elements between each set of values. The nelts value is the
	// number of elements per set of values. Nelts can generally be inferred from the type
	// being interpolated. But For color interpolation, the value could be separate floating
	// point RGB or RGBA values or a single 32 bit quantity with a packed color. Nelts
	// determines this. Fraction is the input to the interpolation.
	void				_recomputeValues();
		
	private:
	Type					myType;
	int32_t					myNumValuesPerKey;
	int32_t					myLastKeyIndex;
	Fusion::Vector<float>	myKeys;
	Fusion::Vector<float>	myKeyValues;
	int32_t					myNumElementsPerValue;
	
	Fusion::Value			myOnValueFunc;
	Fusion::Value			myValue;			 /// saved FloatArray for reuse as value output
	
	// easing in parameters
	float					myF1, myF2, myF3, myF4;
};


	