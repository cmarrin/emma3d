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
#include "Path.h"
#include "Window.h"
#include "Interpolator.h"
#include "PlatformImage.h"
#include "Platform.h"
#include "FusionEngine.h"
#include "agg_conv_curve.h"
#include "agg_conv_stroke.h"
#include "agg_bounding_rect.h"
#include "agg_span_interpolator_linear.h"
#include "agg_span_gradient.h"
#include "agg_span_allocator.h"

// This value defines the length of the cubic spline line segment needed
// to approximate a circle. Assuming a radius of 1, the cubic spline
// value of (1,0), (1,0.55228475), (0.55228475,1), (0,1) will produce
// a circular arc in the first quadrant.
#define CIRCLE_MAGIC	0.55228475

typedef agg::rgba8 color_type;

// support for gradient fills
struct color_function_profile
{
    color_function_profile() {}
    color_function_profile(const color_type* colors) :
        m_colors(colors) {}

    static unsigned size() { return 256; }
    const color_type& operator [] (unsigned v) const
    { 
        return m_colors[v]; 
    }

    const color_type* m_colors;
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

// path tokenizer, from AGG
class path_tokenizer
{
 public:
	path_tokenizer()
        : m_path(0), m_last_command(0), m_last_number(0.0)
    {
        init_char_mask(m_commands_mask,   s_commands);
        init_char_mask(m_numeric_mask,    s_numeric);
        init_char_mask(m_separators_mask, s_separators);
    }
	

	void set_path_str(const char* str)
	{
        m_path = str;
        m_last_command = 0;
        m_last_number = 0.0;
    }

	bool next()
    {
        if(m_path == 0) return false;

        // Skip all white spaces and other garbage
        while(*m_path && !is_command(*m_path) && !is_numeric(*m_path)) 
        {
            if(!is_separator(*m_path))
            {
                char buf[100];
                sprintf(buf, "path_tokenizer::next : Invalid Character %c", *m_path);
            }
            m_path++;
        }

        if(*m_path == 0) return false;

        if(is_command(*m_path))
        {
            // Check if the command is a numeric sign character
            if(*m_path == '-' || *m_path == '+')
            {
                return parse_number();
            }
            m_last_command = *m_path++;
            while(*m_path && is_separator(*m_path)) m_path++;
            if(*m_path == 0) return true;
        }
        return parse_number();
    }	

	double next(char cmd)
    {
        if(!next()) return 0;
        if(last_command() != cmd)
        {
            char buf[100];
            sprintf(buf, "parse_path: Command %c: bad or missing parameters", cmd);
        }
        return last_number();
    }
	

	char   last_command() const { return m_last_command; }
	double last_number() const { return m_last_number; }


private:
	static void init_char_mask(char* mask, const char* char_set)
    {
        memset(mask, 0, 256/8);
        while(*char_set) 
        {
            unsigned c = unsigned(*char_set++) & 0xFF;
            mask[c >> 3] |= 1 << (c & 7);
        }
    }	

	bool contains(const char* mask, unsigned c) const
	{
		return (mask[(c >> 3) & (256/8-1)] & (1 << (c & 7))) != 0;
	}

	bool is_command(unsigned c) const
	{
		return contains(m_commands_mask, c);
	}

	bool is_numeric(unsigned c) const
	{
		return contains(m_numeric_mask, c);
	}

	bool is_separator(unsigned c) const
	{
		return contains(m_separators_mask, c);
	}

	bool parse_number()
    {
        char buf[256]; // Should be enough for any number
        char* buf_ptr = buf;

        // Copy all sign characters
        while(buf_ptr < buf+255 && *m_path == '-' || *m_path == '+')
        {
            *buf_ptr++ = *m_path++;
        }

        // Copy all numeric characters
        while(buf_ptr < buf+255 && is_numeric(*m_path))
        {
            *buf_ptr++ = *m_path++;
        }
        *buf_ptr = 0;
        m_last_number = atof(buf);
        return true;
    }
	

