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

#include "AGL/agl.h"
#include "PlatformImageMac.h"
#include "DataStreamMac.h"
#include "FusionEngine.h"

using namespace Fusion;

PlatformImage*
PlatformImage::create(const String& src)
{
	return new PlatformImageMac(src);
}

PlatformImage*
PlatformImage::create(const uint8_t* buf, size_t size)
{
	return new PlatformImageMac(buf, size);
}

PlatformImage*
PlatformImage::create(int32_t width, int32_t height, PixelFormat pixfmt)
{
	return new PlatformImageMac(width, height, pixfmt);
}

PlatformImageMac::PlatformImageMac(const String& src)
{
	// create an image from an image file
	DataStreamMac ds;
	ds.open(src, "r");
	CGDataProviderRef dataProvider = ds.createDataProvider();
	
	CGImageSourceRef imageSourceRef = CGImageSourceCreateWithDataProvider(dataProvider, nil);
	
	if (ds.getErrorCode() != OK) {
		Engine::getEngine()->log(L_ERROR, "emcore", "error opening '%s': %s", 
								src.getString(), DataStream::getErrorString(ds.getErrorCode()).getString());
		return;
	}
	
	CGImageRef imageRef = CGImageSourceCreateImageAtIndex (imageSourceRef, 0, nil);
	setWidth(CGImageGetWidth(imageRef));
	setHeight(CGImageGetHeight(imageRef));
	CGRect rect = {{0, 0}, {getWidth(), getHeight()}};
	
	setData(calloc(getWidth() * 4, getHeight()), true);
	
	CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
	CGContextRef bitmapContext = CGBitmapContextCreate (getData(), getWidth(), getHeight(), 8, getWidth()*4, space, kCGImageAlphaPremultipliedLast);
	CGContextDrawImage(bitmapContext, rect, imageRef);
	CGContextRelease(bitmapContext);
}

PlatformImageMac::PlatformImageMac(const uint8_t* buf, size_t size)
{
	// create an image from a datastream
	DataStreamMac ds;
	ds.openBuffer(buf, size);
	CGDataProviderRef dataProvider = ds.createDataProvider();
	
	CGImageSourceRef imageSourceRef = CGImageSourceCreateWithDataProvider(dataProvider, nil);
	
	if (ds.getErrorCode() != OK) {
		Engine::getEngine()->log(L_ERROR, "emcore", "error opening image buffer");
		return;
	}
	
	CGImageRef imageRef = CGImageSourceCreateImageAtIndex (imageSourceRef, 0, nil);
	setWidth(CGImageGetWidth(imageRef));
	setHeight(CGImageGetHeight(imageRef));
	CGRect rect = {{0, 0}, {getWidth(), getHeight()}};
	
	setData(calloc(getWidth() * 4, getHeight()), true);
	
	CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
	CGContextRef bitmapContext = CGBitmapContextCreate (getData(), getWidth(), getHeight(), 8, getWidth()*4, space, kCGImageAlphaPremultipliedLast);
	CGContextDrawImage(bitmapContext, rect, imageRef);
	CGContextRelease(bitmapContext);
}

PlatformImageMac::PlatformImageMac(int32_t width, int32_t height, PixelFormat pixfmt)
{
	myPixelFormat = pixfmt;
	setWidth(width);
	setHeight(height);
	if (width == 0 || height == 0) {
		// no image size yet, it will get set later
		return;
	}
	
	int32_t rowlen = 1;
	switch(pixfmt) {
		case PF_BGRA32:		rowlen = width << 2; break;
	}
	
	setData(malloc(rowlen*height), false);
	getAGGRenderBuffer().attach((agg::int8u*) getData(), getWidth(), getHeight(), rowlen);
}

PlatformImageMac::~PlatformImageMac()
{
	GLuint tn = getTextureName();
	if (tn != 0)
		glDeleteTextures(1, &tn);
}

void
PlatformImageMac::setTexture()
{
	// This is a temporary hack.
	GLint tex = isDataTemp() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB;
	glDisable(!isDataTemp() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB);
		
	if (getTextureName() == 0) {
		glPixelStorei(GL_UNPACK_ROW_LENGTH, getWidth());
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		GLuint tn;
		glGenTextures(1, &tn);
		setTextureName(tn);
		glBindTexture(tex, tn);
		glTexParameterf(tex, GL_TEXTURE_WRAP_S, GL_CLAMP);
		glTexParameterf(tex, GL_TEXTURE_WRAP_T, GL_CLAMP);
		glTexParameterf(tex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameterf(tex, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

		glTexImage2D(tex, 0, GL_RGBA8, getWidth(), getHeight(), 0, GL_RGBA, GL_UNSIGNED_INT_8_8_8_8_REV, getData());
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
		glDisable(GL_TEXTURE_GEN_S);
		glDisable(GL_TEXTURE_GEN_T);
		freeDataIfNeeded();
	}

	if (getTextureName() == 0)
		glDisable(tex);
	else
		glEnable(tex);

	glBindTexture(tex, getTextureName());
}

void
PlatformImageMac::copyTexture(PlatformImage* img, int32_t x, int32_t y, int32_t w, int32_t h)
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
	
	// This is a temporary hack.
	GLint tex = isDataTemp() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB;
		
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


