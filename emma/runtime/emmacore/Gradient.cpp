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

#include "Gradient.h"
#include "RenderableNode.h"
#include "Interpolator.h"
#include "FusionFloatArray.h"

Fusion::ResultType
GradientNode::initializeClass()
{
	registerFunction("getGradient", &GradientNode::getGradient);
	registerFunction("getGradientType", &GradientNode::getGradientType);
	return Fusion::OK;
}

Fusion::ResultType
GradientNode::finalizeClass()
{
	return Fusion::OK;
}

Fusion::Value
GradientNode::getGradient()
{
	uint32_t nstops = getNumChildren();
	float stopOffset = 0;
	Fusion::Color4f stopColor;
	
	Fusion::Vector<float> keys;
	Fusion::Vector<float> keyValues;
	
	for (uint32_t istop = 0; istop < nstops; ++istop) {
		Fusion::Value stop = getChild(istop);
		if (stop.isUndefined())
			return Fusion::Value();
		
		stopOffset = (float) stop.getProperty("offset").getNumber();
		if (IS_NAN(stopOffset))
			return Fusion::Value();
			
		if (stopOffset < 0)
			stopOffset = 0;
		if (stopOffset > 1)
			stopOffset = 1;
			
		RenderableNode::getPropertyOrStyle(stop, "stop-color").getValue(stopColor);
		float opacity = (float) RenderableNode::getPropertyOrStyle(stop, "stop-opacity").getNumber();
		if (!IS_NAN(opacity))
			stopColor[3] = opacity;
			
		// if the first stop is not at offset 0, add one there
		if (istop == 0 && stopOffset != 0) {
			keys.append(0);
			keyValues.append(stopColor[0]);
			keyValues.append(stopColor[1]);
			keyValues.append(stopColor[2]);
			keyValues.append(stopColor[3]);
		}
		
		keys.append(stopOffset);
		keyValues.append(stopColor[0]);
		keyValues.append(stopColor[1]);
		keyValues.append(stopColor[2]);
		keyValues.append(stopColor[3]);
	}
	
	// if the last stop was not 1, add one there
	if (stopOffset != 1) {
		keys.append(1);
		keyValues.append(stopColor[0]);
		keyValues.append(stopColor[1]);
		keyValues.append(stopColor[2]);
		keyValues.append(stopColor[3]);
	}

	Fusion::Value interp = Interpolator::create(0);
	interp.setProperty("key", Fusion::FloatArray::create(keys));
	interp.setProperty("keyValue", Fusion::FloatArray::create(keyValues));
	return interp;
}

Fusion::ResultType
RadialGradient::initializeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
RadialGradient::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
LinearGradient::initializeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
LinearGradient::finalizeClass()
{
	return Fusion::OK;
}