	char m_separators_mask[256/8];
	char m_commands_mask[256/8];
	char m_numeric_mask[256/8];

	const char* m_path;
	double m_last_number;
	char   m_last_command;

	static const char s_commands[];
	static const char s_numeric[];
	static const char s_separators[];
};

const char path_tokenizer::s_commands[]   = "+-MmZzLlHhVvCcSsQqTtAaFfPp";
const char path_tokenizer::s_numeric[]    = ".Ee0123456789";
const char path_tokenizer::s_separators[] = " ,\t\n\r";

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

Fusion::ResultType
Path::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Path::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Path::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	return Fusion::OK;
}

Path::Path() :	myFillColor(agg::rgba(0,0,0)), myStrokeColor(agg::rgba(0,0,0)), 
				myFillFlag(true), myStrokeFlag(false), myEvenOddFlag(false), 
				myLineJoin(agg::miter_join), myLineCap(agg::butt_cap), 
				myMiterLimit(4.0), myStrokeWidth(1.0),
				myImage(NULL), myIsDirty(true),
				myFillSet(false), myFillOpacitySet(false), myStrokeSet(false), myStrokeOpacitySet(false), 
				myEvenOddSet(false), myLineJoinSet(false), myLineCapSet(false), 
				myMiterLimitSet(false), myStrokeWidthSet(false), myAffineTransformSet(false),
				myNeedsFlip(true)

{
	myImage = PlatformImage::create(0,0,PlatformImage::PF_BGRA32);
}

Path::~Path()
{
	if (myImage)
		delete myImage;
}

bool
Path::setAttr(const char* name, const Fusion::Value& val)
{
	if (strcmp(name, "stroke-miterlimit") == 0) {
		myMiterLimit = val.getNumber();
		myMiterLimitSet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "stroke-linejoin") == 0) {
		Fusion::String s = val.getString();
		if (s == "round")
			myLineJoin = agg::round_join;
		else if (s == "bevel")
			myLineJoin = agg::bevel_join;
		else
			myLineJoin = agg::miter_join;
		myLineJoinSet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "stroke-width") == 0) {
		myStrokeWidth = val.getNumber();
		myStrokeWidthSet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "fill-rule") == 0) {
		Fusion::String s = val.getString();
		myEvenOddFlag = (s == "evenodd") ? true : false;
		myIsDirty = true;
	}
	else if (strcmp(name, "stroke-linecap") == 0) {
		Fusion::String s = val.getString();
		if (s == "round")
			myLineCap = agg::round_cap;
		else if (s == "square")
			myLineCap = agg::square_cap;
		else
			myLineCap = agg::butt_cap;
		myLineCapSet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "stroke-opacity") == 0) {
		myStrokeColor.opacity(val.getNumber());
		myStrokeOpacitySet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "stroke") == 0) {
		Fusion::Color4f color;
		if (val.getValue(color)) {
			myStrokeColor = agg::rgba8((uint32_t) (color[0]*255), (uint32_t) (color[1]*255), 
										(uint32_t) (color[2]*255), (uint32_t) (color[3]*255));
			myStrokeFlag = true;
		}
		else
			myStrokeFlag = false;
		
		myStrokeSet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "fill-opacity") == 0) {
		myFillColor.opacity(val.getNumber());
		myFillOpacitySet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "fill") == 0) {
		myFillFlag = false;
		myFillRef = getColorRef(val.getString());
		if (myFillRef.isEmpty()) {
			Fusion::Color4f color;
			if (val.getValue(color)) {
				myFillColor = agg::rgba8((uint32_t) (color[0]*255), (uint32_t) (color[1]*255), 
											(uint32_t) (color[2]*255), (uint32_t) (color[3]*255));
				myFillFlag = true;
			}
		}
		else myFillFlag = true;
			
		myFillSet = true;
		myIsDirty = true;
	}
	else if (strcmp(name, "transform") == 0) {
		// ?????
		myAffineTransformSet = true;
		myIsDirty = true;
	}
	else
		return false;
	
	return true;
}

