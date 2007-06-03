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

#include "FusionString.h"

class Window;

class PlatformWindow
{
	public:
		enum VWAttrs { VWNormal };
	
		virtual ~PlatformWindow()															{ }
		
		virtual void			setTitle(const Fusion::String& title) = 0;
		virtual Fusion::String	getTitle() const = 0;
		
		virtual int32_t			run() = 0;
		
		virtual void			close() = 0;
		virtual void			show() = 0;
		virtual void			hide() = 0;
		virtual bool			isVisible() const = 0;
		
		virtual void			select() = 0;
		
		virtual void			move(int32_t x, int32_t y) = 0;
		virtual void			size(int32_t x, int32_t y) = 0;
		
		virtual void			invalidateArea(int32_t x, int32_t y, int32_t width, int32_t height) = 0;
		
		virtual void			update() = 0;
		
		static PlatformWindow*	create(Window* window, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height);
		
		virtual void			preRender() = 0;
		virtual void			postRender() = 0;
		
		virtual uint32_t		getWidth() const = 0;
		virtual uint32_t		getHeight() const = 0;

		virtual void			setActiveTexture(GLenum texUnit) = 0;
		virtual void			setClientActiveTexture(GLenum texUnit) = 0;
};
