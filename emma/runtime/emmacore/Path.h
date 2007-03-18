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
	
	DECLARE_CLASS(Path, RenderableNode);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	virtual int		setIndex(lua_State* l);
	
	virtual void	render(Window* window);
	
protected:
	void			parsePath(const Fusion::String& s);
	void			renderPath(Window* window, const Fusion::Matrix& matrix);

private:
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

	PlatformImage*			myImage;
	Fusion::Vec2f			myOrigin;
	bool					myIsDirty;

	agg::path_storage		myPath;

	agg::rgba8				myFillColor;
	agg::rgba8				myStrokeColor;
	bool					myFillFlag;
	bool					myStrokeFlag;
	bool					myEvenOddFlag;
	agg::line_join_e		myLineJoin;
	agg::line_cap_e			myLineCap;
	double					myMiterLimit;
	double					myStrokeWidth;
	agg::trans_affine		myAffineTransform;
};