int
Path::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			parsePath(args[-1].getString());
			myIsDirty = true;
			myNeedsFlip = true;
		}
		else
			setAttr(args[-2].getString(), args[-1]);
	}

	return RenderableNode::setIndex(l);
}

typedef agg::conv_curve<agg::path_storage>	curved;
typedef conv_count<curved>					curved_count;

typedef agg::conv_stroke<curved_count>      curved_stroked;
typedef agg::conv_transform<curved_stroked> curved_stroked_trans;

typedef agg::conv_transform<curved_count>   curved_trans;
typedef agg::conv_contour<curved_trans>     curved_trans_contour;

typedef agg::span_interpolator_linear<> interpolator_type;
typedef agg::span_gradient<color_type, 
						   interpolator_type,
						   gradient_polymorphic_wrapper_base,
						   color_function_profile> gradient_span_gen;
typedef agg::span_allocator<gradient_span_gen::color_type> gradient_span_alloc;
	
void
Path::renderPath(Window* window, const Fusion::Matrix& matrix)
{
	// do the inheritance
	Fusion::Value val;
	
	if (!myFillSet && inheritProperty("fill", val))
		setAttr("fill", val);
	else if (!myFillOpacitySet && inheritProperty("fill-opacity", val))
		setAttr("fill-opacity", val);
	else if (myStrokeSet && inheritProperty("stroke", val))
		setAttr("stroke", val);
	else if (myStrokeOpacitySet && inheritProperty("stroke-opacity", val))
		setAttr("stroke-opacity", val);
	else if (myEvenOddSet && inheritProperty("fill-rule", val))
		setAttr("fill-rule", val);
	else if (myLineJoinSet && inheritProperty("line-join", val))
		setAttr("line-join", val);
	else if (myLineCapSet && inheritProperty("line-cap", val))
		setAttr("line-cap", val);
	else if (myMiterLimitSet && inheritProperty("miter-limit", val))
		setAttr("miter-limit", val);
	else if (myStrokeWidthSet && inheritProperty("stroke-width", val))
		setAttr("stroke-width", val);
	else if (myAffineTransformSet && inheritProperty("transform", val))
		setAttr("transform", val);

	agg::pixfmt_bgra32 pixf(window->getRenderBuffer2D()->getAGGRenderBuffer());
	Renderer2D::renderer_base_bgra32 rb(pixf);
	Renderer2D::renderer_solid_bgra32 ren(rb);

	Renderer2D::scanline_type sl;
	agg::rasterizer_scanline_aa<> ras;

	PlatformImage* img = window->getRenderBuffer2D();
	//float width = (float) img->getWidth();
	//float height = (float) img->getHeight();
	
	// TODO: CFM - take matrix into consideration
	//Fusion::Vec2f pos;
	//matrix.multVecMatrix(pos, pos);
	//window->getCameraMatrix().multVecMatrix(pos, pos);
	//double x = (pos[0]+1) * (width/2);
	//double y = (pos[1]+1) * (height/2);
	
	double minX, minY;
	double maxX, maxY;
	agg::conv_transform<agg::path_storage> trans(myPath, myAffineTransform);
	rb.copy_bar(minX, minY, maxX, maxY, agg::rgba(0, 0, 0, 0));
	
	// bounding_rect needs to get an index from an array. So we send in a dummy one
	unsigned dummy[1] = { 0 };
	agg::bounding_rect(trans, dummy, 0, 1, &minX, &minY, &maxX, &maxY);
	
	// add the stroke width plus some fudge to make sure we get the whole thing
	minX -= myStrokeWidth;
	minY -= myStrokeWidth;
	maxX += myStrokeWidth;
	maxY += myStrokeWidth;

	agg::trans_affine mtx;
	//mtx.translate(myStrokeWidth,-myStrokeWidth);

    //mtx *= agg::trans_affine_translation((minX + maxX) * -0.5, (minY + maxY) * -0.5);
    //mtx *= agg::trans_affine_scaling(m_scale.value());
    //mtx *= agg::trans_affine_rotation(agg::deg2rad(m_rotate.value()));
    //mtx *= agg::trans_affine_translation((m_min_x + m_max_x) * 0.5 + m_x, (m_min_y + m_max_y) * 0.5 + m_y + 30);

	
	const agg::rect_i& cb = rb.clip_box();
	double opacity = 1.0;

	curved					m_curved(myPath);
	curved_count			m_curved_count(m_curved);
	curved_stroked			m_curved_stroked(m_curved_count);
	curved_stroked_trans	m_curved_stroked_trans(m_curved_stroked, mtx);
	curved_trans			m_curved_trans(m_curved_count, mtx);
	curved_trans_contour	m_curved_trans_contour(m_curved_trans);
	m_curved_trans_contour.auto_detect_orientation(false);
	
	m_curved_count.count(0);

	mtx *= myAffineTransform;
	
	double scl = mtx.scale();
	
	//m_curved.approximation_method(curve_inc);
	m_curved.approximation_scale(scl);
	m_curved.angle_tolerance(0.0);
	
	// gradient related
	color_type* color_profile = NULL;
	gradient_polymorphic_wrapper_base* gr_ptr = NULL;
	agg::trans_affine gradientMat;
	
	if (myFillFlag && !myFillRef.isEmpty()) {
		// setup a gradient fill
		Fusion::Value gradient = _find(myFillRef, NULL);
		Interpolator* interp = dynamic_cast<Interpolator*>(gradient.callProperty("getGradient", gradient).getObject());
		color_profile = new color_type[256];
		Fusion::Color4f c;
		Fusion::Value val(c);
		
		for (int i = 0; i < 256; ++i) {
			interp->evaluate(i ? ((float) i/256.0f) : 0.0f, val);
			val.getValue(c);
			color_profile[i] = color_type(agg::rgba(c[0], c[1], c[2], c[3]));
		}
		
		gradient_polymorphic_wrapper<agg::gradient_radial>       gr_circle;
		gradient_polymorphic_wrapper<agg::gradient_x>            gr_x;
		
		Fusion::String gradientType = gradient.callProperty("getGradientType", gradient).getString();
		if (gradientType == "RADIAL") {
			gr_ptr = new gradient_polymorphic_wrapper<agg::gradient_radial>();

			// radial gradient
			double gradientScale = 512/(maxY-minY-myStrokeWidth*2);
			gradientMat *= agg::trans_affine_translation(-((maxX-minX-myStrokeWidth*2)/2+minX+myStrokeWidth), 
														-(maxY-(maxY-minY-myStrokeWidth*2)/2-myStrokeWidth));
			gradientMat *= agg::trans_affine_scaling(gradientScale, gradientScale);
		}
		else {
			gr_ptr = new gradient_polymorphic_wrapper<agg::gradient_x>();
			
			// TODO: CFM - for now we assume linear gradient is in y
			// linear gradient in Y
			double gradientScale = 256/(maxY-minY-myStrokeWidth*2);
			gradientMat *= agg::trans_affine_rotation(agg::deg2rad(90));
			gradientMat *= agg::trans_affine_translation((maxY-myStrokeWidth), 0);
			gradientMat *= agg::trans_affine_scaling(gradientScale, gradientScale);
		}
	}
			
	ras.clip_box(cb.x1, cb.y1, cb.x2, cb.y2);
	
	// more gradient values
	gradient_span_alloc    span_alloc;
	color_function_profile colors(color_profile);
	interpolator_type      inter(gradientMat);
	gradient_span_gen      span_gen(inter, *gr_ptr, colors, 0, 256);

	agg::rgba8 color;

	if(myFillFlag)
	{
		ras.reset();
		ras.filling_rule(myEvenOddFlag ? agg::fill_even_odd : agg::fill_non_zero);
		if(fabs(m_curved_trans_contour.width()) < 0.0001)
		{
			ras.add_path(m_curved_trans, 0);
		}
		else
		{
			m_curved_trans_contour.miter_limit(myMiterLimit);
			ras.add_path(m_curved_trans_contour, 0);
		}

		color = myFillColor;
		color.opacity(color.opacity() * opacity);
		ren.color(color);

		if (myFillFlag && !myFillRef.isEmpty())
			agg::render_scanlines_aa(ras, sl, rb, span_alloc, span_gen);
		else
			agg::render_scanlines(ras, sl, ren);
	}

	if(myStrokeFlag)
	{
		m_curved_stroked.width(myStrokeWidth);
		//m_curved_stroked.line_join((attr.line_join == miter_join) ? miter_join_round : attr.line_join);
		m_curved_stroked.line_join(myLineJoin);
		m_curved_stroked.line_cap(myLineCap);
		m_curved_stroked.miter_limit(myMiterLimit);
		m_curved_stroked.inner_join(agg::inner_round);
		m_curved_stroked.approximation_scale(scl);

		// If the *visual* line width is considerable we 
		// turn on processing of curve cusps.
		//---------------------
		if(myStrokeWidth * scl > 1.0)
		{
			m_curved.angle_tolerance(0.2);
		}
		ras.reset();
		ras.filling_rule(agg::fill_non_zero);
		ras.add_path(m_curved_stroked_trans, 0);
		color = myStrokeColor;
		color.opacity(color.opacity() * opacity);
		ren.color(color);
		agg::render_scanlines(ras, sl, ren);
	}

	myOrigin[0] = (float) minX;
	myOrigin[1] = (float) minY;
	
	myImage->copyTexture(img, (int32_t) (minX+0.5), (int32_t) (minY+0.5), (int32_t) (maxX-minX+0.5), (int32_t) (maxY-minY+0.5));
}

