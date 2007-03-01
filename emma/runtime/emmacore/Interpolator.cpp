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

#include "Interpolator.h"
#include "FusionFloatArray.h"
#include "FusionEngine.h"

Fusion::ResultType
Interpolator::initializeClass()
{
	registerFunction("onValue", &Interpolator::onValue);
	registerFunction("evaluate", &Interpolator::evaluate);
	return Fusion::OK;
}

Fusion::ResultType
Interpolator::finalizeClass()
{
	return Fusion::OK;
}

Interpolator::Interpolator() :
myType(T_LINEAR),
myNumValuesPerKey(-1),
myLastKeyIndex(-1),
myNumElementsPerValue(0),
myF1(0), myF2(0), myF3(1), myF4(1)
{
	Fusion::Args args(getEngine());
	Fusion::FloatArray::create(args, 0);
	myValue = args[-1];
	args.pop();
	setProperty("__value", myValue);
}

int
Interpolator::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("key", -2))
			_setKey(args[-1]);
		if (args.isEqual("keyValue", -2))
			_setKeyValue(args[-1]);
		if (args.isEqual("type", -2))
			_setType(args[-1].getString());
		if (args.isEqual("fraction", -2)) {
			evaluate(myValue, 0,0,0, (float) args[-1].getNumber());
			if (myOnValueFunc.isFunction()) {
				myOnValueFunc.callValue(Fusion::Value(this), myValue);
			}
		}			
		else if (args.isEqual("timingFunction", -2)) {
			// later...
		}
		else if (args.isEqual("onValue", -2)) {
			// if we have a string, convert it into a function
			Fusion::Value f = args[-1];
			if (f.isString()) {
				if (f.getString().isEmpty())
					f.setValue();
				else
					f = createEventFunction(f.getString());
			}
			else if (!f.isCallable()) {
				f.setValue();
				getEngine()->log(Fusion::L_ERROR,"emcore ", "invalid value set for 'onValue'");
			}
			
			setProperty("__onValue", f);
			myOnValueFunc = f;
		}
	}

	return Fusion::Object::setIndex(l);
}

void
Interpolator::_recomputeValues()
{
	myNumValuesPerKey = (myKeys.getNum() > 0) ? (myKeyValues.getNum() / myKeys.getNum()) : 0;
	if (myKeys.getNum() != 0 && myKeyValues.getNum() != 0 && myNumValuesPerKey * myKeys.getNum() != myKeyValues.getNum()) {
		getEngine()->log(Fusion::L_ERROR,"emcore ", "VectorInterpolator: invalid number of keys (%d) or keyValues (%d)",
								myKeys.getNum(), myKeyValues.getNum());
		myNumValuesPerKey = 0;
	}
	
	myLastKeyIndex = -1;
}

void
Interpolator::_setKey(const Fusion::Value& key)
{
	Fusion::Value val;
	
	if (key.isString()) {
		Fusion::Args args(getEngine());
		args.parseString(key.getString());
		val = args[-1];
		args.pop();
	}
	else
		val = key;
		
	uint32_t n = val.getNum();
	myKeys.setNum(n);
	if (n == 0)
		return;
	
	const float* v = val.getFloatV();
	if (v != NULL) {
		// do it the quick way
		memcpy(&(myKeys[0]), v, n*sizeof(float));
	}
	else {
		// do it the slow way
		for (uint32_t i = 1; i <= n; ++i) {
			myKeys[i-1] = (float) val.getProperty(i).getNumber();
		}
	}
	
	_recomputeValues();
}

void
Interpolator::_setKeyValue(const Fusion::Value& keyval)
{
	Fusion::Value val;
	
	if (keyval.isString()) {
		Fusion::Args args(getEngine());
		args.parseString(keyval.getString());
		val = args[-1];
		args.pop();
	}
	else
		val = keyval;
		
	uint32_t n = val.getNum();
	myKeyValues.setNum(n);
	if (n == 0)
		return;
	
	const float* v = val.getFloatV();
	if (v != NULL) {
		// do it the quick way
		memcpy(&(myKeyValues[0]), v, n*sizeof(float));
	}
	else {
		// do it the slow way
		for (uint32_t i = 1; i <= n; ++i) {
			myKeyValues[i-1] = (float) val.getProperty(i).getNumber();
		}
	}
	
	_recomputeValues();
}

