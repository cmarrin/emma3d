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

#include "RenderableNode.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: TSpan
//
//  string of characters with formatting
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// TSpan is a string of characters with formatting.
#endif //CDK

#ifdef SDK
/// TSpan is a string of characters with formatting.
/// @remarks Base class <i>Object</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class TSpan : public Fusion::Object
{
protected:
	TSpan()	{ }
	virtual ~TSpan()	{ }
	
public:
	DECLARE_CLASS(TSpan, Object);

	void					setString(const Fusion::String& s)	{ myString = s; }
	const Fusion::String&	getString() const					{ return myString; }
	
private:
	Fusion::String	myString;
};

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
	Text() : myFontManager(myFontEngine), myCurves(myFontManager.path_adaptor()), myContour(myCurves), myImage(NULL), myIsDirty(true)	{ }
	virtual ~Text();

public:
	typedef agg::renderer_base<agg::pixfmt_bgra32> renderer_base;
	typedef agg::renderer_scanline_aa_solid<renderer_base> renderer_solid;
	typedef agg::scanline_p8 scanline_type;
	typedef agg::font_engine_freetype_int32 font_engine_type;
	typedef agg::font_cache_manager<font_engine_type> font_manager_type;
	typedef agg::conv_curve<font_manager_type::path_adaptor_type> curves;
	typedef agg::conv_contour<agg::conv_curve<font_manager_type::path_adaptor_type> > contours;

	DECLARE_CLASS(Text, RenderableNode);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	virtual void	addChild(const Fusion::Value& val);
	virtual int		setIndex(lua_State* l);
	
	virtual void	render(Window* window);
	
protected:
	void			addSpan(TSpan* span);
	Fusion::Value	getSpans();
	
	bool			loadFont(const Fusion::String& name, const Fusion::String& style);
	void			renderText(Window* window);
	
private:
    font_engine_type	myFontEngine;
    font_manager_type	myFontManager;
    curves				myCurves;
    contours			myContour;
	
	PlatformImage*		myImage;
	
	double				myXOffset, myYOffset;
	double				myXPos, myYPos;
	bool				myIsDirty;
};