void
Path::render(Window* window)
{
	if (myIsDirty || isTransformDirty()) {
		// we need to rerender
		Fusion::Matrix matrix;
		if (hasMatrix())
			matrix = getMatrix();

		// flip y if needed
		if (myNeedsFlip) {
			double height = (double) window->getRenderBuffer2D()->getHeight();
			myPath.flip_y(0, height-1);
			myNeedsFlip = false;
		}
		
		renderPath(window, matrix);
		
		myIsDirty = false;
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
	
	glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	
	glBegin(GL_QUADS);
	glTexCoord2f(0,0);
	glVertex3f(myOrigin[0], myOrigin[1], 0);
	glTexCoord2f(myImage->getMaxTexCoordS(),0);
	glVertex3f(myOrigin[0]+width, myOrigin[1], 0); 
	glTexCoord2f(myImage->getMaxTexCoordS(),myImage->getMaxTexCoordT());
	glVertex3f(myOrigin[0]+width, myOrigin[1]+height, 0); 
	glTexCoord2f(0,myImage->getMaxTexCoordT());
	glVertex3f(myOrigin[0], myOrigin[1]+height, 0); 
	glEnd();
	
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}

void
Path::parsePath(const Fusion::String& s)
{
	clearPath();
	path_tokenizer tok;
	tok.set_path_str(s.getString());
	
	while(tok.next())
	{
		double arg[10];
		char cmd = tok.last_command();
		unsigned i;
		switch(cmd)
		{
			case 'M': case 'm':
				arg[0] = tok.last_number();
				arg[1] = tok.next(cmd);
				move_to(arg[0], arg[1], cmd == 'm');
				break;

			case 'L': case 'l':
				arg[0] = tok.last_number();
				arg[1] = tok.next(cmd);
				line_to(arg[0], arg[1], cmd == 'l');
				break;

			case 'V': case 'v':
				vline_to(tok.last_number(), cmd == 'v');
				break;

			case 'H': case 'h':
				hline_to(tok.last_number(), cmd == 'h');
				break;
			
			case 'Q': case 'q':
				arg[0] = tok.last_number();
				for(i = 1; i < 4; i++)
				{
					arg[i] = tok.next(cmd);
				}
				curve3(arg[0], arg[1], arg[2], arg[3], cmd == 'q');
				break;

			case 'T': case 't':
				arg[0] = tok.last_number();
				arg[1] = tok.next(cmd);
				curve3(arg[0], arg[1], cmd == 't');
				break;

			case 'C': case 'c':
				arg[0] = tok.last_number();
				for(i = 1; i < 6; i++)
				{
					arg[i] = tok.next(cmd);
				}
				curve4(arg[0], arg[1], arg[2], arg[3], arg[4], arg[5], cmd == 'c');
				break;

			case 'S': case 's':
				arg[0] = tok.last_number();
				for(i = 1; i < 4; i++)
				{
					arg[i] = tok.next(cmd);
				}
				curve4(arg[0], arg[1], arg[2], arg[3], cmd == 's');
				break;

			case 'A': case 'a':
				// parse_path: Command A: NOT IMPLEMENTED YET
				assert(0);

			case 'Z': case 'z':
				close_subpath();
				break;

			default:
			{
				char buf[100];
				sprintf(buf, "parse_path: Invalid Command %c", cmd);
				break;
			}
		}
	}
}

void
Path::move_to(double x, double y, bool rel)          // M, m
{
	if(rel) myPath.rel_to_abs(&x, &y);
	myPath.move_to(x, y);
}

void
Path::line_to(double x,  double y, bool rel)         // L, l
{
	if(rel) myPath.rel_to_abs(&x, &y);
	myPath.line_to(x, y);
}

void
Path::hline_to(double x, bool rel)                   // H, h
{
	double x2 = 0.0;
	double y2 = 0.0;
	if(myPath.total_vertices())
	{
		myPath.vertex(myPath.total_vertices() - 1, &x2, &y2);
		if(rel) x += x2;
		myPath.line_to(x, y2);
	}
}

void
Path::vline_to(double y, bool rel)                   // V, v
{
	double x2 = 0.0;
	double y2 = 0.0;
	if(myPath.total_vertices())
	{
		myPath.vertex(myPath.total_vertices() - 1, &x2, &y2);
		if(rel) y += y2;
		myPath.line_to(x2, y);
	}
}

void
Path::curve3(double x1, double y1,                   // Q, q
						   double x,  double y, bool rel)
{
	if(rel) 
	{
		myPath.rel_to_abs(&x1, &y1);
		myPath.rel_to_abs(&x,  &y);
	}
	myPath.curve3(x1, y1, x, y);
}

void
Path::curve3(double x, double y, bool rel)           // T, t
{
	if(rel) 
	{
		myPath.curve3_rel(x, y);
	} else 
	{
		myPath.curve3(x, y);
	}
}

void
Path::curve4(double x1, double y1,                   // C, c
						   double x2, double y2, 
						   double x,  double y, bool rel)
{
	if(rel) 
	{
		myPath.rel_to_abs(&x1, &y1);
		myPath.rel_to_abs(&x2, &y2);
		myPath.rel_to_abs(&x,  &y);
	}
	myPath.curve4(x1, y1, x2, y2, x, y);
}

void
Path::curve4(double x2, double y2,                   // S, s
						   double x,  double y, bool rel)
{
	//throw exception("curve4(x2, y2, x, y) : NOT IMPLEMENTED YET");
	if(rel) 
	{
		myPath.curve4_rel(x2, y2, x, y);
	} else 
	{
		myPath.curve4(x2, y2, x, y);
	}
}

void
Path::close_subpath()
{
	myPath.end_poly(agg::path_flags_close);
}

void
Path::clearPath()
{
	myPath.remove_all();
}

Fusion::String
Path::getColorRef(const Fusion::String& s) const
{
	// TODO: CFM - for now only handle 'url(#<ref>)' syntax
	if (s.getSubString(0, 4) != "url(#")
		return "";
	return s.getSubString(5, -2);
}

Fusion::ResultType SVGRect::initializeClass()	{ return Fusion::OK; }
Fusion::ResultType SVGRect::finalizeClass()		{ return Fusion::OK; }

int
SVGRect::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			getEngine()->log(Fusion::L_ERROR,"emcore ", "'d' attribute not allowed in Rect");
			return 0;
		}
		else if (args.isEqual("x", -2))			{ myX = args[-1].getNumber();			myPathChanged = true; }
		else if (args.isEqual("y", -2))			{ myY = args[-1].getNumber();			myPathChanged = true; }
		else if (args.isEqual("rx", -2))		{ myRx = args[-1].getNumber();			myPathChanged = true; }
		else if (args.isEqual("ry", -2))		{ myRy = args[-1].getNumber();			myPathChanged = true; }
		else if (args.isEqual("width", -2))		{ myWidth = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("height", -2))	{ myHeight = args[-1].getNumber();		myPathChanged = true; }
	}

	return Path::setIndex(l);
}

