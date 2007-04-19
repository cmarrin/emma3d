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
#include "agg_pixfmt_gray.h"
#include "agg_scanline_p.h"
#include "agg_rasterizer_scanline_aa.h"
#include "agg_font_freetype.h"
#include "agg_conv_curve.h"
#include "agg_conv_contour.h"

#include "FusionObject.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Text
//
//  text object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// TextRenderer is a 2D text renderer.
#endif //CDK

#ifdef SDK
/// TextRenderer is a 2D text renderer.
/// @remarks Base class <i>Object</i>
/// @author Chris Marrin @date 3/7/2006
#endif // SDK

class PlatformImage;
class Window;
class path_renderer;

class Renderer2D : public Fusion::Object
{
protected:
	Renderer2D() : myFontManager(myFontEngine)	{ }
	virtual ~Renderer2D();

public:
	typedef agg::renderer_base<agg::pixfmt_bgra32> renderer_base_bgra32;
	typedef agg::renderer_base<agg::pixfmt_gray8> renderer_base_gray8;
	typedef agg::renderer_scanline_aa_solid<renderer_base_bgra32> renderer_solid_bgra32;
	typedef agg::scanline_p8 scanline_type;
	typedef agg::font_engine_freetype_int32 font_engine_type;
	typedef agg::font_cache_manager<font_engine_type> font_manager_type;
	typedef agg::conv_curve<font_manager_type::path_adaptor_type> curves;
	typedef agg::conv_contour<agg::conv_curve<font_manager_type::path_adaptor_type> > contours;

	DECLARE_CLASS(Renderer2D, Object);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	bool			findFont(const Fusion::String& name, const Fusion::String& style, Fusion::String& filename, int32_t& index);
	bool			loadFont(const Fusion::String& filename, int32_t index, float size);
	void			renderText(Window* window, const Fusion::Value& spans, const Fusion::Color4f& color, const Fusion::Matrix& matrix, curves& curve,
								PlatformImage* image, Fusion::Vec2f& pos);

	font_manager_type&			getFontManager()		{ return myFontManager; }
	
protected:
	
private:
    font_engine_type	myFontEngine;
    font_manager_type	myFontManager;
};


