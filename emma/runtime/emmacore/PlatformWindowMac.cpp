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

#include "AGL/agl.h"
#include "emmacore.h"
#include "FusionBasic.h"
#include "FusionEngine.h"
#include "PlatformWindowMac.h"
#include "Event.h"

using namespace Fusion;

static const EventTypeSpec kEvents[] =
{
	{ kEventClassMouse, kEventMouseDown },
	{ kEventClassMouse, kEventMouseUp },
	{ kEventClassMouse, kEventMouseMoved },
	{ kEventClassMouse, kEventMouseDragged },
	
	{ kEventClassKeyboard, kEventRawKeyDown },
	{ kEventClassKeyboard, kEventRawKeyRepeat },
	{ kEventClassKeyboard, kEventRawKeyUp },
	{ kEventClassKeyboard, kEventRawKeyModifiersChanged },
	
	{ kEventClassWindow, kEventWindowClose },
	{ kEventClassWindow, kEventWindowActivated },
	{ kEventClassWindow, kEventWindowDeactivated },
	{ kEventClassWindow, kEventWindowUpdate },
	{ kEventClassWindow, kEventWindowBoundsChanged },
	{ kEventClassWindow, kEventWindowGetIdealSize },
	{ kEventClassCommand, kEventCommandProcess },
	{ kEventClassCommand, kEventCommandUpdateStatus }
};

static pascal OSStatus
EventHandlerProc(EventHandlerCallRef handler, EventRef event, void* userData)
{
	PlatformWindowMac*		window = (PlatformWindowMac*) userData;
	
	return window->_handleEvent(handler, event );
}

PlatformWindow*
PlatformWindow::create(Window* window, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height)
{
	return new PlatformWindowMac(window, attrs, x, y, width, height);
}

PlatformWindowMac::PlatformWindowMac(Window* win, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height) : 
																myParentWindow(win), myAGLContext(NULL), myLastModifierState(0)
{
	OSStatus			err;
	WindowAttributes	winattrs;
	
	// TODO: CFM - handle window attrs
	winattrs = kWindowStandardDocumentAttributes | kWindowLiveResizeAttribute | kWindowCompositingAttribute;
	Rect bounds = { x, y, width, height };
	
	err = CreateNewWindow(kDocumentWindowClass, winattrs, &bounds, &myWindow);
	
	// do some window initialization
	WindowClass		theClass;
	
	SetWindowKind(myWindow, 2001);
	SetWRefCon(myWindow, (long) this);
	ChangeWindowAttributes(myWindow, kWindowStandardHandlerAttribute, 0);
	
	static EventHandlerUPP handlerProc = NULL;
	
	if (handlerProc == NULL)
		handlerProc = NewEventHandlerUPP(EventHandlerProc);
	
	InstallWindowEventHandler(myWindow, handlerProc, GetEventTypeCount(kEvents), kEvents, this, &myHandler);

	GetWindowClass(myWindow, &theClass);
	_setWindowAsDrawableObject(myWindow);
	
	// reposition if we are using the default position
	if (x < 0 && y < 0)
		RepositionWindow(myWindow, NULL, kWindowCascadeOnMainScreen);
	
	size(width, height);
	show();
}

PlatformWindowMac::~PlatformWindowMac()
{
	close();
}

void
PlatformWindowMac::close()
{
	hide();
	RemoveEventHandler(myHandler);
	
	if (myWindow) {
		DisposeWindow(myWindow);
		myWindow = NULL;
	}
}

int32_t
PlatformWindowMac::run()
{
	InstallEventLoopTimer(GetMainEventLoop(), 0, RENDER_INTERVAL, NewEventLoopTimerUPP(_timerAction), this, &myTimer);
	RunApplicationEventLoop();
	RemoveEventLoopTimer(myTimer);
	return myParentWindow->getReturnCode();
}

void
PlatformWindowMac::setTitle(const String& title )
{
	CFStringRef s = CFStringCreateWithCString(kCFAllocatorDefault,title.getString(),kCFStringEncodingUTF8);
	SetWindowTitleWithCFString(myWindow, s);
	CFRelease(s);
}

String
PlatformWindowMac::getTitle() const
{
	CFStringRef	t;
	
	CopyWindowTitleAsCFString(myWindow, &t);
	String s = CFStringGetCStringPtr(t, kCFStringEncodingUTF8);
	CFRelease(t);
	return s;
}

void
PlatformWindowMac::show()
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
PlatformWindowMac::hide()
{
	HideWindow(myWindow);
}

bool
PlatformWindowMac::isVisible() const
{
	return IsWindowVisible(myWindow);
}

