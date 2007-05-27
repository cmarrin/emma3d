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
#include "agg_span_interpolator_linear.h"
#include "agg_span_gradient.h"
#include "agg_span_allocator.h"
#include "agg_path_storage.h"
#include "agg_conv_curve.h"
#include "agg_conv_stroke.h"

template<class VertexSource> class conv_count
{
public:
	conv_count(VertexSource& vs) : m_source(&vs), m_count(0) {}

	void count(unsigned n) { m_count = n; }
	unsigned count() const { return m_count; }

	void rewind(unsigned path_id) { m_source->rewind(path_id); }
	unsigned vertex(double* x, double* y) 
	{ 
		++m_count; 
		return m_source->vertex(x, y); 
	}

private:
	VertexSource* m_source;
	unsigned m_count;
};

typedef agg::conv_curve<agg::path_storage>	curved;
typedef conv_count<curved>					curved_count;
typedef agg::conv_stroke<curved_count>      curved_stroked;
typedef agg::conv_transform<curved_stroked> curved_stroked_trans;
typedef agg::conv_transform<curved_count>   curved_trans;
typedef agg::conv_contour<curved_trans>     curved_trans_contour;

struct color_function_profile_rgba8
{
    color_function_profile_rgba8() {}

    static unsigned size() { return 256; }
    const agg::rgba8& operator [] (unsigned v) const
    { 
        return m_colors[v]; 
    }

    agg::rgba8 m_colors[256];
};

struct color_function_profile_gray8
{
    color_function_profile_gray8() {}

    static unsigned size() { return 256; }
    const agg::int8u& operator [] (unsigned v) const
    { 
        return m_colors[v]; 
    }

    agg::int8u m_colors[256];
};

class gradient_polymorphic_wrapper_base
{
public:
    virtual int calculate(int x, int y, int) const = 0;
};

template<class GradientF> 
class gradient_polymorphic_wrapper : public gradient_polymorphic_wrapper_base
{
public:
    gradient_polymorphic_wrapper() : m_adaptor(m_gradient) {}

    virtual int calculate(int x, int y, int d) const
    {
        return m_gradient.calculate(x, y, d);
    }
    GradientF m_gradient;
    agg::gradient_reflect_adaptor<GradientF> m_adaptor;
};

class PlatformImage
{
	public:
		enum PixelFormat { PF_BGRA32, PF_GRAY };
		
		//PlatformImage();
		PlatformImage(int32_t width, int32_t height, PixelFormat pixfmt);

		virtual ~PlatformImage();
		
		static PlatformImage*	create(const Fusion::String& src);
		static PlatformImage*	create(const uint8_t* buf, size_t size);
		static PlatformImage*	create(int32_t width, int32_t height, PixelFormat pixfmt);
		
		virtual void			setTexture(Window* window, uint32_t texUnit);
		virtual void			unsetTexture(Window* window, uint32_t texUnit);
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
		
		PixelFormat				getPixelFormat() const	{ return myPixelFormat; }
	
		bool					isPowerOf2() const				{ return myIsPowerOf2; }
		float					getMaxTexCoordS() const			{ return isNormalizedTexCoords() ? 1.0f : (float) myWidth; }
		float					getMaxTexCoordT() const			{ return isNormalizedTexCoords() ? 1.0f : (float) myHeight; }
		virtual bool			isNormalizedTexCoords() const	{ return false; }
		
		// scanline rendering support
		void					clear(int32_t minX, int32_t minY, int32_t maxX, int32_t maxY, const Fusion::Color4f& color);
		void					initializeClipBox();
		void					resetRasterizer(agg::filling_rule_e filling_rule)	{ myRasterizer.reset(); myRasterizer.filling_rule(filling_rule); }
		void					addPath(curved_trans& curve)						{ myRasterizer.add_path(curve); }
		void					addPath(curved_trans_contour& curve)				{ myRasterizer.add_path(curve); }
		void					addPath(curved_stroked_trans& curve)				{ myRasterizer.add_path(curve); }
		void					render();
		
		// setting the color clears the gradient and vice versa
		void					setGradient(const Fusion::Value& gradient, 
											bool isRadial, const agg::trans_affine& mat);
		void					setColor(const agg::rgba8& color)
		{
			myIsGradient = false;
			myColor = color;
		}
		
	protected:
		PixelFormat				myPixelFormat;
		uint32_t				myStride;
		
		bool					_ispot(size_t s)
		{
			int n = 0;
			while (s != 0) {
				if (s & 1)
					n++;
				if (n > 1)
					return false;
				s >>= 1;
			}
			return n == 1;
		}
		
	private:
		typedef agg::span_interpolator_linear<> interpolator_type;
		typedef agg::span_gradient<agg::rgba8, 
									interpolator_type,
									gradient_polymorphic_wrapper_base,
									color_function_profile_rgba8> gradient_span_gen_rgba8;
		typedef agg::span_gradient<agg::gray8, 
									interpolator_type,
									gradient_polymorphic_wrapper_base,
									color_function_profile_gray8> gradient_span_gen_gray8;
		typedef agg::span_allocator<gradient_span_gen_rgba8::color_type> gradient_span_alloc_rgba8;
		typedef agg::span_allocator<gradient_span_gen_gray8::color_type> gradient_span_alloc_gray8;

		agg::rendering_buffer				myBuffer;
		agg::pixfmt_bgra32					myPixelFormatBGRA32;
		agg::pixfmt_gray8					myPixelFormatGray8;
		Renderer2D::renderer_base_bgra32	myRendererBaseBGRA32;
		Renderer2D::renderer_base_gray8		myRendererBaseGray8;
		Renderer2D::scanline_type			myScanline;
		agg::rasterizer_scanline_aa<>		myRasterizer;
		interpolator_type					myInterpolatorType;
		gradient_span_alloc_rgba8			mySpanAllocRGBA8;
		gradient_span_alloc_gray8			mySpanAllocGray8;
		
		gradient_polymorphic_wrapper<agg::gradient_radial>	myRadialGradient;
		gradient_polymorphic_wrapper<agg::gradient_x>		myAxialGradient;
		
		gradient_span_gen_rgba8				mySpanGenRGBA8Radial;
		gradient_span_gen_rgba8				mySpanGenRGBA8Axial;
		gradient_span_gen_gray8				mySpanGenGray8Radial;
		gradient_span_gen_gray8				mySpanGenGray8Axial;
		
		GLuint					myTextureName;
		size_t					myWidth, myHeight;
		void*					myData;
		bool					myIsDataTemp;
		bool					myIsPowerOf2;
		
		bool					myIsRadialGradient;
		bool					myIsGradient;
		agg::rgba8				myColor;
		agg::trans_affine		myGradientMatrix;
		
		color_function_profile_rgba8				myRGBAGradient;
		color_function_profile_gray8				myGrayGradient;
};

