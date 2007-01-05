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

#include "VisibleWindowMac.h"

using namespace Fusion;

static const EventTypeSpec kEvents[] =
{ 
	{ kEventClassWindow, kEventWindowClose },
	{ kEventClassWindow, kEventWindowActivated },
	{ kEventClassWindow, kEventWindowDeactivated },
	{ kEventClassWindow, kEventWindowDrawContent },
	{ kEventClassWindow, kEventWindowBoundsChanged },
	{ kEventClassWindow, kEventWindowGetIdealSize },
	{ kEventClassCommand, kEventCommandProcess },
	{ kEventClassCommand, kEventCommandUpdateStatus }
};

VisibleWindow*
VisibleWindow::create(VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height)
{
	return new VisibleWindowMac(attrs, x, y, width, height);
}

VisibleWindowMac::VisibleWindowMac(VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height) 
{
	OSStatus			err;
	WindowRef			window;
	WindowAttributes	winattrs;
	
	// TODO: CFM - handle window attrs
	winattrs = kWindowStandardDocumentAttributes | kWindowLiveResizeAttribute | kWindowCompositingAttribute;
	Rect bounds = { x, y, width, height };
	
	err = CreateNewWindow(kDocumentWindowClass, winattrs, &bounds, &window);
	init(window);
	
	// reposition if we are using the default position
	if (x < 0 && y < 0)
		RepositionWindow(window, NULL, kWindowCascadeOnMainScreen);
	
	size(width, height);
	show();
}

static pascal OSStatus
EventHandlerProc(EventHandlerCallRef handler, EventRef event, void* userData)
{
	VisibleWindowMac*		window = (VisibleWindowMac*) userData;
	
	return window->_handleEvent(handler, event );
}

void
VisibleWindowMac::init(WindowRef window)
{
	WindowClass		theClass;
	
	myWindow = window;
	myPort = GetWindowPort( myWindow );

	SetWindowKind(myWindow, 2001);
	SetWRefCon(myWindow, (long)this);
	
	ChangeWindowAttributes(myWindow, kWindowStandardHandlerAttribute, 0);
	
	static EventHandlerUPP handlerProc = NULL;
	
	if (handlerProc == NULL)
		handlerProc = NewEventHandlerUPP(EventHandlerProc);
	
	InstallWindowEventHandler(myWindow, handlerProc, GetEventTypeCount(kEvents), kEvents, this, &myHandler);

	GetWindowClass(myWindow, &theClass);
}

VisibleWindowMac::~VisibleWindowMac()
{
	close();
}

void
VisibleWindowMac::close()
{
	hide();
	if (myWindow) {
		DisposeWindow(myWindow);
		myWindow = NULL;
	}
}

String
VisibleWindowMac::run()
{
	RunApplicationEventLoop();
	return "QUIT";
}

void
VisibleWindowMac::setTitle(const String& title )
{
	CFStringRef s = CFStringCreateWithCString(kCFAllocatorDefault,title.getString(),kCFStringEncodingUTF8);
	SetWindowTitleWithCFString(myWindow, s);
	CFRelease(s);
}

String
VisibleWindowMac::getTitle() const
{
	CFStringRef	t;
	
	CopyWindowTitleAsCFString(myWindow, &t);
	String s = CFStringGetCStringPtr(t, kCFStringEncodingUTF8);
	CFRelease(t);
	return s;
}

void
VisibleWindowMac::show()
{
	ShowWindow(myWindow);
	
	if (myWindow == ActiveNonFloatingWindow())
	{
		WindowActivationScope		scope;
	
		GetWindowActivationScope(myWindow, &scope);
		if (scope == kWindowActivationScopeAll)
			AdvanceKeyboardFocus(myWindow);
	}
}

void
VisibleWindowMac::hide()
{
	HideWindow(myWindow);
}

bool
VisibleWindowMac::isVisible() const
{
	return IsWindowVisible(myWindow);
}

void
VisibleWindowMac::select()
{
	SelectWindow(myWindow);
}

void
VisibleWindowMac::move(int32_t x, int32_t y)
{
	MoveWindow(myWindow, x, y, false);
}

void
VisibleWindowMac::size(int32_t x, int32_t y)
{
	SizeWindow(myWindow, x, y, true);
}

void
VisibleWindowMac::invalidateArea(int32_t x, int32_t y, int32_t width, int32_t height)
{
	Rect rect = { x, y, width, height };
	InvalWindowRect(myWindow, &rect);
}

void
VisibleWindowMac::update()
{
	if (IsWindowUpdatePending(myWindow))
	{
		OSStatus	err;
		EventRef	event;
		
		err = CreateEvent( NULL, kEventClassWindow, kEventWindowUpdate,
				GetCurrentEventTime(), 0, &event );
		if ( err == noErr )
		{
			WindowRef	window = myWindow;
			
			SetEventParameter( event, kEventParamDirectObject, typeWindowRef,
				sizeof( WindowRef ), &window );
		
			SendEventToEventTarget( event, GetWindowEventTarget( window ) );
			ReleaseEvent( event );
		}
	}
}

bool
VisibleWindowMac::handleCommand(const HICommand& command)
{
	return false;
}

bool
VisibleWindowMac::updateCommandStatus(const HICommand& command)
{
	return false;
}

void
VisibleWindowMac::draw()
{
}

void
VisibleWindowMac::activated()
{
}

void
VisibleWindowMac::deactivated()
{
}

void
VisibleWindowMac::resized()
{
}

void
VisibleWindowMac::moved()
{
}

OSStatus
VisibleWindowMac::_handleEvent(EventHandlerCallRef inRef, EventRef event)
{
	OSStatus	result = eventNotHandledErr;
	UInt32		attributes;
	HICommand	command;
	
	switch (GetEventClass(event))
	{
		case kEventClassCommand:
			{
				GetEventParameter(event, kEventParamDirectObject, typeHICommand, NULL, sizeof(HICommand), NULL, &command);

				switch (GetEventKind(event))
				{
					case kEventCommandProcess:
						if (handleCommand(command))
							result = noErr;
						break;
					
					case kEventCommandUpdateStatus:
						if ( this->updateCommandStatus(command))
							result = noErr;
						break;
				}
			}
			break;
			
		case kEventClassWindow:
			switch (GetEventKind(event))
			{
				case kEventWindowClose:
					close();
					result = noErr;
					break;
				
				case kEventWindowDrawContent:
					::CallNextEventHandler(inRef, event);
					draw();
					result = noErr;
					break;
				
				case kEventWindowActivated:
					::CallNextEventHandler(inRef, event);
					activated();
					result = noErr;
					break;
				
				case kEventWindowDeactivated:
					::CallNextEventHandler(inRef, event);
					deactivated();
					result = noErr;
					break;
				
				case kEventWindowBoundsChanged:
					if (GetEventParameter(event, kEventParamAttributes, typeUInt32, NULL, sizeof(UInt32), NULL, &attributes)) {
						if (attributes & kWindowBoundsChangeSizeChanged) {
							resized();
							result = noErr;
						}
						else if (attributes & kWindowBoundsChangeOriginChanged) {
							moved();
							result = noErr;
						}
					}
					break;
				
				case kEventWindowGetIdealSize:
					{
						// TODO: CFM - if we are ever to support the notion of "ideal size" here is where it goes
						HIPoint	size = { 0, 0 };
						
						if ( (size.x != 0) && (size.y != 0) )
						{
							SetEventParameter(event, kEventParamDimensions, typeHIPoint, sizeof(HIPoint), &size);
							result = noErr;
						}
					}
					break;
			}
	};
	
	return result;
}