void
PlatformWindowMac::select()
{
	SelectWindow(myWindow);
}

void
PlatformWindowMac::move(int32_t x, int32_t y)
{
	MoveWindow(myWindow, x, y, false);
}

void
PlatformWindowMac::size(int32_t x, int32_t y)
{
	myWidth = x; myHeight = y;
	SizeWindow(myWindow, x, y, true);
}

void
PlatformWindowMac::invalidateArea(int32_t x, int32_t y, int32_t width, int32_t height)
{
	Rect rect = { x, y, width, height };
	InvalWindowRect(myWindow, &rect);
}

void
PlatformWindowMac::update()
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
PlatformWindowMac::handleCommand(const HICommand& command)
{
	return false;
}

bool
PlatformWindowMac::updateCommandStatus(const HICommand& command)
{
	return false;
}

void
PlatformWindowMac::draw()
{
}

void
PlatformWindowMac::preRender()
{
	aglSetCurrentContext(myAGLContext);
}

void
PlatformWindowMac::postRender()
{
	glFlush();	
	aglSwapBuffers(myAGLContext);
}

void
PlatformWindowMac::activated()
{
	draw();
}

void
PlatformWindowMac::deactivated()
{
}

void
PlatformWindowMac::resized()
{
	Rect rectPort;
	GetWindowPortBounds(myWindow, &rectPort);
	invalidateArea(0, 0, rectPort.right - rectPort.left, rectPort.bottom - rectPort.top);
}

void
PlatformWindowMac::moved()
{
	Rect rectPort;
	GetWindowPortBounds(myWindow, &rectPort);
	invalidateArea(0, 0, rectPort.right - rectPort.left, rectPort.bottom - rectPort.top);
}

void
PlatformWindowMac::_getButtonState(Event& event)
{
	UInt32 mod = GetCurrentEventKeyModifiers();
	
	event.setButtonState((shiftKey & mod) != 0,
					(controlKey & mod) != 0,
					(optionKey & mod) != 0,
					(cmdKey & mod) != 0);
}

void
PlatformWindowMac::_classifyButton(uint32_t keyCode, Event& e)
{
	Event::ButtonType specialButton = Event::NO_BUTTON;

    switch (keyCode) {
		case 36:	specialButton = Event::ENTER;		break;
		case 123:	specialButton = Event::LEFTARROW;	break;
		case 124:	specialButton = Event::RIGHTARROW;	break;
		case 126:	specialButton = Event::UPARROW;		break;
		case 125:	specialButton = Event::DOWNARROW;	break;
		case 116:	specialButton = Event::PAGEUP;		break;
		case 121:	specialButton = Event::PAGEDOWN;	break;
		case 115:	specialButton = Event::HOME;		break;
		case 119:	specialButton = Event::END;			break;
		case 114:	specialButton = Event::INSERT;		break;
		case 117:	specialButton = Event::DEL;			break;
		case 51:	specialButton = Event::BACKSPACE;	break;
		case 48:	specialButton = Event::TAB;			break;
		case 53:	specialButton = Event::ESC;			break;
		case 122:	specialButton = Event::F1;			break;
		case 120:	specialButton = Event::F2;			break;
		case 99:	specialButton = Event::F3;			break;
		case 118:	specialButton = Event::F4;			break;
		case 96:	specialButton = Event::F5;			break;
		case 97:	specialButton = Event::F6;			break;
		case 98:	specialButton = Event::F7;			break;
		case 100:	specialButton = Event::F8;			break;
		case 101:	specialButton = Event::F9;			break;
		case 109:	specialButton = Event::F10;			break;
		case 103:	specialButton = Event::F11;			break;
		case 111:	specialButton = Event::F12;			break;
		case 67:	specialButton = Event::KP_MULTIPLY;	break;
		case 69:	specialButton = Event::KP_ADD;		break;
		case 78:	specialButton = Event::KP_SUBTRACT;	break;
		case 75:	specialButton = Event::KP_DIVIDE;	break;
		case 76:	specialButton = Event::KP_ENTER;	break;
    }
	
	e.setButton(specialButton);
}

