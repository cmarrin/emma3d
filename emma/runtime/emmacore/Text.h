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

#include "agg_rendering_buffer.h"
#include "agg_renderer_base.h"
#include "agg_renderer_scanline.h"
#include "agg_pixfmt_rgba.h"
#include "agg_scanline_p.h"
#include "agg_rasterizer_scanline_aa.h"
#include "agg_font_freetype.h"
#include "agg_conv_curve.h"
#include "agg_conv_contour.h"

#include "TSpan.h"
#include "Renderer2D.h"
#include "RenderableNode.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Text
//
//  text object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Text is a 2D text object.
#endif //CDK

#ifdef SDK
/// Text is a 2D text object.
/// @remarks Base class <i>RenderableNode</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class PlatformImage;

class Text : public RenderableNode
{
protected:
	Text();
	virtual ~Text();

public:
	DECLARE_CLASS(Text, RenderableNode);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	virtual void	addChild(const Fusion::Value& val);
	virtual int		setIndex(lua_State* l);
	
	virtual void	render(Window* window);
	
protected:
	void			addSpan(TSpan* span);
	Fusion::Value	getSpans();
	
private:
    Renderer2D::curves		myCurves;
    Renderer2D::contours	myContour;
	PlatformImage*			myImage;
	Fusion::Vec2f			myOrigin;
	bool					myIsStringDirty, myIsFontDirty;
	Fusion::String			myFontFileName;
	int32_t					myFontIndex;
	float					myFontSize;
};


