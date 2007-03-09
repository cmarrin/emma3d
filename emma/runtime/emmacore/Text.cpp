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
#include "Text.h"
#include "Window.h"
#include "PlatformImage.h"
#include "Platform.h"
#include "FusionEngine.h"
#include "FusionArray.h"

Fusion::ResultType
TSpan::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
TSpan::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Text::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Text::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Text::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	return Fusion::OK;
}

Text::~Text()
{
}

int
Text::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("fontFamily", -2))
			myIsDirty = true;
		else if (args.isEqual("fontSize", -2))
			myIsDirty = true;
	}

	return RenderableNode::setIndex(l);
}

void
Text::addChild(const Fusion::Value& val)
{
	if (val.isString()) {
		TSpan* ts = dynamic_cast<TSpan*>(TSpan::create(0));
		ts->setString(val.getString());
		addSpan(ts);
	}
	else if (val.isObject() && TSpan::getClassObject()->isPrototypeOf(val.getObject()))
		addSpan(dynamic_cast<TSpan*>(val.getObject()));
	else
		RenderableNode::addChild(val);
}

bool
Text::loadFont(const Fusion::String& name, const Fusion::String& style)
{
	Fusion::String filename = Platform::getPathFromFontName(name);
	
	// determine the face
	for (uint32_t i = 0; ; ) {
		if(!myFontEngine.load_font(filename.getString(), i, agg::glyph_ren_outline))
			return false;
		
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
			
		if (++i >= myFontEngine.num_faces()) {
			// can't find the font, just use whatever is loaded
			//getEngine()->log(Fusion::L_WARNING, "emcore", 
			//							"could not find font style '%s', using '%s'", 
			//							style.getString(), myFontEngine.face_style_name());
			return true;
		}
	}
}

void
Text::renderText(Window* window)
{
	agg::pixfmt_bgra32 pixf(window->getRenderBuffer2D()->getAGGRenderBuffer());
	renderer_base rb(pixf);
	renderer_solid r(rb);
	rb.clear(agg::rgba(0, 0, 0, 0));

	scanline_type sl;
	agg::rasterizer_scanline_aa<> ras;

	Fusion::String fontname = getProperty("fontFamily").getString();
	if (fontname.isEmpty())
		fontname = "Times Roman";
		
	Fusion::String fontstyle = getProperty("fontStyle").getString();
	if (fontstyle.isEmpty())
		fontstyle = "Regular";
		
	float fontsize = (float) getProperty("fontSize").getNumber();
	if (fontsize < 1)
		fontsize = 12;

	if (!loadFont(fontname, fontstyle)) {
		getEngine()->log(Fusion::L_ERROR, "emcore", "could not find font '%s'", fontname.getString());
		return;
	}
	
	PlatformImage* img = window->getRenderBuffer2D();
	float width = (float) img->getWidth();
	float height = (float) img->getHeight();
	
	Fusion::Vec2f pos;
	
	if (hasMatrix())
		getMatrix().multVecMatrix(pos, pos);

	window->getCameraMatrix().multVecMatrix(pos, pos);

	double x = (pos[0]+1) * (width/2);
	double y = (pos[1]+1) * (height/2);
	myXPos = x;
	myYPos = y;
	
	double minX = 1e8, minY = 1e8;
	double maxX = -1e8, maxY = -1e8;

	myFontEngine.hinting(true);
	myFontEngine.height(fontsize);

	// Render each span
	Fusion::Value spans = getSpans();
	uint32_t n = spans.getNum();
	
	for (uint32_t i = 0; i < n; ++i) {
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
				myFontManager.init_embedded_adaptors(glyph, x, y);

				if(glyph->data_type == agg::glyph_data_outline)
				{
					ras.reset();
					ras.add_path(myCurves);
					r.color(agg::rgba8(255, 255, 255, 255));
					agg::render_scanlines(ras, sl, r);
				}
				else if(glyph->data_type == agg::glyph_data_gray8)
				{
					r.color(agg::rgba8(255, 255, 255, 255));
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
	
	myXOffset = minX - myXPos;
	myYOffset = minY - myYPos;
	
	if (myImage != NULL)
		delete myImage;
	myImage = PlatformImage::create((int32_t) (maxX-minX+0.5), (int32_t) (maxY-minY+0.5), PlatformImage::PF_BGRA32);
	myImage->copyTexture(img, (int32_t) (minX+0.5), (int32_t) (minY+0.5), (int32_t) (maxX-minX+0.5), (int32_t) (maxY-minY+0.5));
}

void
Text::render(Window* window)
{
	if (myIsDirty || isTransformDirty()) {
		myIsDirty = false;
		renderText(window);
	}
	
	if (myImage == NULL)
		return;
		
	myImage->setTexture();
	
	float width = (float) myImage->getWidth() - 1;
	float height = (float) myImage->getHeight() - 1;
	
	// setup for a pixel perfect viewing matrix
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(0, window->getRenderBuffer2D()->getWidth()-1, 0, window->getRenderBuffer2D()->getHeight()-1, -1, 1);
	glMatrixMode(GL_MODELVIEW);
	
	float x = (float) (int32_t) (myXPos+myXOffset+0.5);
	float y = (float) (int32_t) (myYPos+myYOffset+0.5);
	
	glBlendFunc(GL_SRC_ALPHA,GL_ONE);
	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	
	glBegin(GL_QUADS);
	glTexCoord2f(0,0);
	glVertex3f(x, y, 0);
	glTexCoord2f(width,0);
	glVertex3f(x+width, y, 0); 
	glTexCoord2f(width,height);
	glVertex3f(x+width, y+height, 0); 
	glTexCoord2f(0,height);
	glVertex3f(x, y+height, 0); 
	glEnd();
	
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}

void
Text::addSpan(TSpan* span)
{
	Fusion::Value spans = getSpans();
	if (!spans.isObject()) {
		spans = Fusion::Array::create(0);
		setProperty("__spans", spans);
	}
	
	spans.callProperty("append", spans, span);
}

Fusion::Value
Text::getSpans()
{
	return getProperty("__spans");
}


