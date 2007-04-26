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

#include "emmacore.h"
#include "Renderer2D.h"
#include "Window.h"
#include "PlatformImage.h"
#include "Platform.h"
#include "FusionEngine.h"
#include "FusionArray.h"
#include "TSpan.h"

Fusion::ResultType
Renderer2D::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Renderer2D::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Renderer2D::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	return Fusion::OK;
}

Renderer2D::~Renderer2D()
{
}

bool
Renderer2D::findFont(const Fusion::String& name, const Fusion::String& style, Fusion::String& filename, int32_t& index)
{
	Fusion::Vector<Fusion::String> paths;
	Platform::getPathsFromFontName(name, paths);
	
	for (uint32_t i = 0; i < paths.getNum(); ++i) {
		// determine the face
		filename = paths[i];

		for (index = 0; ; ) {
			if(!myFontEngine.load_font(paths[i].getString(), index, agg::glyph_ren_outline))
				break;
			
			// check the current font, first check the built-ins
			if (style == "Regular" && myFontEngine.face_style() == agg::font_engine_freetype_base::Regular)
				return true;
			if (style == "Bold" && myFontEngine.face_style() == agg::font_engine_freetype_base::Bold)
				return true;
			if (style == "Italic" && myFontEngine.face_style() == agg::font_engine_freetype_base::Italic)
				return true;
			if (style == "BoldItalic" && myFontEngine.face_style() == agg::font_engine_freetype_base::BoldItalic)
				return true;
				
			// now see if the name matches
			// TODO: CFM - later we should be more flexible about name matching
			if (style == myFontEngine.face_style_name())
				return true;
				
			if (++index >= (int32_t) myFontEngine.num_faces())
				break;
		}
	}
	
	return false;
}

bool
Renderer2D::loadFont(const Fusion::String& filename, int32_t index, float size)
{
	if (index < 0)
		return false;
		
	if(!myFontEngine.load_font(filename.getString(), index, agg::glyph_ren_outline))
		return false;

	myFontEngine.hinting(true);
	myFontEngine.height(size);
	return true;
}

void
Renderer2D::renderText(Window* window, const Fusion::Value& spans, const Fusion::Color4f& color, const Fusion::Matrix& matrix, 
						curves& curve, PlatformImage* image, Fusion::Vec2f& orig)
{
	agg::pixfmt_bgra32 pixf(window->getRenderBuffer2D()->getAGGRenderBuffer());
	renderer_base_bgra32 rb(pixf);
	renderer_solid_bgra32 r(rb);

	scanline_type sl;
	agg::rasterizer_scanline_aa<> ras;

	PlatformImage* img = window->getRenderBuffer2D();
	float width = (float) img->getWidth();
	float height = (float) img->getHeight();
	
	Fusion::Vec2f pos;
	
	matrix.multVecMatrix(pos, pos);

	window->getCameraMatrix().multVecMatrix(pos, pos);

	double x = (pos[0]+1) * (width/2);
	double y = (pos[1]+1) * (height/2);
	
	double minX = 1e8, minY = 1e8;
	double maxX = -1e8, maxY = -1e8;

	// Render each span
	r.color(agg::rgba8((uint32_t) (color[0]*255), (uint32_t) (color[1]*255), 
						(uint32_t) (color[2]*255), (uint32_t) (color[3]*255)));
	uint32_t n = spans.getNum();
	
	// first pass, collect the size
	uint32_t i;
	for (i = 0; i < n; ++i) {
		TSpan* span = dynamic_cast<TSpan*>(spans.getProperty(i).getObject());
		if (span == NULL)
			continue;
			
		const char* p = span->getString().getString();
		
		while(*p)
		{
			const agg::glyph_cache* glyph = myFontManager.glyph(*p);
			if(glyph)
			{
				// set the bounds
				double glyphMinX = glyph->bounds.x1+x;
				double glyphMinY = glyph->bounds.y1+y;
				double glyphMaxX = glyph->bounds.x2+x;
				double glyphMaxY = glyph->bounds.y2+y;
				
				if (glyphMinX < minX)	minX = glyphMinX;
				if (glyphMinY < minY)	minY = glyphMinY;
				if (glyphMaxX > maxX)	maxX = glyphMaxX;
				if (glyphMaxY > maxY)	maxY = glyphMaxY;
				
				myFontManager.add_kerning(&x, &y);

				// increment pen position
				x += glyph->advance_x;
				y += glyph->advance_y;
			}
			++p;
		}
	}
	
	// second pass, render
	rb.copy_bar((int32_t) minX, (int32_t) minY, (int32_t) maxX, (int32_t) maxY, agg::rgba(0, 0, 0, 0));
	
	x = (pos[0]+1) * (width/2);
	y = (pos[1]+1) * (height/2);
	
	for (i = 0; i < n; ++i) {
		TSpan* span = dynamic_cast<TSpan*>(spans.getProperty(i).getObject());
		if (span == NULL)
			continue;
			
		const char* p = span->getString().getString();
		
		while(*p)
		{
			const agg::glyph_cache* glyph = myFontManager.glyph(*p);
			if(glyph)
			{
				myFontManager.add_kerning(&x, &y);
				myFontManager.init_embedded_adaptors(glyph, x, y);

				if(glyph->data_type == agg::glyph_data_outline)
				{
					ras.reset();
					ras.add_path(curve);
					agg::render_scanlines(ras, sl, r);
				}
				else if(glyph->data_type == agg::glyph_data_gray8)
				{
					agg::render_scanlines(myFontManager.gray8_adaptor(), 
                                              myFontManager.gray8_scanline(), r);
				}

				// increment pen position
				x += glyph->advance_x;
				y += glyph->advance_y;
			}
			++p;
		}
	}
	
	orig[0] = (float) minX;
	orig[1] = (float) minY;
	
	image->copyTexture(img, (int32_t) (minX+0.5), (int32_t) (minY+0.5), (int32_t) (maxX-minX+0.5), (int32_t) (maxY-minY+0.5));
}
