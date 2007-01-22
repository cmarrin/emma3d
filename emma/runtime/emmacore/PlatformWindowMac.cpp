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
#include "luafusion/FusionEngine.h"
#include "PlatformWindowMac.h"

using namespace Fusion;

static const EventTypeSpec kEvents[] =
{ 
	{ kEventClassWindow, kEventWindowClose },
	{ kEventClassWindow, kEventWindowActivated },
	{ kEventClassWindow, kEventWindowDeactivated },
	{ kEventClassWindow, kEventWindowUpdate },
	{ kEventClassWindow, kEventWindowBoundsChanged },
	{ kEventClassWindow, kEventWindowGetIdealSize },
	{ kEventClassCommand, kEventCommandProcess },
	{ kEventClassCommand, kEventCommandUpdateStatus }
};

PlatformWindow*
PlatformWindow::create(Window* window, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height)
{
	return new PlatformWindowMac(window, attrs, x, y, width, height);
}

PlatformWindowMac::PlatformWindowMac(Window* win, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height) : myParentWindow(win), myAGLContext(NULL)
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
	//draw();
}

static pascal OSStatus
EventHandlerProc(EventHandlerCallRef handler, EventRef event, void* userData)
{
	PlatformWindowMac*		window = (PlatformWindowMac*) userData;
	
	return window->_handleEvent(handler, event );
}

void
PlatformWindowMac::init(WindowRef window)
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
	
	_setWindowAsDrawableObject(myWindow);
}

PlatformWindowMac::~PlatformWindowMac()
{
	close();
}

void
PlatformWindowMac::close()
{
	hide();
	if (myWindow) {
		DisposeWindow(myWindow);
		myWindow = NULL;
	}
}

String
PlatformWindowMac::run()
{
	InstallEventLoopTimer (GetMainEventLoop(), 0, RENDER_INTERVAL, NewEventLoopTimerUPP(_timerAction), this, &myTimer);
	RunApplicationEventLoop();
	return "QUIT";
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
	
	Rect rectPort;
	GetWindowPortBounds(myWindow, &rectPort);
	short w = rectPort.right - rectPort.left;
	short h = rectPort.bottom - rectPort.top;
	
	// Prevent a divide by zero
	if(h == 0)
		h = 1;
	GLfloat fAspect = (GLfloat) w / (GLfloat) h;

	// Set Viewport to window dimensions
	glViewport (0, 0, (GLsizei) w, (GLsizei) h);
	glMatrixMode (GL_PROJECTION);

	// Reset coordinate system
	glLoadIdentity ();

	// Setup perspective for viewing
	gluPerspective (45.0, fAspect, 0.1, 15);
	glTranslatef(0,0,-10);

	GLfloat mat_ambient[] = {0.2, 0.2, 0.2, 1.0};
	GLfloat mat_diffuse[] = {0.8, 0.8, 0.8, 1.0};
	GLfloat mat_specular[] = {0, 0, 0, 1.0};
	GLfloat mat_shininess[] = {0.2};

	GLfloat position[4] = {0.0,0.0,10,0.0};
	GLfloat ambient[4]  = {0.2,0.2,0.2,1.0};
	GLfloat diffuse[4]  = {0.9,0.9,0.9,1.0};
	GLfloat specular[4] = {1.0,1.0,1.0,1.0};
	
	glMaterialfv (GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv (GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv (GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv (GL_FRONT, GL_SHININESS, mat_shininess);
	
	glLightfv(GL_LIGHT0,GL_POSITION,position);
	glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
	glLightfv(GL_LIGHT0,GL_SPECULAR,specular);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	
	glColor3f(1, 1, 1);         /* Drawing color */
	glClearColor(0, 0.0, 0.0, 1.0); /* set clear color */
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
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
	};
	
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

