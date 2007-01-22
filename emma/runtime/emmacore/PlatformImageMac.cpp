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

using namespace Fusion;

PlatformImage*
PlatformImage::create(const String& src)
{
	return new PlatformImageMac(src);
}

PlatformImageMac::PlatformImageMac(const String& src) : myTextureName(0), myData(NULL)
{
	DataStreamMac ds;
	ds.open(src, "r");
	CGDataProviderRef dataProvider = ds.createDataProvider();
	
	CGImageSourceRef imageSourceRef = CGImageSourceCreateWithDataProvider(dataProvider, nil);
	CGImageRef imageRef = CGImageSourceCreateImageAtIndex (imageSourceRef, 0, nil);
	myWidth = CGImageGetWidth(imageRef);
	myHeight = CGImageGetHeight(imageRef);
	CGRect rect = {{0, 0}, {myWidth, myHeight}};
	
	if (myData != NULL)
		free(myData);
	myData = calloc(myWidth * 4, myHeight);
	
	CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
	CGContextRef bitmapContext = CGBitmapContextCreate (myData, myWidth, myHeight, 8, myWidth*4, space, kCGImageAlphaPremultipliedFirst);
	CGContextDrawImage(bitmapContext, rect, imageRef);
	CGContextRelease(bitmapContext);
}

void
PlatformImageMac::setTexture()
{
	if (myTextureName == 0) {
		if (myData != NULL) {
			glPixelStorei(GL_UNPACK_ROW_LENGTH, myWidth);
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
			glGenTextures(1, &myTextureName);
			glBindTexture(GL_TEXTURE_2D, myTextureName);
			glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
			glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
			glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, myWidth, myHeight,
								0, GL_BGRA_EXT, GL_UNSIGNED_INT_8_8_8_8_REV, myData);
			glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
			glDisable(GL_TEXTURE_GEN_S);
			glDisable(GL_TEXTURE_GEN_T);
			free(myData);
			myData = NULL;
		}
	}

	if (myTextureName == 0)
		glDisable(GL_TEXTURE_2D);
	else
		glEnable(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_RECTANGLE_ARB, myTextureName);
}

