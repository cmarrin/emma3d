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

#include "Renderer2D.h"
#include "RenderableNode.h"
#include "agg_path_storage.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Path
//
//  SVG path object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Path is a SVG path object.
#endif //CDK

#ifdef SDK
/// Path is a SVG path object.
/// @remarks Base class <i>RenderableNode</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class Path : public RenderableNode
{
protected:
	Path();
	virtual ~Path();

public:
	enum CapStyle	{ CS_BUTT, CS_ROUND, CS_SQUARE };
	enum JoinStyle	{ JS_MITER, JS_ROUND, JS_BEVEL };
	enum PathType	{ PT_PATH, PT_RECT, PT_CIRCLE, PT_ELLIPSE, PT_LINE, PT_POLYLINE, PT_POLYGON };
	
	DECLARE_CLASS(Path, RenderableNode);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	virtual int		setIndex(lua_State* l);
	
	virtual void	render(Window* window);
	
protected:
	void			parsePath(const Fusion::String& s);
	void			renderPath(Window* window, const Fusion::Matrix& matrix);
	
	void			setPathType(PathType t)		{ myPathType = t; }

	// The following functions are essentially a "reflection" of
	// the respective SVG path commands.
	void move_to(double x, double y, bool rel=false);   // M, m
	void line_to(double x,  double y, bool rel=false);  // L, l
	void hline_to(double x, bool rel=false);            // H, h
	void vline_to(double y, bool rel=false);            // V, v
	void curve3(double x1, double y1,                   // Q, q
				double x,  double y, bool rel=false);
	void curve3(double x, double y, bool rel=false);    // T, t
	void curve4(double x1, double y1,                   // C, c
				double x2, double y2, 
				double x,  double y, bool rel=false);
	void curve4(double x2, double y2,                   // S, s
				double x,  double y, bool rel=false);
	void close_subpath();                               // Z, z
	
	void clearPath();
	
	void arcq1(double cx, double cy , double rx, double ry);
	void arcq2(double cx, double cy , double rx, double ry);
	void arcq3(double cx, double cy , double rx, double ry);
	void arcq4(double cx, double cy , double rx, double ry);
	
	Fusion::String			getColorRef(const Fusion::String& s) const;

private:
	bool					setAttr(const char* name, const Fusion::Value& val);
	
	PlatformImage*			myImage;
	Fusion::Vec2f			myOrigin;
	bool					myIsDirty;

	agg::path_storage		myPath;

	agg::rgba8				myFillColor;
	Fusion::String			myFillRef;
	agg::rgba8				myStrokeColor;
	bool					myFillFlag;
	bool					myStrokeFlag;
	bool					myEvenOddFlag;
	agg::line_join_e		myLineJoin;
	agg::line_cap_e			myLineCap;
	double					myMiterLimit;
	double					myStrokeWidth;
	agg::trans_affine		myAffineTransform;
	
	bool					myFillSet : 1;
	bool					myStrokeSet : 1;
	bool					myFillOpacitySet : 1;
	bool					myStrokeOpacitySet : 1;
	bool					myEvenOddSet : 1;
	bool					myLineJoinSet : 1;
	bool					myLineCapSet : 1;
	bool					myMiterLimitSet : 1;
	bool					myStrokeWidthSet : 1;
	bool					myAffineTransformSet : 1;
	
	bool					myNeedsFlip;
	
	PathType				myPathType;
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Rect
//
//  SVG rect object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Rect is a SVG rect object.
#endif //CDK

#ifdef SDK
/// Rect is a SVG rect object.
/// @remarks Base class <i>Path</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class SVGRect : public Path
{
protected:
	SVGRect() : myX(0), myY(0), myRx(0), myRy(0), myWidth(0), myHeight(0), myPathChanged(false)	{ }
	virtual ~SVGRect()	{ }

public:
	DECLARE_CLASS(SVGRect, Path);
	virtual int		setIndex(lua_State* l);
	virtual void	render(Window* window);

private:
	double	myX,myY,myRx,myRy,myWidth,myHeight;
	bool	myPathChanged;
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Circle
//
//  SVG circle object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Circle is a SVG circle object.
#endif //CDK

#ifdef SDK
/// Circle is a SVG circle object.
/// @remarks Base class <i>Path</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class SVGCircle : public Path
{
protected:
	SVGCircle() : myCx(0), myCy(0), myR(0), myPathChanged(false)	{ }
	virtual ~SVGCircle()	{ }

public:
	DECLARE_CLASS(SVGCircle, Path);
	virtual int		setIndex(lua_State* l);
	virtual void	render(Window* window);

private:
	double	myCx,myCy,myR;
	bool	myPathChanged;
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Ellipse
//
//  SVG ellipse object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Ellipse is a SVG ellipse object.
#endif //CDK

#ifdef SDK
/// Ellipse is a SVG ellipse object.
/// @remarks Base class <i>Path</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class SVGEllipse : public Path
{
protected:
	SVGEllipse() : myCx(0), myCy(0), myRx(0), myRy(0), myPathChanged(false)	{ }
	virtual ~SVGEllipse()	{ }

public:
	DECLARE_CLASS(SVGEllipse, Path);
	virtual int		setIndex(lua_State* l);
	virtual void	render(Window* window);

private:
	double	myCx,myCy,myRx,myRy;
	bool	myPathChanged;
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Line
//
//  SVG line object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Line is a SVG line object.
#endif //CDK

#ifdef SDK
/// Line is a SVG line object.
/// @remarks Base class <i>Path</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class SVGLine : public Path
{
protected:
	SVGLine() : myX1(0), myY1(0), myX2(0), myY2(0), myPathChanged(false)	{ }
	virtual ~SVGLine()	{ }

public:
	DECLARE_CLASS(SVGLine, Path);
	virtual int		setIndex(lua_State* l);
	virtual void	render(Window* window);

private:
	double	myX1,myY1,myX2,myY2;
	bool	myPathChanged;
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Polyline
//
//  SVG polyline object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Polyline is a SVG polyline object.
#endif //CDK

#ifdef SDK
/// Polyline is a SVG polyline object.
/// @remarks Base class <i>Path</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class SVGPolyline : public Path
{
protected:
	SVGPolyline() { }
	virtual ~SVGPolyline()	{ }

public:
	DECLARE_CLASS(SVGPolyline, Path);
	virtual int		setIndex(lua_State* l);

private:
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Polygon
//
//  SVG polygon object
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Polygon is a SVG polygon object.
#endif //CDK

#ifdef SDK
/// Polygon is a SVG polygon object.
/// @remarks Base class <i>Path</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class SVGPolygon : public Path
{
protected:
	SVGPolygon() { }
	virtual ~SVGPolygon()	{ }

public:
	DECLARE_CLASS(SVGPolygon, Path);
	virtual int		setIndex(lua_State* l);

private:
};

