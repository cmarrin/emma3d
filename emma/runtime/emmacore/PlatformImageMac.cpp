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
	return new PlatformImage(width, height, pixfmt);
}

PlatformImageMac::PlatformImageMac(const String& src) : PlatformImage(0,0,PF_BGRA32)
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
	CGContextRef bitmapContext = CGBitmapContextCreate (getData(), getWidth(), getHeight(), 8, getWidth()*4, space, 
												kCGBitmapByteOrder32Little|kCGImageAlphaPremultipliedFirst);
	CGContextDrawImage(bitmapContext, rect, imageRef);
	CGContextRelease(bitmapContext);
}

PlatformImageMac::PlatformImageMac(const uint8_t* buf, size_t size) : PlatformImage(0,0,PF_BGRA32)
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