void
Path::arcq1(double cx, double cy , double rx, double ry)
{
	double rxmagic = rx*CIRCLE_MAGIC;
	double rymagic = ry*CIRCLE_MAGIC;
	curve4(cx+rx, cy+rymagic, cx+rxmagic, cy+ry, cx, cy+ry, false);
}

void
Path::arcq2(double cx, double cy , double rx, double ry)
{
	double rxmagic = rx*CIRCLE_MAGIC;
	double rymagic = ry*CIRCLE_MAGIC;
	curve4(cx-rxmagic, cy+ry, cx-rx, cy+rymagic, cx-rx, cy, false);
}

void
Path::arcq3(double cx, double cy , double rx, double ry)
{
	double rxmagic = rx*CIRCLE_MAGIC;
	double rymagic = ry*CIRCLE_MAGIC;
	curve4(cx-rx, cy-rymagic, cx-rxmagic, cy-ry, cx, cy-ry, false);
}

void
Path::arcq4(double cx, double cy , double rx, double ry)
{
	double rxmagic = rx*CIRCLE_MAGIC;
	double rymagic = ry*CIRCLE_MAGIC;
	curve4(cx+rxmagic, cy-ry, cx+rx, cy-rymagic, cx+rx, cy, false);
}

void
SVGRect::render(Window* window)
{
	if (myPathChanged) {
		myPathChanged = false;
		clearPath();
		
        if(myWidth > 0.0 && myHeight > 0.0) {
			double x1 = myX, y1 = myY;
			double x2 = myX + myWidth, y2 = myY + myHeight;
			if (myRx > 0 || myRy > 0) {
				if (myRx <= 0)
					myRx = myRy;
				else if (myRy <= 0)
					myRy = myRx;
					
				move_to(x1, y1+myRy);
				arcq3(x1+myRx, y1+myRy, myRx, myRy);
				line_to(x2-myRx, y1);
				arcq4(x2-myRx, y1+myRy, myRx, myRy);
				line_to(x2, y2-myRy);
				arcq1(x2-myRx, y2-myRy, myRx, myRy);
				line_to(x1+myRx, y2);
				arcq2(x1+myRx, y2-myRy, myRx, myRy);
				close_subpath();
			}
			else {
				move_to(x1, y1);
				line_to(x2, y1);
				line_to(x2, y2);
				line_to(x1, y2);
				close_subpath();
			}
        }
	}
	
	Path::render(window);
}