OSStatus
PlatformWindowMac::_handleEvent(EventHandlerCallRef inRef, EventRef event)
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
				
				case kEventWindowUpdate:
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
					aglUpdateContext(myAGLContext);
					if (GetEventParameter(event, kEventParamAttributes, typeUInt32, NULL, sizeof(UInt32), NULL, &attributes) == noErr) {
						if (attributes & kWindowBoundsChangeSizeChanged) {
							resized();
							result = noErr;
						}
						else if (attributes & kWindowBoundsChangeOriginChanged) {
							moved();
							result = noErr;
						}
						draw();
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
		case kEventClassMouse:
			switch (GetEventKind(event))
			{
				case kEventMouseDown:
					break;
				case kEventMouseUp:
					break;
				case kEventMouseMoved:
					break;
				case kEventMouseDragged:
					break;
			}
			break;
		case kEventClassKeyboard:
			switch (GetEventKind(event))
			{
				case kEventRawKeyDown:
				case kEventRawKeyUp:
				{
					Event e(Event::BUTTON, Fusion::Basic::getTime());
					_getButtonState(e);
					e.setButtonPressed(GetEventKind(event) == kEventRawKeyDown);

					uint32_t keyCode;
					GetEventParameter(event, kEventParamKeyCode, typeUInt32, NULL, sizeof(uint32_t), NULL, &keyCode);
					_classifyButton(keyCode, e);
					
					if (e.getButton() == Event::NO_BUTTON) {
						UniChar text[16];
						UInt32 actualSize;
						GetEventParameter(event, kEventParamKeyUnicodes, typeUnicodeText, NULL, sizeof(text), &actualSize, &text);
						actualSize /= sizeof(UniChar);
						if (actualSize > 1)
							Fusion::Engine::getEngine()->log(L_ERROR,"emcore","Unicode characters longer than 16 bits not yet supported");
						else
							e.setButtonChar((uint16_t) text[0]);

					}
			
					if (e.getButton() != Event::NO_BUTTON || e.getButtonChar() != 0)
						emmacore::getEmmaCore()->sendEvent(e);

					break;
				}
				case kEventRawKeyRepeat:
					break;
					break;
				case kEventRawKeyModifiersChanged:
				{
					uint32_t modifiers;
					GetEventParameter(event, kEventParamKeyModifiers, typeUInt32, NULL, sizeof(uint32_t), NULL, &modifiers);
					
					uint32_t moddiff = modifiers ^ myLastModifierState;
					myLastModifierState = modifiers;
					
					if ((shiftKey & moddiff) != 0) {
						Event e(Event::SHIFT, Fusion::Basic::getTime());
						_getButtonState(e);
						e.setButtonPressed(e.isShift());
						emmacore::getEmmaCore()->sendEvent(e);
					}
					else if ((controlKey & moddiff) != 0) {
						Event e(Event::CONTROL, Fusion::Basic::getTime());
						_getButtonState(e);
						e.setButtonPressed(e.isShift());
						emmacore::getEmmaCore()->sendEvent(e);
					}
					else if ((optionKey & moddiff) != 0) {
						Event e(Event::ALT, Fusion::Basic::getTime());
						_getButtonState(e);
						e.setButtonPressed(e.isShift());
						emmacore::getEmmaCore()->sendEvent(e);
					}

					break;
				}
			}
			break;
	}
	
	return result;
}

bool
PlatformWindowMac::_setWindowAsDrawableObject(WindowRef window)
{
    OSStatus err = noErr;
    GLint attributes[] =  { AGL_RGBA,
                        AGL_DOUBLEBUFFER, 
                        AGL_DEPTH_SIZE, 24, 
                        AGL_NONE };
    myAGLContext = NULL;
    AGLPixelFormat pixelFormat;
 
    pixelFormat = aglChoosePixelFormat (NULL, 0, attributes);
    if (reportGLError())
		return false;
		
    if (pixelFormat) {
        myAGLContext = aglCreateContext (pixelFormat, NULL);
		if (reportGLError()) {
			aglDestroyPixelFormat(pixelFormat);
			return false;
		}
    }
    if (! aglSetDrawable (myAGLContext, GetWindowPort (window))) {
		if (reportGLError()) {
			aglDestroyPixelFormat(pixelFormat);		
			return false;
		}
	}
    if (!aglSetCurrentContext (myAGLContext)) {
		if (reportGLError()) {
			aglDestroyPixelFormat(pixelFormat);
			return false;
		}
	}
	aglDestroyPixelFormat(pixelFormat);
    return err == noErr;
}
 
bool
PlatformWindowMac::reportGLError()
{
    GLenum err = aglGetError();
    if (AGL_NO_ERROR != err) { 
        char errStr[256];
        sprintf (errStr, "AGL: %s",(char *) aglErrorString(err));
        Fusion::Engine::getEngine()->log(L_ERROR,"emcore","AGL: %s", (char *) aglErrorString(err));
    }
    return err != AGL_NO_ERROR;
}

void
PlatformWindowMac::setActiveTexture(GLenum texUnit)
{
	glActiveTextureARB(texUnit);
}

void
PlatformWindowMac::setClientActiveTexture(GLenum texUnit)
{
	glClientActiveTextureARB(texUnit);
}
