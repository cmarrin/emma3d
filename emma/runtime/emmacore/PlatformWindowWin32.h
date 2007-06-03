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

#include <wtypes.h>

#include "FusionDataStream.h"
#include "Window.h"
#include "PlatformWindow.h"

class Event;

class PlatformWindowWin32 : public PlatformWindow
{
	friend class PlatformWindow;
	
	protected:
		PlatformWindowWin32(Window* window, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height);
		
	public:
		virtual ~PlatformWindowWin32();
		
		// Overridden from PlatformWindow
		virtual void			setTitle(const Fusion::String& title );
		virtual Fusion::String	getTitle() const;
		
		virtual int32_t			run();
		
		virtual void			close();
		virtual void			show();
		virtual void			hide();
		virtual bool			isVisible() const;
		
		virtual void			select();
		
		virtual void			move(int32_t x, int32_t y);
		virtual void			size(int32_t x, int32_t y);
		
		virtual uint32_t		getWidth() const		{ return  myWindowWidth; }
		virtual uint32_t		getHeight() const		{ return myWindowHeight; }
		
		virtual void			invalidateArea(int32_t x, int32_t y, int32_t width, int32_t height);
		
		virtual void			update();
		
		virtual void			preRender();
		virtual void			postRender();
		
		//OSStatus				_handleEvent(EventHandlerCallRef inRef, EventRef inEvent);
		
		bool					reportGLError();
		
		// some random new functions
		void					setBorderless(bool b);
		void					setFullScreen(bool fs);
		void					setFullScreenSize(int32_t width, int32_t height);
		uint32_t				getDisplayWidth(bool f) const;
		uint32_t				getDisplayHeight(bool f) const;
		void					setIconVisible(bool b);

		virtual void			setActiveTexture(GLenum texUnit);
		virtual void			setClientActiveTexture(GLenum texUnit);

	protected:
		void			draw();
		void			activated();
		void			deactivated();
		void			resized();
		void			moved();

		//bool			_setWindowAsDrawableObject(WindowRef window);
		
		//static pascal void _timerAction(EventLoopTimerRef timer, void* userData)
		//{
		//	PlatformWindowMac* win = (PlatformWindowMac*) userData;
		//	if (win->myParentWindow)
		//		win->myParentWindow->renderTimerFired();
		//}

		static LRESULT CALLBACK MyRenderWindowProc(HWND _wnd, UINT _msg, WPARAM _wParam, LPARAM _lParam);
		
		void	getButtonState(Event& event);
		void	getMouseState(WPARAM wParam, Event& e);
		void	classifyButton(unsigned int keyCode, Event& e);

	private:
		void		_initGL();
		void		_shutdownGL();

		Window*		myParentWindow;

		// display settings
		typedef struct {
			uint32_t width, height, freq;
		} MyResolutionEntry;

		Fusion::OrderedArray<uint32_t, MyResolutionEntry> myResolutions;

		uint32_t	myFullScreenWidth, myFullScreenHeight;
		uint32_t	myCurrentFreq;
		int32_t		myWindowWidth, myWindowHeight;
		int32_t		myWindowFrameWidth, myWindowFrameHeight;
		int32_t		myWindowFrameX, myWindowFrameY;
		uint32_t	myOriginalFreq;
		uint32_t	myDisplayWidth, myDisplayHeight;

		unsigned int	myDownChar[10];		
		unsigned int	myDownScanCode[10];
		
		HWND		myWindow;
		HDC			myDC;
		HGLRC		myGLContext;

		bool		myIsWindowSized;
		bool		myShowWindowPending;
		bool		myIsWindowShown;
		bool		myIsWindowFullScreen;
		bool		myIsWindowBorderless;
		bool		myIsFirstRedraw;
		bool		myIsIconified;

		bool		myIsMouseOver;

		PFNGLACTIVETEXTUREARBPROC		myActiveTextureProc;
		PFNGLCLIENTACTIVETEXTUREARBPROC	myClientActiveTextureProc;
};