Fusion::ResultType SVGCircle::initializeClass()	{ return Fusion::OK; }
Fusion::ResultType SVGCircle::finalizeClass()		{ return Fusion::OK; }

int
SVGCircle::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			getEngine()->log(Fusion::L_ERROR,"emcore ", "'d' attribute not allowed in Circle");
			return 0;
		}
		else if (args.isEqual("cx", -2))	{ myCx = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("cy", -2))	{ myCy = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("r", -2))		{ myR = args[-1].getNumber();		myPathChanged = true; }
	}

	return Path::setIndex(l);
}	

void
SVGCircle::render(Window* window)
{
	if (myPathChanged) {
		myPathChanged = false;
		clearPath();
		
        if(myR > 0.0) {
            move_to(myCx+myR, myCy);
			arcq1(myCx, myCy, myR, myR);
			arcq2(myCx, myCy, myR, myR);
			arcq3(myCx, myCy, myR, myR);
			arcq4(myCx, myCy, myR, myR);
        }
	}
	
	Path::render(window);
}

Fusion::ResultType SVGEllipse::initializeClass()	{ return Fusion::OK; }
Fusion::ResultType SVGEllipse::finalizeClass()		{ return Fusion::OK; }

int
SVGEllipse::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			getEngine()->log(Fusion::L_ERROR,"emcore ", "'d' attribute not allowed in Ellipse");
			return 0;
		}
		else if (args.isEqual("cx", -2))	{ myCx = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("cy", -2))	{ myCy = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("rx", -2))	{ myRx = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("ry", -2))	{ myRy = args[-1].getNumber();		myPathChanged = true; }
	}

	return Path::setIndex(l);
}	

