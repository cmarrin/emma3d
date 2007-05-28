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

#include "FusionObject.h"
#include "emmacore.h"
#include "PlatformWindow.h"
#include "agg_pixfmt_rgba.h"
#include "agg_renderer_base.h"
#include "agg_renderer_scanline.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Window
//
//  Visible display window
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Window is a visible display window.
#endif //CDK

#ifdef SDK
/// Window is a visible display window.
/// @remarks Base class <i>Object</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

#define RENDER_INTERVAL 0.017

class PlatformImage;

class Window : public Fusion::Object
{
protected:
	Window() : myWindow(NULL), myRenderBuffer2D(NULL), myBackgroundColor(1,1,1,1), myCurTexUnit(0), myReturnCode(0)  { }
	virtual ~Window();

public:
	DECLARE_CLASS(Window, Object);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
		
	virtual int		setIndex(lua_State* l);

	static int run(Fusion::Args& args);
	
	void close();
	
	virtual void renderTimerFired();
	
	PlatformImage* getRenderBuffer2D()	{ return myRenderBuffer2D; }
	
	const Fusion::Matrix&	getCameraMatrix() const	{ return myCameraMatrix; }

	void					setRenderingPause(bool pause) { }
	
	uint32_t				getCurTexUnit() const	{ return myCurTexUnit; }
	void					incCurTexUnit()			{ myCurTexUnit++; }
	void					decCurTexUnit()			{ myCurTexUnit--; }
	
	int32_t					getReturnCode() const	{ return myReturnCode; }

	// GL extension support
	void	setActiveTexture(GLenum texUnit)
	{
		if (myWindow)
			myWindow->setActiveTexture(texUnit);
	}
	
	void	setClientActiveTexture(GLenum texUnit)
	{
		if (myWindow)
			myWindow->setClientActiveTexture(texUnit);
	}
	
private:
	PlatformWindow* myWindow;
	
	PlatformImage*		myRenderBuffer2D;
	Fusion::Matrix		myCameraMatrix;
	Fusion::Color4f		myBackgroundColor;
	uint32_t			myCurTexUnit;
	
	int32_t				myReturnCode;
};

