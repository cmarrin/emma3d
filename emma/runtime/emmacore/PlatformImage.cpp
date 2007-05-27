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

#include "PlatformImage.h"
#include "FusionEngine.h"
#include "Interpolator.h"
#include "Window.h"

using namespace Fusion;

/*
PlatformImage::PlatformImage() :	myTextureName(0), myWidth(0), myHeight(0), myData(NULL)
							,myPixelFormat(PF_BGRA32), myStride(0)
							,myIsDataTemp(false), myIsPowerOf2(false)
							,myPixelFormatBGRA32(myBuffer)
							,myPixelFormatGray8(myBuffer)
							,myRendererBaseBGRA32(myPixelFormatBGRA32)
							,myRendererBaseGray8(myPixelFormatGray8)
							,mySpanGenRGBA8Radial(myInterpolatorType, myRadialGradient, myRGBAGradient, 0, 256)
							,mySpanGenGray8Radial(myInterpolatorType, myRadialGradient, myGrayGradient, 0, 256)
							,mySpanGenRGBA8Axial(myInterpolatorType, myAxialGradient, myRGBAGradient, 0, 256)
							,mySpanGenGray8Axial(myInterpolatorType, myAxialGradient, myGrayGradient, 0, 256)
{ }
*/
PlatformImage::PlatformImage(int32_t width, int32_t height, PixelFormat pixfmt) :	
							 myTextureName(0), myWidth(width), myHeight(height), myData(NULL)
							,myPixelFormat(pixfmt), myStride(0)
							,myIsDataTemp(false), myIsPowerOf2(false)
							,myPixelFormatBGRA32(myBuffer)
							,myPixelFormatGray8(myBuffer)
							,myRendererBaseBGRA32(myPixelFormatBGRA32)
							,myRendererBaseGray8(myPixelFormatGray8)
							,mySpanGenRGBA8Radial(myInterpolatorType, myRadialGradient, myRGBAGradient, 0, 256)
							,mySpanGenGray8Radial(myInterpolatorType, myRadialGradient, myGrayGradient, 0, 256)
							,mySpanGenRGBA8Axial(myInterpolatorType, myAxialGradient, myRGBAGradient, 0, 256)
							,mySpanGenGray8Axial(myInterpolatorType, myAxialGradient, myGrayGradient, 0, 256)
{
	if (width == 0 || height == 0) {
		// no image size yet, it will get set later
		return;
	}
	
	int32_t rowlen = 1;
	switch(pixfmt) {
		case PF_BGRA32:		rowlen = width << 2; break;
		case PF_GRAY:		rowlen = width; break;
	}
	
	setData(malloc(rowlen*height), false);
	getAGGRenderBuffer().attach((agg::int8u*) getData(), getWidth(), getHeight(), rowlen);
	myPixelFormatBGRA32.attach(getAGGRenderBuffer());
	myPixelFormatGray8.attach(getAGGRenderBuffer());
	myRendererBaseBGRA32.attach(myPixelFormatBGRA32);
	myRendererBaseGray8.attach(myPixelFormatGray8);
}

PlatformImage::~PlatformImage()
{
	GLuint tn = getTextureName();
	if (tn != 0)
		glDeleteTextures(1, &tn);
}

