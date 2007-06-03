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

#include "FusionDataStream.h"
#include "Window.h"
#include "PlatformWindow.h"

class Event;

class PlatformWindowMac : public PlatformWindow
{
	friend class PlatformWindow;
	
	protected:
		PlatformWindowMac(Window* window, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height);
		
	public:
		virtual ~PlatformWindowMac();
		
		virtual int32_t			run();
		
		virtual void			setTitle(const Fusion::String& title );
		virtual Fusion::String	getTitle() const;
		
		virtual void			close();
		virtual void			show();
		virtual void			hide();
		virtual bool			isVisible() const;
		
		virtual void			select();
		
		virtual void			move(int32_t x, int32_t y);
		virtual void			size(int32_t x, int32_t y);
		
		virtual uint32_t		getWidth() const		{ return  myWidth; }
		virtual uint32_t		getHeight() const		{ return myHeight; }
		
		virtual void			invalidateArea(int32_t x, int32_t y, int32_t width, int32_t height);
		
		virtual void			update();
		
		virtual void			preRender();
		virtual void			postRender();
		
		OSStatus				_handleEvent(EventHandlerCallRef inRef, EventRef inEvent);
		
		bool					reportGLError();
		
		virtual void			setActiveTexture(GLenum texUnit);
		virtual void			setClientActiveTexture(GLenum texUnit);

	protected:
		bool			handleCommand(const HICommand& command);
		bool			updateCommandStatus(const HICommand& command);
		void			draw();
		void			activated();
		void			deactivated();
		void			resized();
		void			moved();

		bool			_setWindowAsDrawableObject(WindowRef window);
		
		static pascal void _timerAction(EventLoopTimerRef timer, void* userData)
		{
			PlatformWindowMac* win = (PlatformWindowMac*) userData;
			if (win->myParentWindow) {
				win->myParentWindow->renderTimerFired();
				if (win->myParentWindow->getReturnCode() != 0)
					QuitApplicationEventLoop();
			}
		}
		
		void	_getButtonState(Event& event);
		void	_classifyButton(uint32_t keyCode, Event& e);
		
	private:
		uint32_t			myWidth, myHeight;
		Window*				myParentWindow;
		WindowRef			myWindow;
		EventHandlerRef		myHandler;
		AGLContext			myAGLContext;
		EventLoopTimerRef	myTimer;
		
		uint32_t			myLastModifierState;
};

