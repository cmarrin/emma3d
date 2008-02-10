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
#include "FusionVec3f.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Color3f
	//
	//  3D vector used to represent an RGB color. Each component of the vector is 
	// a floating-point number between 0.0 and 1.0 .
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Color3f : public Vec3f {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Color3f();

		// Constructor given an BbVec3f
		Color3f(const Vec3f vec3f) { setValue(vec3f.getValue()); }

		// Constructor given an array of 3 components
		Color3f(const float rgb[3])				{ setValue(rgb); }

		// Constructor given 3 individual components
		Color3f(float r, float g, float b)			{ setValue(r, g, b); }


		//
		// HSV routines. Those are 3 floats containing the Hue, Saturation and
		// Value (same as brightness) of the color.
		//

		// Sets value of color vector from 3 hsv components
		Color3f &	setHSVValue(float h, float s, float v);

		// Sets value of color vector from array of 3 hsv components
		Color3f &	setHSVValue(const float hsv[3])
				{ return setHSVValue(hsv[0], hsv[1], hsv[2]); }

		// Returns 3 individual hsv components
		void	getHSVValue(float &h, float &s, float &v) const
		{
			float hsv[3];
			getHSVValue(hsv, getValue());
			h = hsv[0];
			s = hsv[1];
			v = hsv[2];
		}

		// Returns an array of 3 hsv components
		void	getHSVValue(float hsv[3]) const
		{
			getHSVValue(hsv, getValue());
		}

		static void		getHSVValue(float* hsv, const float* rgb);

		static void		interpolate(float t, float* v, const float* c1, const float* c2)
		{
			float hsv1[3];
			float hsv2[3];

			getHSVValue(hsv1, c1);
			getHSVValue(hsv2, c2);

			// do shortest distance for h
			float diff = hsv2[0] - hsv1[0];

			if (diff > 0) {
				if (diff < 0.5) {
					v[0] = diff * t + hsv1[0];
				}
				else {
					float h = hsv1[0] - (1-diff)*t;
					v[0] = (h < 0) ? (h+1) : h;
				}
			}
			else {
				if (diff > -0.5) {
					v[0] = diff * t + hsv1[0];
				}
				else {
					// wrap case
					float h = hsv1[0] + (1+diff)*t;
					v[0] = (h > 1) ? (h-1) : h;
				}
			}

			// for s and v, just do linear
			v[1] = (1-t) * hsv1[1] + t * hsv2[1];
			v[2] = (1-t) * hsv1[2] + t * hsv2[2];
		}

	};

}
