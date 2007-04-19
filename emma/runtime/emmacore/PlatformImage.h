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

#include "emmacore.h"
#include "FusionString.h"
#include "Renderer2D.h"
#include "agg_rendering_buffer.h"

class PlatformImage
{
	public:
		enum PixelFormat { PF_BGRA32, PF_GRAY };
		
		PlatformImage() :	myTextureName(0), myWidth(0), myHeight(0), myData(NULL)
							,myPixelFormat(PF_BGRA32), myStride(0)
							,myIsDataTemp(false), myIsPowerOf2(false)
							,myPixelFormatBGRA32(myBuffer)
							,myPixelFormatGray8(myBuffer)
							,myRendererBaseBGRA32(myPixelFormatBGRA32)
							,myRendererBaseGray8(myPixelFormatGray8)
		{ }
		PlatformImage(int32_t width, int32_t height, PixelFormat pixfmt);

		virtual ~PlatformImage();
		
		static PlatformImage*	create(const Fusion::String& src);
		static PlatformImage*	create(const uint8_t* buf, size_t size);
		static PlatformImage*	create(int32_t width, int32_t height, PixelFormat pixfmt);
		
		virtual void			setTexture();
		virtual void			copyTexture(PlatformImage* img, int32_t x, int32_t y, int32_t w, int32_t h);
		
		void					setWidth(size_t w)		{ myWidth = w; myIsPowerOf2 = _ispot(myWidth) && _ispot(myHeight); }
		size_t					getWidth() const		{ return myWidth; }
		void					setHeight(size_t h)		{ myHeight = h; myIsPowerOf2 = _ispot(myWidth) && _ispot(myHeight); }
		size_t					getHeight() const		{ return myHeight; }
		
		void					setTextureName(GLuint t){ myTextureName = t; }
		GLuint					getTextureName() const	{ return myTextureName; }
		
		void					setData(void* d, bool istemp)
		{
			if (myData)
				free(myData);
			myData = d;
			myIsDataTemp = istemp;
		}
		void*					getData()				{ return myData; }
		bool					isDataTemp() const		{ return myIsDataTemp; }
		
		void					freeDataIfNeeded()
		{
			if (myIsDataTemp) {
				free(myData);
				myData = NULL;
			}
		}
		
		agg::rendering_buffer&						getAGGRenderBuffer()			{ return myBuffer; }
		Renderer2D::renderer_base_bgra32&			getAGGRendererBaseBGRA32()		{ return myRendererBaseBGRA32; }
		Renderer2D::renderer_base_gray8&			getAGGRendererBaseGray8()		{ return myRendererBaseGray8; }
		
		PixelFormat				getPixelFormat() const	{ return myPixelFormat; }
	
		bool					isPowerOf2() const				{ return myIsPowerOf2; }
		float					getMaxTexCoordS() const			{ return isNormalizedTexCoords() ? 1.0f : (float) myWidth; }
		float					getMaxTexCoordT() const			{ return isNormalizedTexCoords() ? 1.0f : (float) myHeight; }
		virtual bool			isNormalizedTexCoords() const	{ return false; }
		
	protected:
		PixelFormat				myPixelFormat;
		uint32_t				myStride;
		
		bool					_ispot(size_t s)
		{
			int n = 0;
			while (s != 0) {
				if (s & 1)
					n++;
				s >>= 1;
			}
			return n == 1;
		}
		
	private:
		agg::rendering_buffer				myBuffer;
		agg::pixfmt_bgra32					myPixelFormatBGRA32;
		agg::pixfmt_gray8					myPixelFormatGray8;
		Renderer2D::renderer_base_bgra32	myRendererBaseBGRA32;
		Renderer2D::renderer_base_gray8		myRendererBaseGray8;
		
		GLuint					myTextureName;
		size_t					myWidth, myHeight;
		void*					myData;
		bool					myIsDataTemp;
		bool					myIsPowerOf2;
};

