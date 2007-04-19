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

#include "DataStreamWin32.h"
#include "PlatformImageWin32.h"
#include "emmacore.h"

using namespace Fusion;

PlatformImage*
PlatformImage::create(const String& src)
{
	return new PlatformImageWin32(src);
}

PlatformImage*
PlatformImage::create(const uint8_t* buf, size_t size)
{
	return new PlatformImageWin32(buf, size);
}

PlatformImage*
PlatformImage::create(int32_t width, int32_t height, PixelFormat pixfmt)
{
	return new PlatformImage(width, height, pixfmt);
}

PlatformImageWin32::PlatformImageWin32(const String& src) : myStride(0)
{
	// For Win32:
	//	- init GDI+
	//	- create Bitmap object using IStream (DataStreamWin32?)
	//	- Save the bitmap until rendering time
	//
	// At rendering time:
	//	- Do LockBits to get a BitmapData object
	//	- Setup GL texture
	//	- do glTexImage2D with pointer in BitmapData
	//	- UnlockBits and delete Bitmap
	static ULONG_PTR gGDIPlusPtr = NULL;
	if (gGDIPlusPtr == NULL) {
		Gdiplus::GdiplusStartupInput input;
		Gdiplus::GdiplusStartup(&gGDIPlusPtr, &input, NULL);
	}

	// create bitmap object
	DataStreamWin32 ds;
	ds.open(src, "rb");
    IStream* stream = ds.createIStream();
	Gdiplus::Bitmap* bitmap = Gdiplus::Bitmap::FromStream(stream);
	setWidth((size_t) bitmap->GetWidth());
	setHeight((size_t) bitmap->GetHeight());
    stream->Release();

	Gdiplus::BitmapData bitmapData;
	Gdiplus::Rect rect(0, 0, getWidth(), getWidth());
	Gdiplus::Status status = bitmap->LockBits(&rect, Gdiplus::ImageLockModeRead, 
												PixelFormat32bppARGB, &bitmapData);

	myStride = bitmapData.Stride / 4;
	setData(calloc(myStride*4, getHeight()), true);
	memcpy(getData(), bitmapData.Scan0, myStride * 4 * getHeight());
	bitmap->UnlockBits(&bitmapData);
	delete bitmap;
}

PlatformImageWin32::PlatformImageWin32(const uint8_t* buf, size_t size) : myStride(0)
{
	// For Win32:
	//	- init GDI+
	//	- create Bitmap object using IStream (DataStreamWin32?)
	//	- Save the bitmap until rendering time
	//
	// At rendering time:
	//	- Do LockBits to get a BitmapData object
	//	- Setup GL texture
	//	- do glTexImage2D with pointer in BitmapData
	//	- UnlockBits and delete Bitmap
	static ULONG_PTR gGDIPlusPtr = NULL;
	if (gGDIPlusPtr == NULL) {
		Gdiplus::GdiplusStartupInput input;
		Gdiplus::GdiplusStartup(&gGDIPlusPtr, &input, NULL);
	}

	// create bitmap object
	DataStreamWin32 ds;
	ds.openBuffer(buf, size);
    IStream* stream = ds.createIStream();
	Gdiplus::Bitmap* bitmap = Gdiplus::Bitmap::FromStream(stream);
	setWidth((size_t) bitmap->GetWidth());
	setHeight((size_t) bitmap->GetHeight());
    stream->Release();

	Gdiplus::BitmapData bitmapData;
	Gdiplus::Rect rect(0, 0, getWidth(), getWidth());
	Gdiplus::Status status = bitmap->LockBits(&rect, Gdiplus::ImageLockModeRead, 
												PixelFormat32bppARGB, &bitmapData);

	myStride = bitmapData.Stride / 4;
	setData(calloc(myStride*4, getHeight()), true);
	memcpy(getData(), bitmapData.Scan0, myStride * 4 * getHeight());
	bitmap->UnlockBits(&bitmapData);
	delete bitmap;
}

PlatformImageWin32::~PlatformImageWin32()
{
	GLuint tn = getTextureName();
	if (tn != 0)
		glDeleteTextures(1, &tn);
}

void
PlatformImageWin32::setTexture()
{
	GLint tex = isPowerOf2() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB;
	glDisable(!isPowerOf2() ? GL_TEXTURE_2D : GL_TEXTURE_RECTANGLE_ARB);
		
	if (getTextureName() == 0) {
		GLuint tn;
		glGenTextures(1, &tn);
		setTextureName(tn);
		glBindTexture(tex, tn);
		glTexParameterf(tex, GL_TEXTURE_WRAP_S, GL_CLAMP);
		glTexParameterf(tex, GL_TEXTURE_WRAP_T, GL_CLAMP);
		glTexParameterf(tex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameterf(tex, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glPixelStorei(GL_UNPACK_ROW_LENGTH, myStride);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glTexImage2D(tex, 0, GL_RGBA8, getWidth(), getHeight(), 0, GL_BGRA_EXT, 
						GL_UNSIGNED_INT_8_8_8_8_REV, getData());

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
PlatformImageWin32::copyTexture(PlatformImage* img, int32_t x, int32_t y, int32_t w, int32_t h)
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