void
SVGEllipse::render(Window* window)
{
	if (myPathChanged) {
		myPathChanged = false;
		clearPath();
		
        if(myRx > 0.0 && myRy > 0) {
            move_to(myCx+myRx, myCy);
			arcq1(myCx, myCy, myRx, myRy);
			arcq2(myCx, myCy, myRx, myRy);
			arcq3(myCx, myCy, myRx, myRy);
			arcq4(myCx, myCy, myRx, myRy);
        }
	}
	
	Path::render(window);
}

Fusion::ResultType SVGLine::initializeClass()	{ return Fusion::OK; }
Fusion::ResultType SVGLine::finalizeClass()		{ return Fusion::OK; }

int
SVGLine::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			getEngine()->log(Fusion::L_ERROR,"emcore ", "'d' attribute not allowed in Line");
			return 0;
		}
		else if (args.isEqual("x1", -2))	{ myX1 = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("y1", -2))	{ myY1 = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("x2", -2))	{ myX2 = args[-1].getNumber();		myPathChanged = true; }
		else if (args.isEqual("y2", -2))	{ myY2 = args[-1].getNumber();		myPathChanged = true; }
	}

	return Path::setIndex(l);
}	

void
SVGLine::render(Window* window)
{
	if (myPathChanged) {
		myPathChanged = false;
		clearPath();
		
        if(myX1 != myX2 || myY1 != myY2) {
            move_to(myX1, myY1);
            line_to(myX2, myY2);
            close_subpath();
        }
	}
	
	Path::render(window);
}