void
Interpolator::_setType(const Fusion::String& type)
{
	if (type == "LINEAR") {
		myType = T_LINEAR;
		myNumElementsPerValue = 0;
	}
	else if (type == "SPHERICAL") {
		myType = T_SPHERICAL;
		myNumElementsPerValue = 4;
	}
	else if (type == "RGB") {
		myType = T_RGB;
		myNumElementsPerValue = 3;
	}
	else if (type == "RGBA") {
		myType = T_RGBA;
		myNumElementsPerValue = 4;
	}
	else if (type == "NORMAL") {
		myType = T_NORMAL;
		myNumElementsPerValue = 3;
	}
	else if (type == "FAST_NORMAL") {
		myType = T_FAST_NORMAL;
		myNumElementsPerValue = 3;
	}
}

void
Interpolator::evaluate(Fusion::Value& vertex, int32_t offset, int32_t nelts, int32_t stride, float fraction)
{
	if (myNumValuesPerKey <= 0)
		return;
	
	float* vertexArray = vertex.getFloatV();
	
	/*
	// modify fraction for ease in/ease out, if needed
	if (myEaseInFraction > 0 && myEaseOutFraction < 1) {
		float v0 = 2/(1+myEaseOutFraction-myEaseInFraction);
		if (fraction < myEaseInFraction) {
			fraction = v0*fraction*fraction/(2*myEaseInFraction);
		}
		else if (fraction > myEaseOutFraction) {
			fraction = 1-fraction;
			fraction = v0*fraction*fraction/(2*(1-myEaseOutFraction));
			fraction = 1-fraction;
		}
		else {
			fraction = fraction - myEaseInFraction*1/2;
			fraction /= myEaseOutFraction + (1-myEaseOutFraction-(1*myEaseInFraction))/2;
		}
	}
	*/
	
	// see if the cached key is the right one
	if (myLastKeyIndex >= 0) {
		if (myKeys[myLastKeyIndex] > fraction) {
			// see if it is down one
			if (myLastKeyIndex == 0 || myKeys[--myLastKeyIndex] > fraction) {
				myLastKeyIndex = -1;
			}
		}
		else if (myKeys[myLastKeyIndex+1] < fraction) {
			// see if it is up one
			if (myLastKeyIndex >= (int32_t) (myKeys.getNum()-1) || myKeys[++myLastKeyIndex+1] < fraction) {
				myLastKeyIndex = -1;
			}
		}
	}
	
	if (myLastKeyIndex < 0) {
		// cached index is invalid. Find it using a binary search
		float* lo = &(myKeys[0]);
		float* hi = lo+myKeys.getNum()-1;
		float* mid;
		int32_t half;
		int32_t num = myKeys.getNum();
		float* result = NULL;
		
		while (1) {
			if (half = num / 2)
			{
				mid = lo + (num & 1 ? half : (half - 1));
				if (fraction == *mid) {
					result = mid;
					break;
				}
				else if (fraction < *mid) {
					hi = mid - 1;
					num = (num & 1) ? half : half-1;
				}
				else {
					lo = mid + 1;
					num = half;
				}
			}
			else {
				result = lo;
				if (fraction > *result)
					result++;
				
				break;
			}
		}
		
		myLastKeyIndex = ((int32_t)(result - &(myKeys[0]))) - 1;
	}
	
	// just leave if fraction is out of range
	if (myLastKeyIndex < 0)
		return;
	
	// now we can do the work
	int32_t nloops;
	
	// myNumValuesPerKey must be evenly divisible by nelts
	if (nelts > 0) {
		if ((myNumValuesPerKey % nelts) != 0) {
			getEngine()->log(Fusion::L_ERROR,"emcore", "VectorInterpolator: the number of values per key (%d) must be", myNumValuesPerKey);
			getEngine()->log(Fusion::L_ERROR,"emcore", "    divisible by the the number of elements to be interpolated (%d)", nelts);
			myNumValuesPerKey = 0;
			return;
		}
		else if (nelts == 1 && (myType == T_RGB || myType == T_RGBA)) {
			// handle special packed color case
			nloops = myNumValuesPerKey;
		}
		else {
			nloops = myNumValuesPerKey / nelts;
			
			if (myNumElementsPerValue != 0 && myNumElementsPerValue != nelts) {
				getEngine()->log(Fusion::L_ERROR,"emcore", "VectorInterpolator: wrong number of elements (%d) for this type", nelts);
				myNumValuesPerKey = 0;
				return;
			}
		}
	}
	else {
		nelts = (myNumElementsPerValue != 0) ? myNumElementsPerValue : 1;
		nloops = myNumValuesPerKey / nelts;
	}
	
	if (stride == 0)
		stride = nelts;
	
	float div = (myKeys[myLastKeyIndex + 1] - myKeys[myLastKeyIndex]);
	if (div == 0)
		return;
		
	float t = (fraction - myKeys[myLastKeyIndex]) / div;
	int32_t ikeyval = myLastKeyIndex * myNumValuesPerKey;
	float* v = new float[nelts];
	
	for (int32_t i = 0; i < nloops; ++i) {
		int32_t base = i*nelts;
		
		switch(myType) {
		case T_LINEAR:
			for (int32_t j = 0; j < nelts; ++j) {
				v[j] = (1-t) * myKeyValues[ikeyval+j+base] + t * myKeyValues[ikeyval+myNumValuesPerKey+j+base];
			}
			break;
		case T_SPHERICAL:
			{
				// do a slerp
				Fusion::Rotation r, r1, r2;
				
				float *v1 = &(myKeyValues[ikeyval+i+base]);
				float *v2 = &(myKeyValues[ikeyval+myNumValuesPerKey+i+base]);
				r1.setValue(Fusion::Vec3f(v1), v1[3]);
				r2.setValue(Fusion::Vec3f(v2), v2[3]);
				r = Fusion::Rotation::slerp(r1, r2, t);
				v[0] = r.getAxis()[0];
				v[1] = r.getAxis()[1];
				v[2] = r.getAxis()[2];
				v[3] = r.getAngle();
				break;
			}
		case T_RGB:
			Fusion::Color3f::interpolate(t, v, &(myKeyValues[ikeyval+i+base]), &(myKeyValues[ikeyval+myNumValuesPerKey+i+base]));
			break;
		case T_RGBA:
			Fusion::Color3f::interpolate(t, v, &(myKeyValues[ikeyval+i+base]), &(myKeyValues[ikeyval+myNumValuesPerKey+i+base]));
			v[3] = (1-t) * myKeyValues[ikeyval+i+base+3] + t * myKeyValues[ikeyval+myNumValuesPerKey+i+base+3];
			break;
		case T_NORMAL:
			{
				Fusion::Vec3f n1, n2;
				Fusion::Vec3f r;
				Fusion::Rotation rot;
				
				n1.setValue(&(myKeyValues[ikeyval+i+base]));
				n2.setValue(&(myKeyValues[ikeyval+myNumValuesPerKey+i+base]));
				
				rot.setValue(n1, n2);
				
				rot[3] = t * rot.getAngle();
				Fusion::Matrix mat;
				mat.setRotate(rot);
				mat.multVecMatrix(n1, r);
				r.normalize();
				v[0] = r[0];
				v[1] = r[1];
				v[2] = r[2];
				
				break;
			}
		case T_FAST_NORMAL:
			{
				Fusion::Vec3f n1, n2;
				Fusion::Vec3f r;
				
				// use a faster linear interpolation method. This is pretty accurate
				// up to about a 30 degree angle between the interpolants.
				n1.setValue(&(myKeyValues[ikeyval+i+base]));
				n2.setValue(&(myKeyValues[ikeyval+myNumValuesPerKey+i+base]));
				
				r.setValue((1-t) * n1[0] + t * n2[0], (1-t) * n1[1] + t * n2[1], (1-t) * n1[2] + t * n2[2]);
				r.normalize();
				v[0] = r[0];
				v[1] = r[1];
				v[2] = r[2];
				
				break;
			}
		case T_MATRIX2D:
			// TODO: CFM - later...
			break;
		}
		
		// output the value
		// If the vertex is a float* we can do it the fast way. Otherwise, we need to do it the slow way
		if (vertexArray != NULL) {
			memcpy(vertexArray+offset, v, sizeof(float) * nelts);
		}
		else {
			for (int32_t i = 0; i < nelts; ++i) {
				vertex.setProperty(offset+i, v[i]);
			}
		}
		
		offset += stride;
	}
	
	delete v;
}


/* Easing...
 
 to compute fraction
 if (myEaseInFraction > 0 && myEaseOutFraction < 1) {
 if (frac < myEaseInFraction) {
 float u = frac / myEaseInFraction;
 frac = u*u*u*myEaseI42;
 }
 else if (frac > myEaseOutFraction) {
 float u = (frac - myEaseOutFraction)/(1.0f - myEaseOutFraction);
 frac =  u*(3.0f + u*(u - 3.0f))*(1.0f - myEaseO12) +  myEaseO12;
 }
 else
 frac = (frac - myEaseOffset) * myEaseScale;
 }
 */
