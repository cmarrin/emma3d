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
#include "FusionColor3f.h"
#include "FusionVec4f.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Color4f
	//
	//  4D vector used to represent an RGBA color. Each component of the vector is 
	// a floating-point number between 0.0 and 1.0 .
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Color4f : public Vec4f {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Color4f();

		// Constructor given an BbVec4f
		Color4f(const Vec4f vec4f) { setValue(vec4f.getValue()); }

		// Constructor given an array of 4 components
		Color4f(const float rgba[4])				{ setValue(rgba); }

		// Constructor given 4 individual components
		Color4f(float r, float g, float b, float a)			{ setValue(r, g, b, a); }


		//
		// HSV routines. Those are 3 floats containing the Hue, Saturation and
		// Value (same as brightness) of the color.
		//

		// Sets value of color vector from 3 hsv components plus alpha
		Color4f &	setHSVAValue(float h, float s, float v, float a);

		// Sets value of color vector from array of 3 hsv components plus alpha
		Color4f &	setHSVAValue(const float hsva[4])
				{ return setHSVAValue(hsva[0], hsva[1], hsva[2], hsva[3]); }

		// Returns 3 individual hsv components plus alpha
		void	getHSVAValue(float &h, float &s, float &v, float &a) const;

		// Returns an array of 3 hsv components plus alpha
		void	getHSVAValue(float hsva[4]) const
 				{ getHSVAValue(hsva[0], hsva[1], hsva[2], hsva[3]); }
				
		Color4f &		operator =(const Color3f c) { setValue(c[0], c[1], c[2], 1); return *this; }
	};

}