void
PlatformImage::setTexture(Window* window, uint32_t texUnit)
{
	GLint tex = isPowerOf2() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB;
	
	if (getTextureName() == 0) {
		GLuint tn;
		glGenTextures(1, &tn);
		setTextureName(tn);
		glBindTexture(tex, tn);
		glTexParameterf(tex, GL_TEXTURE_WRAP_S, GL_CLAMP);
		glTexParameterf(tex, GL_TEXTURE_WRAP_T, GL_CLAMP);
		glTexParameterf(tex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameterf(tex, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glPixelStorei(GL_UNPACK_ROW_LENGTH, (myStride > 0) ? myStride : getWidth());
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glTexImage2D(tex, 0, GL_RGBA8, getWidth(), getHeight(), 0, GL_BGRA_EXT, GL_UNSIGNED_INT_8_8_8_8_REV, getData());
		glBindTexture(tex, 0);
		freeDataIfNeeded();
	}

	window->setActiveTexture(GL_TEXTURE0_ARB+texUnit);
	
	glDisable(!isPowerOf2() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB);
		
	if (getTextureName() == 0)
		glDisable(tex);
	else {
		glEnable(tex);
		glBindTexture(tex, getTextureName());
		
		//glTexEnvf (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE_ARB);
		//glTexEnvf (GL_TEXTURE_ENV, GL_COMBINE_RGB_ARB, (texUnit == 0) ? GL_REPLACE : GL_DECAL);
		
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
		
		glDisable(GL_TEXTURE_GEN_S);
		glDisable(GL_TEXTURE_GEN_T);
	}
	
	window->setActiveTexture(GL_TEXTURE0_ARB);
}

void
PlatformImage::unsetTexture(Window* window, uint32_t texUnit)
{
	window->setActiveTexture(GL_TEXTURE0_ARB+texUnit);
	
	GLint tex = isPowerOf2() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB;
	
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_TEXTURE_RECTANGLE_ARB);
	glBindTexture(tex, 0);
	window->setActiveTexture(GL_TEXTURE0_ARB);
}

void
PlatformImage::copyTexture(PlatformImage* img, int32_t x, int32_t y, int32_t w, int32_t h)
{
	if (!img->getData())
		return;
		
	freeDataIfNeeded();
	setWidth(w);
	setHeight(h);
		
	GLuint tn = getTextureName();
	if (tn != 0)
		glDeleteTextures(1, &tn);
		
	char* data = (char*) img->getData();
	data += (y*img->getWidth() + x) * 4;
	
	GLint tex = isPowerOf2() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB;
		
	glPixelStorei(GL_UNPACK_ROW_LENGTH, img->getWidth());
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glGenTextures(1, &tn);
	setTextureName(tn);
	glBindTexture(tex, tn);
	glTexParameterf(tex, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameterf(tex, GL_TEXTURE_WRAP_T, GL_CLAMP);
	glTexParameterf(tex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(tex, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	glTexImage2D(tex, 0, GL_RGBA8, w, h, 0, GL_BGRA_EXT, GL_UNSIGNED_INT_8_8_8_8_REV, data);
	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glDisable(GL_TEXTURE_GEN_S);
	glDisable(GL_TEXTURE_GEN_T);
}

void
PlatformImage::clear(int32_t minX, int32_t minY, int32_t maxX, int32_t maxY, const Fusion::Color4f& color)
{
	agg::rgba8 c((uint32_t) (color[0]*255), 
				(uint32_t) (color[1]*255),
				(uint32_t) (color[2]*255), 
				(uint32_t) (color[3]*255));
	myRendererBaseBGRA32.copy_bar(minX, minY, maxX, maxY, c);
}

void
PlatformImage::initializeClipBox()
{
	agg::rect_i cb;
	switch(getPixelFormat()) {
		case PF_BGRA32:
		default:
			cb = myRendererBaseBGRA32.clip_box();
		case PF_GRAY:
			cb = myRendererBaseGray8.clip_box();
	}
	
	myRasterizer.clip_box(cb.x1, cb.y1, cb.x2, cb.y2);
}

void
PlatformImage::render()
{
	if (myIsGradient) {
		if (getPixelFormat() == PF_GRAY) {
			if (myIsRadialGradient)
				agg::render_scanlines_aa(myRasterizer, myScanline, myRendererBaseGray8, mySpanAllocGray8, mySpanGenGray8Radial);
			else
				agg::render_scanlines_aa(myRasterizer, myScanline, myRendererBaseGray8, mySpanAllocGray8, mySpanGenGray8Axial);
		}
		else {
			if (myIsRadialGradient)
				agg::render_scanlines_aa(myRasterizer, myScanline, myRendererBaseBGRA32, mySpanAllocRGBA8, mySpanGenRGBA8Radial);
			else
				agg::render_scanlines_aa(myRasterizer, myScanline, myRendererBaseBGRA32, mySpanAllocRGBA8, mySpanGenRGBA8Axial);
		}
	}
	else {
		if (getPixelFormat() == PF_GRAY)
			agg::render_scanlines_aa_solid(myRasterizer, myScanline, myRendererBaseGray8, myColor);
		else
			agg::render_scanlines_aa_solid(myRasterizer, myScanline, myRendererBaseBGRA32, myColor);
	}
}

void
PlatformImage::setGradient(const Value& gradient, bool isRadial, const agg::trans_affine& mat)
{
	// setup a gradient fill
	myIsGradient = true;
	myIsRadialGradient = isRadial;
	myGradientMatrix = mat;
	myInterpolatorType.transformer(mat);
	
	Interpolator* interp = dynamic_cast<Interpolator*>(gradient.callProperty("getGradient", gradient).getObject());
	
	switch(getPixelFormat()) {
		case PF_BGRA32:
		default:
		{
			Fusion::Color4f c;
			Fusion::Value val(c);
	
			for (int i = 0; i < 256; ++i) {
				interp->evaluate(i ? ((float) i/256.0f) : 0.0f, val);
				val.getValue(c);
				myRGBAGradient.m_colors[i] = agg::rgba(c[0], c[1], c[2], c[3]);
			}
			mySpanGenRGBA8Radial.color_function(myRGBAGradient);
			mySpanGenRGBA8Axial.color_function(myRGBAGradient);
		}
		case PF_GRAY:
		{
			Fusion::Color4f c;
			Fusion::Value val(c);
	
			for (int i = 0; i < 256; ++i) {
				interp->evaluate(i ? ((float) i/256.0f) : 0.0f, val);
				val.getValue(c);
				float h,s,v,a;
				c.getHSVAValue(h, s, v, a);
				myGrayGradient.m_colors[i] = (agg::int8u) (v*255);
			}
			mySpanGenGray8Radial.color_function(myGrayGradient);
			mySpanGenGray8Axial.color_function(myGrayGradient);
		}
	}
}