Fusion::ResultType SVGPolyline::initializeClass()	{ return Fusion::OK; }
Fusion::ResultType SVGPolyline::finalizeClass()		{ return Fusion::OK; }

int
SVGPolyline::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			getEngine()->log(Fusion::L_ERROR,"emcore ", "'d' attribute not allowed in Polyline");
			return 0;
		}
		else if (args.isEqual("points", -2)) {
			clearPath();
			Fusion::Value points = args[-1].parse();
			uint32_t n = points.getNum();
			if ((n & 1) != 0)
				n--;
				
			for (uint32_t i = 1; i <= n; i+=2) {
				double x = points.getProperty(i).getNumber();
				double y = points.getProperty(i+1).getNumber();
				if (i == 1)
					move_to(x, y);
				else
					line_to(x, y);
			}
		}
	}

	return Path::setIndex(l);
}	

Fusion::ResultType SVGPolygon::initializeClass()	{ return Fusion::OK; }
Fusion::ResultType SVGPolygon::finalizeClass()		{ return Fusion::OK; }

int
SVGPolygon::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("d", -2)) {
			getEngine()->log(Fusion::L_ERROR,"emcore ", "'d' attribute not allowed in Polygon");
			return 0;
		}
		else if (args.isEqual("points", -2)) {
			clearPath();
			Fusion::Value points = args[-1].parse();
			uint32_t n = points.getNum();
			if ((n & 1) != 0)
				n--;
				
			for (uint32_t i = 1; i < n; i+=2) {
				double x = points.getProperty(i).getNumber();
				double y = points.getProperty(i+1).getNumber();
				if (i == 1)
					move_to(x, y);
				else
					line_to(x, y);
			}
			
			close_subpath();
		}
	}

	return Path::setIndex(l);
}	
