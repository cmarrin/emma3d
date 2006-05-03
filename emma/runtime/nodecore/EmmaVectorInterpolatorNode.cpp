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

#include "EmmaVectorInterpolatorNode.h"
#include "FusionObject.h"
#include "EmmaIInstance.h"
#include "EmmaMatrix.h"

using namespace Emma;
using namespace Fusion;

ResultType
VectorInterpolatorNode::initializeClass()
{
	registerField("key",				"MFFloat");
	registerField("keyValue",			"MFFloat");
	registerField("type",				"SFString", "LINEAR");
	registerField("easeInFraction",		"SFFloat", 0);
	registerField("easeOutFraction",	"SFFloat", 0);

	registerFunction("evaluate", &VectorInterpolatorNode::evaluate);

	return OK;
}

ResultType
VectorInterpolatorNode::finalizeClass()
{
	return OK;
}

ResultType
VectorInterpolatorNode::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("key", property) == 0 || strcmp("keyValue", property) == 0) {
		setEventsProcessed();
	}
	else if (strcmp("type", property) == 0) {
		String t = value.getString();

		if (t == "LINEAR") {
			myType = T_LINEAR;
			myNumElementsPerValue = 0;
		}
		else if (t == "SPHERICAL") {
			myType = T_SPHERICAL;
			myNumElementsPerValue = 4;
		}
		else if (t == "RGB") {
			myType = T_RGB;
			myNumElementsPerValue = 3;
		}
		else if (t == "RGBA") {
			myType = T_RGBA;
			myNumElementsPerValue = 4;
		}
		else if (t == "NORMAL") {
			myType = T_NORMAL;
			myNumElementsPerValue = 3;
		}
		else if (t == "FAST_NORMAL") {
			myType = T_FAST_NORMAL;
			myNumElementsPerValue = 3;
		}
		else if (t == "MATRIX2D") {
			myType = T_MATRIX2D;
			myNumElementsPerValue = 6;
		}
		else {
			IInstance::log(L_ERROR,"ncore ", "VectorInterpolator: invalid type '%s'", t.getString());
		}
	}
	else if (strcmp("easeInFraction", property) == 0) {
		float easeInFraction = (float) value.getNumber();

		if (easeInFraction < 0 || easeInFraction > 1) {
			IInstance::log(L_ERROR,"ncore ", "easeInFraction (%f) must be between 0 and 1", easeInFraction);
		}
		else {
			myEaseInFraction = easeInFraction;
		}
	}
	else if (strcmp("easeOutFraction", property) == 0) {
		float easeOutFraction = 1.0f - (float) value.getNumber();

		if (easeOutFraction < 0 || easeOutFraction > 1) {
			IInstance::log(L_ERROR,"ncore ", "easeOutFraction (%f) must be between 0 and 1", easeOutFraction);
		}
		else {
			myEaseOutFraction = easeOutFraction;
		}
	}

	return OK;
}

void
VectorInterpolatorNode::eventsProcessed()
{
	Value val;
	getProperty("keyValue", val);
	myKeyValues = val.getFloatV();
	val.getProperty("length", val);
	myNumKeyValues = val.getInt32();

	getProperty("key", val);
	myKeys = val.getFloatV();
	val.getProperty("length", val);
	myNumKeys = val.getInt32();

	myNumValuesPerKey = (myNumKeys > 0) ? (myNumKeyValues / myNumKeys) : 0;
	if (myNumValuesPerKey * myNumKeys != myNumKeyValues) {
		IInstance::log(L_ERROR,"ncore ", "VectorInterpolator: invalid number of myKeys (%d) or keyValues (%d)",
							myNumKeys, myNumKeyValues);
		myNumValuesPerKey = 0;
	}

	myLastKeyIndex = -1;
}

void
VectorInterpolatorNode::evaluate(Value& vertex, int32_t offset, int32_t nelts, int32_t stride, float fraction)
{
	if (myNumValuesPerKey <= 0)
		return;

	float* vertexArray = vertex.getFloatV();

	if (myKeys == NULL || myKeyValues == NULL)
		return;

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
			if (myLastKeyIndex >= myNumKeys-1 || myKeys[++myLastKeyIndex+1] < fraction) {
				myLastKeyIndex = -1;
			}
		}
	}

	if (myLastKeyIndex < 0) {
		// cached index is invalid. Find it using a binary search
		float* lo = myKeys;
		float* hi = myKeys+myNumKeys-1;
		float* mid;
		int32_t half;
		int32_t num = myNumKeys;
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

		myLastKeyIndex = ((int32_t)(result - myKeys)) - 1;
	}

	// just leave if fraction is out of range
	if (myLastKeyIndex < 0)
		return;

	// now we can do the work
	int32_t nloops;

	// myNumValuesPerKey must be evenly divisible by nelts
	if (nelts > 0) {
		if ((myNumValuesPerKey % nelts) != 0) {
			IInstance::log(L_ERROR,"ncore ", "VectorInterpolator: the number of values per key (%d) must be", myNumValuesPerKey);
			IInstance::log(L_ERROR,"ncore ", "    divisible by the the number of elements to be interpolated (%d)", nelts);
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
				IInstance::log(L_ERROR,"ncore ", "VectorInterpolator: wrong number of elements (%d) for this type", nelts);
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

	float t = (fraction - myKeys[myLastKeyIndex]) / (myKeys[myLastKeyIndex + 1] - myKeys[myLastKeyIndex]);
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
					Rotation r, r1, r2;

					float *v1 = myKeyValues + ikeyval+i+base;
					float *v2 = myKeyValues + ikeyval+myNumValuesPerKey+i+base;
					r1.setValue(Vec3f(v1), v1[3]);
					r2.setValue(Vec3f(v2), v2[3]);
					r = Rotation::slerp(r1, r2, t);
					v[0] = r.getAxis()[0];
					v[1] = r.getAxis()[1];
					v[2] = r.getAxis()[2];
					v[3] = r.getAngle();
					break;
				}
			case T_RGB:
				Color3f::interpolate(t, v, myKeyValues+ikeyval+i+base, myKeyValues+ikeyval+myNumValuesPerKey+i+base);
				break;
			case T_RGBA:
				Color3f::interpolate(t, v, myKeyValues+ikeyval+i+base, myKeyValues+ikeyval+myNumValuesPerKey+i+base);
				v[3] = (1-t) * myKeyValues[ikeyval+i+base+3] + t * myKeyValues[ikeyval+myNumValuesPerKey+i+base+3];
				break;
			case T_NORMAL:
				{
					Vec3f n1, n2;
					Vec3f r;
					Rotation rot;

					n1.setValue(myKeyValues+ikeyval+i+base);
					n2.setValue(myKeyValues+ikeyval+myNumValuesPerKey+i+base);

					rot.setValue(n1, n2);

					rot[3] = t * rot.getAngle();
					Matrix mat;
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
					Vec3f n1, n2;
					Vec3f r;

					// use a faster linear interpolation method. This is pretty accurate
					// up to about a 30 degree angle between the interpolants.
					n1.setValue(myKeyValues+ikeyval+i+base);
					n2.setValue(myKeyValues+ikeyval+myNumValuesPerKey+i+base);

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