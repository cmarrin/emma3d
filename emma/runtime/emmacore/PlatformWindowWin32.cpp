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

#include <windows.h>
#include <winuser.h>

#include "emmacore.h"
#include "FusionEngine.h"
#include "FusionBasic.h"
#include "PlatformWindowWin32.h"
#include "EventManager.h"

#define MYWIN_NORMAL				(WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS)
#define MYWIN_BORDERLESS			(WS_POPUP | WS_CLIPCHILDREN | WS_CLIPSIBLINGS)

using namespace Fusion;

PlatformWindow*
PlatformWindow::create(Window* window, VWAttrs attrs, int32_t x, int32_t y, int32_t width, int32_t height)
{
	return new PlatformWindowWin32(window, attrs, x, y, width, height);
}

PlatformWindowWin32::PlatformWindowWin32(Window* win, VWAttrs attrs, int32_t x, int32_t y, 
										 int32_t width, int32_t height) : 
	myParentWindow(win),
	myWindowWidth(0), myWindowHeight(0),
	myWindowFrameWidth(0), myWindowFrameHeight(0),
	myWindowFrameX(0), myWindowFrameY(0),
	myDisplayWidth(0), myDisplayHeight(0),
	myIsWindowSized(false),
	myShowWindowPending(false),
	myIsWindowShown(false),
	myIsWindowFullScreen(false),
	myIsWindowBorderless(false),
	myIsFirstRedraw(false),
	myIsIconified(false),
	myIsMouseOver(false)
{
	DEVMODE dmSettings;									// Device Mode variable - Needed to change modes

	memset(&dmSettings,0,sizeof(dmSettings));			// Makes Sure Memory's Cleared

	// Get current settings -- This function fills our the settings
	// This makes sure NT and Win98 machines change correctly
	if(!EnumDisplaySettings(NULL,ENUM_CURRENT_SETTINGS,&dmSettings))
	{
		// Display error message if we couldn't get display settings
		Fusion::Engine::getEngine()->log(L_ERROR, "emcore", "Could Not Enum Display Settings");
	}

	Fusion::Engine::getEngine()->log(L_ERROR, "engine", "Current Display Resolution = %d x %d\n", 
				(int) dmSettings.dmPelsWidth, (int) dmSettings.dmPelsHeight);

	myFullScreenWidth = (int) dmSettings.dmPelsWidth;
	myFullScreenHeight = (int) dmSettings.dmPelsHeight;
	myCurrentFreq = (int) dmSettings.dmDisplayFrequency;
	myOriginalFreq = (int) dmSettings.dmDisplayFrequency;

	uint32_t i = 0;

	while(EnumDisplaySettings(NULL,i++,&dmSettings) != 0) {
		uint32_t key = dmSettings.dmPelsWidth * dmSettings.dmPelsHeight;
		int32_t i = myResolutions.find(key);
		if (i >= 0) {
			if (dmSettings.dmDisplayFrequency == myOriginalFreq)
				myResolutions[i].freq = myOriginalFreq;
			else if (dmSettings.dmDisplayFrequency > myOriginalFreq) {
				if (myResolutions[i].freq > myOriginalFreq) {
					if (myResolutions[i].freq > dmSettings.dmDisplayFrequency)
						myResolutions[i].freq = dmSettings.dmDisplayFrequency;
				}
			}
			else if (dmSettings.dmDisplayFrequency > myResolutions[i].freq)
				myResolutions[i].freq = dmSettings.dmDisplayFrequency;
		}
		else {
			MyResolutionEntry entry;
			entry.width = dmSettings.dmPelsWidth;
			entry.height = dmSettings.dmPelsHeight;
			entry.freq = dmSettings.dmDisplayFrequency;
			myResolutions.insert(key, entry);
		}
	}

    // create a window
    WNDCLASSEX wndClass;
    wndClass.cbSize        = sizeof (WNDCLASSEX) ;
    wndClass.style         = CS_HREDRAW | CS_VREDRAW;
    wndClass.lpfnWndProc   = &PlatformWindowWin32::MyRenderWindowProc;
    wndClass.cbClsExtra    = 4;
    wndClass.cbWndExtra    = 0;
    wndClass.hInstance     = GetModuleHandle(NULL);
    wndClass.hCursor       = LoadCursor (NULL, IDC_ARROW);
    wndClass.hbrBackground = NULL; //(HBRUSH) GetStockObject(BLACK_BRUSH);
    wndClass.lpszMenuName  = NULL ;
    wndClass.lpszClassName = "PlatformWindowWin32";
    wndClass.hIcon         = NULL;
    wndClass.hIconSm       = NULL;
	
    RegisterClassEx (&wndClass);
	
    int xSize = CW_USEDEFAULT;
    int ySize = CW_USEDEFAULT;
	
    char* winEnvX = getenv("$EMMA_POS_X");
    char* winEnvY = getenv("$EMMA_POS_Y");
	
    if (winEnvX && winEnvY) {
		int winXInt = atoi(winEnvX);
		int winYInt = atoi(winEnvY);
		// Some basic range checking
		if (winXInt > -32768 && winYInt > -32768 && winXInt < 32768 && winYInt < 32768) {
			xSize = winXInt;
			ySize = winYInt;
		} else {
			Fusion::Engine::getEngine()->log(L_ERROR, "engine", 
						"Invalid value(s) for window position: %dx%d\n", winXInt, winYInt); 
		}
    }

	myWindow = CreateWindowEx(
		0,
		"PlatformWindowWin32", "Emma",
		!myIsWindowBorderless ? MYWIN_NORMAL : MYWIN_BORDERLESS,
		xSize, ySize, 100, 100,
		NULL,             // parent window handle
		(HMENU) NULL,     // window menu handle
		GetModuleHandle(NULL),        // program instance handle
		NULL);
	if (myWindow == NULL) {
		DWORD err = GetLastError();
	}
	
    // point at this class instance
    // NOTE: This is dangerous. It assumes that a pointer fits in a long.
    // But this is how stupid windows handles things! Let's do an assert
    // just to catch it.
    assert(sizeof(long) >= sizeof(this));
    SetClassLong(myWindow, 0, (long) this);

	// do GL init
	_initGL();

	size(width, height);
	show();
}

LRESULT CALLBACK 
PlatformWindowWin32::MyRenderWindowProc(HWND _wnd, UINT _msg, 
							  WPARAM _wParam, LPARAM _lParam)
{
    PlatformWindowWin32	*self = (PlatformWindowWin32 *) GetClassLong(_wnd, 0);

	switch(_msg)
	{
	case WM_TIMER:
		if (_wParam == 1) {
			if (self->myParentWindow)
				self->myParentWindow->renderTimerFired();
		}
		break;
	case WM_CLOSE:
		{
			Event event(Event::QUIT, Fusion::Basic::getTime());
			EventManager::sendEvent(event);
			return 0;
		}
	case WM_SIZE:
		{
			if (self == NULL)
				return 0;

			Event e(Event::RESIZE, Fusion::Basic::getTime());
			RECT rect;

			GetClientRect(_wnd, &rect);

			e.setSize((float) (rect.right - rect.left), (float) (rect.bottom - rect.top));

			if (!self->myIsWindowFullScreen) {
				self->myWindowWidth = rect.right - rect.left;
				self->myWindowHeight = rect.bottom - rect.top;

				GetWindowRect(_wnd, &rect);
				self->myWindowFrameX = rect.left;
				self->myWindowFrameY = rect.top;

				if (!self->myIsWindowBorderless) {
					self->myWindowFrameWidth = rect.right - rect.left;
					self->myWindowFrameHeight = rect.bottom - rect.top;
				}
			}
			
			EventManager::sendEvent(e);
			return 0;
		}
	case WM_ACTIVATE:
		{
			// if upper half of wParam is non-zero, window is iconified
			bool isIconified = ((_wParam & 0xFFFF0000) != 0);

			if (isIconified != self->myIsIconified) {
				self->myIsIconified = isIconified;

				//BmPrintf(T_COREMSG, L"WINDOW IS ICONIFIED %d\n", self->myIsIconified);

				if (self->myIsIconified) {
					self->myParentWindow->setRenderingPause(true);
				} else {
					self->myParentWindow->setRenderingPause(false);
				}
			}

			return 0;
		}
	case WM_SETTINGCHANGE:
		{
			if (self == NULL)
				return 0;

			RECT rect;
			SystemParametersInfo(SPI_GETWORKAREA, 0, &rect, 0);
			uint32_t width = rect.right-rect.left;
			uint32_t height = rect.bottom-rect.top;
			if (width != self->myDisplayWidth || height != self->myDisplayHeight) {
				self->myDisplayWidth = width;
				self->myDisplayHeight = height;
				Event e(Event::DISPLAY_RESIZE, Fusion::Basic::getTime());
				e.setSize((float) self->myDisplayWidth,(float) self->myDisplayHeight);
				EventManager::sendEvent(e);
			}
			break;
		}
	case WM_PAINT:
		{
			PAINTSTRUCT ps;
			BeginPaint(_wnd, &ps);
			Event e(Event::REDRAW, Fusion::Basic::getTime());
			EventManager::sendEvent(e);
			EndPaint(_wnd, &ps);
	
			return 0;
		}
	case WM_KEYDOWN: 
	case WM_SYSKEYDOWN:
		{
			// if KF_REPEAT is set, then this is a repeat key. Ignore it
			if (HIWORD(_lParam) & KF_REPEAT)
				return 0;

			// intercept all key strokes
			// send a BUTTON event if this is a SHIFT, CTL, ALT, or an ARROW key
			
			unsigned int keyCode = LOWORD(_wParam);
			
			Event e(Event::BUTTON, Fusion::Basic::getTime());
			self->getButtonState(e);
			
			self->classifyButton(keyCode, (HIWORD(_lParam) & KF_EXTENDED) != 0, e);
			
			if (e.getButton() != Event::NO_BUTTON) {
				EventManager::sendEvent(e);
			}
			
			return 0;
		}
	case WM_CHAR:
		{
			// if KF_REPEAT is set, then this is a repeat key. Ignore it
			if (HIWORD(_lParam) & KF_REPEAT)
				return 0;

			// always send a BUTTON event when a "normal" key is pressed
			Event e(Event::BUTTON, Fusion::Basic::getTime());
			self->getButtonState(e);
			
			e.setButtonChar(LOWORD(_wParam));
			
			EventManager::sendEvent(e);
			
			unsigned int keyScanCode = HIWORD(_lParam) & 0xFF;
			
			for (uint32_t i=0; i<10; i++) {
				if (self->myDownScanCode[i] == 0) {
					self->myDownScanCode[i] = keyScanCode;
					self->myDownChar[i] = LOWORD(_wParam);
					
					break;
				} else if (self->myDownScanCode[i] == keyScanCode) {
					// this is an autorepeat for the same key
					break;
				}
			}
			return 0;
		}
	case WM_KEYUP:
	case WM_SYSKEYUP:
		{
			// intercept all key strokes
			// send a BUTTON event if this is a SHIFT, CTL, ALT, or an ARROW KEY
			// or if the key scan code matches myDownScanCode
			
			unsigned int keyCode = LOWORD(_wParam);
			
			Event e(Event::BUTTON, Fusion::Basic::getTime());
			self->getButtonState(e);
			self->classifyButton(keyCode, (HIWORD(_lParam) & KF_EXTENDED) != 0, e);
			
			if (e.getButton() == Event::NO_BUTTON) {
				for (uint32_t i=0; i<10; i++) {
					if ((int32_t) self->myDownScanCode[i] == (HIWORD(_lParam) & 0xFF)) {
						e.setButtonChar(self->myDownChar[i]);
						self->myDownScanCode[i] = 0;
						self->myDownChar[i] = 0;
						break;
					}
				}
			}
			
			EventManager::sendEvent(e);
			
			return 0;
		}
		
	case WM_LBUTTONDOWN: 
		{
			SetCapture(_wnd);
			
			Event e(Event::LMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			e.setMousePressed(true);
						
			EventManager::sendEvent(e);
			return 0;
		}
		
	case WM_LBUTTONUP:
		{
			ReleaseCapture();
			
			Event e(Event::LMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			e.setMousePressed(false);
						
			EventManager::sendEvent(e);
			return 0;
		}

	case WM_MBUTTONDOWN: 
		{
			SetCapture(_wnd);
			
			Event e(Event::MMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			e.setMousePressed(true);
						
			EventManager::sendEvent(e);
			return 0;
		}
		
	case WM_MBUTTONUP:
		{
			ReleaseCapture();
			
			Event e(Event::MMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			e.setMousePressed(false);
						
			EventManager::sendEvent(e);
			return 0;
		}

	case WM_RBUTTONDOWN: 
		{
			SetCapture(_wnd);
			
			Event e(Event::RMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			e.setMousePressed(true);
						
			EventManager::sendEvent(e);
			return 0;
		}
		
	case WM_RBUTTONUP:
		{
			Event e(Event::RMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			e.setMousePressed(false);
						
			EventManager::sendEvent(e);
			return 0;
		}
		
	case WM_MOUSEMOVE:
		{
			// send a MOUSEENTER event on the first mouse event received
			// make sure this is sent before any MOUSEMOVE's
			if (!self->myIsMouseOver) {
				//TRACKMOUSEEVENT tme;                      
				//tme.cbSize      = sizeof(TRACKMOUSEEVENT);                     
				//tme.dwFlags     = TME_LEAVE;                     
				//tme.hwndTrack   = _wnd;                      
				//TrackMouseEvent(&tme);                      
				//self->myIsMouseOver = true;

				//Event e(Event::MOUSEENTER, Fusion::Basic::getTime());
				//EventManager::sendEvent(e);
			}

			Event e(Event::MOVEMOUSE, Fusion::Basic::getTime());
			self->getMouseState(_wParam, e);
			e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
			EventManager::sendEvent(e);
			return 0;
		}

	case WM_MOUSELEAVE:
		{
			if (self->myIsMouseOver) {
				//Event e(Event::MOUSELEAVE, Fusion::Basic::getTime());
				//self->getMouseState(_wParam, e);
				//e.setMousePos(LOWORD(_lParam), HIWORD(_lParam));
				//EventManager::sendEvent(e);
			
				self->myIsMouseOver = false;
			}

			return 0;
		}
	}

    return DefWindowProc (_wnd, _msg, _wParam, _lParam) ;
}

/*
bool
PlatformWindowWin32::isButtonPressed(int32_t code, bool isChar)
{
	if (isChar) {
		int state = GetKeyState(code);
		return (state & 0x80) != 0;
	}

	int keyCode = 0;

    switch (code) {
		case UPARROW:		keyCode = VK_UP;		break;
		case LEFTARROW:		keyCode = VK_LEFT;		break;
		case RIGHTARROW:	keyCode = VK_RIGHT;		break;
		case DOWNARROW:		keyCode = VK_DOWN;		break;
		case GO:			keyCode = VK_RETURN;	break;
		case ZOOMIN:		keyCode = VK_PRIOR;		break;
		case ZOOMOUT:		keyCode = VK_NEXT;		break;
		case LINKS:			keyCode = VK_HOME;		break;
		case RETURN:		keyCode = VK_END;		break;
		case REWIND:		keyCode = VK_DIVIDE;	break;
		case FASTFORWARD:	keyCode = VK_SUBTRACT;	break;
		case PREVCHAPTER:	keyCode = VK_LEFT;		break;
		case NEXTCHAPTER:	keyCode = VK_LEFT;		break;
		case STOPPLAY:		keyCode = VK_MULTIPLY;	break;
		case UPVOLUME:		keyCode = VK_ADD;		break;
		case DOWNVOLUME:	keyCode = VK_RETURN;	break;
		case UPCHANNEL:		keyCode = VK_INSERT;	break;
		case DOWNCHANNEL:	keyCode = VK_DELETE;	break;
		case MUTE:			keyCode = VK_BACK;		break;
		case POWER:			keyCode = VK_LEFT;		break;
		case TRIANGLE:		keyCode = VK_F7;		break;
		case SQUARE:		keyCode = VK_F6;		break;
		case CIRCLE:		keyCode = VK_F8;		break;
		case CROSS:			keyCode = VK_F5;		break;
		case SELECT:		keyCode = VK_F10;		break;
		case START:			keyCode = VK_F9;		break;
		case LEFTJOYSTICK:	keyCode = VK_SCROLL;	break;
		case RIGHTJOYSTICK:	keyCode = VK_PAUSE;		break;
		case L1:			keyCode = VK_F1;		break;
		case R1:			keyCode = VK_F3;		break;
		case L2:			keyCode = VK_F2;		break;
		case R2:			keyCode = VK_F4;		break;
		case F1:			keyCode = VK_F1;		break;
		case F2:			keyCode = VK_F2;		break;
		case F3:			keyCode = VK_F3;		break;
		case F4:			keyCode = VK_F4;		break;
		case F5:			keyCode = VK_F5;		break;
		case F6:			keyCode = VK_F6;		break;
		case F7:			keyCode = VK_F7;		break;
		case F8:			keyCode = VK_F8;		break;
		case F9:			keyCode = VK_F9;		break;
		case F10:			keyCode = VK_F10;		break;
		case F11:			keyCode = VK_F11;		break;
		case F12:			keyCode = VK_F12;		break;
		case SHIFT:			keyCode = VK_SHIFT;		break;
		case CONTROL:		keyCode = VK_CONTROL;	break;
		case ALT:			keyCode = VK_MENU;		break;
		case ENTER:			keyCode = VK_RETURN;	break;
		case BACKSPACE:		keyCode = VK_BACK;		break;
		case TAB:			keyCode = VK_TAB;		break;
		case ESC:			keyCode = VK_ESCAPE;	break;
		case INSERT:		keyCode = VK_INSERT;	break;
		case DEL:			keyCode = VK_DELETE;	break;
		case HOME:			keyCode = VK_HOME;		break;
		case END:			keyCode = VK_END;		break;
		case PAGEUP:		keyCode = VK_PRIOR;		break;
		case PAGEDOWN:		keyCode = VK_NEXT;		break;
    } 
    
	int state = GetKeyState(keyCode);
	return (state & 0x80) != 0;
}
*/

void
PlatformWindowWin32::classifyButton(unsigned int keyCode, bool ext, Event& e)
{
	Event::ButtonType specialButton = Event::NO_BUTTON;

    switch (keyCode) {
		/*
    case VK_ADD:
		specialButton = UPVOLUME;
		break;
    case VK_RETURN:
		if (ext) 
			specialButton = DOWNVOLUME;
		else 		
			specialButton = ENTER;
		break;
    case VK_LEFT:
		specialButton = LEFTARROW;
		break;
    case VK_RIGHT:
		specialButton = RIGHTARROW;
		break;
    case VK_UP:
		specialButton = UPARROW;
		break;
    case VK_DOWN:
		specialButton = DOWNARROW;
		break;
    case VK_SHIFT:
		specialButton = SHIFT;
		break;
    case VK_CONTROL:
		specialButton = CONTROL;
		break;
    case VK_MENU:
		specialButton = ALT;
		break;
    case VK_PRIOR :		// PageUp key
		specialButton = PAGEUP;
		break;
    case VK_NEXT :		// PageDown key
		specialButton = ZOOMOUT;
		break;
    case VK_HOME :
		specialButton = HOME;
		break;
    case VK_END :
		specialButton = END;
		break;
    case VK_DIVIDE:
		specialButton = REWIND;
		break;
    case VK_MULTIPLY:
		specialButton = STOPPLAY;
		break;
    case VK_SUBTRACT:
		specialButton = FASTFORWARD;
		break;
	case VK_SCROLL:
		specialButton = LEFTJOYSTICK;
		break;
    case VK_PAUSE:
		specialButton = RIGHTJOYSTICK;
		break;
    case VK_INSERT:
		specialButton = INSERT;
		break;
    case VK_DELETE:
		specialButton = DEL;
		break;
    case VK_BACK:
		specialButton = BACKSPACE;
		break;
	case VK_TAB:
		specialButton = TAB;
		break;
	case VK_ESCAPE:
		specialButton = ESC;
		break;
    case VK_F1: 
    case VK_F2: 
    case VK_F3: 
    case VK_F4: 
    case VK_F5: 
    case VK_F6: 
    case VK_F7: 
    case VK_F8: 
    case VK_F11:
		specialButton = F1 + (keyCode - VK_F1);
		break;
    case VK_F9: 
		if (e.isAlt())
			specialButton = LEFTJOYSTICK;
		else 
			specialButton = F9;
		break;
    case VK_F10:
		if (e.isAlt())
			specialButton = RIGHTJOYSTICK;
		else 
			specialButton = F10;
		break;
		*/
	case 0: break;
    default:
		specialButton = Event::NO_BUTTON;
		break;
    }
	
	e.setButton(specialButton);
}

void
PlatformWindowWin32::getButtonState(Event& event)
{
	event.setButtonState((GetKeyState(VK_SHIFT) & 0x8000) != 0,
					(GetKeyState(VK_CONTROL) & 0x8000) != 0,
					(GetKeyState(VK_MENU) & 0x8000) != 0);
}

void
PlatformWindowWin32::getMouseState(WPARAM wParam, Event& e)
{
    //	MK_LBUTTON Set if the middle mouse button is down. 
    //	MK_MBUTTON Set if the middle mouse button is down. 
    //	MK_RBUTTON Set if the right mouse button is down. 
	e.setMouseState((wParam & MK_LBUTTON) != 0, (wParam & MK_MBUTTON) != 0, 
												(wParam & MK_RBUTTON) != 0);
}

void
PlatformWindowWin32::size(int32_t x, int32_t y)
{
    int visibleAdjustWidth;
    int visibleAdjustHeight;
    RECT clientRect;
    RECT windowRect;
	
    GetClientRect(myWindow, &clientRect);
    GetWindowRect(myWindow, &windowRect);
	
    // These variables account for the difference between the main window with it's
    // borders and caption and the size of the actual drawing area.  They must be taken
    // into account when resizing the visible window
    visibleAdjustWidth = (windowRect.right - clientRect.right) + (clientRect.left - windowRect.left);
    visibleAdjustHeight = (windowRect.bottom - clientRect.bottom) + (clientRect.top - windowRect.top);
    
	myWindowWidth = x;
	myWindowHeight = y;
	myWindowFrameWidth = x + visibleAdjustWidth;
	myWindowFrameHeight = y + visibleAdjustHeight;
	myWindowFrameX = windowRect.left;
	myWindowFrameY = windowRect.top;

	MoveWindow(myWindow, myWindowFrameX, myWindowFrameY,  
					myWindowFrameWidth, myWindowFrameHeight, 1);
	
    myIsWindowSized = true;
}

void
PlatformWindowWin32::show()
{
    if (!myIsWindowSized) {
		myShowWindowPending = true;
		return;
    }
	
    if (!myIsWindowShown) {
		myIsWindowShown = true;
		SetForegroundWindow(myWindow);
		UpdateWindow(myWindow);
		ShowWindow(myWindow, SW_SHOWNA);
	}
}

void
PlatformWindowWin32::hide()
{
    if (!myIsWindowSized) {
		myShowWindowPending = true;
		return;
    }
	
    if (!myIsWindowShown) {
		myIsWindowShown = true;
		SetForegroundWindow(myWindow);
		UpdateWindow(myWindow);
		ShowWindow(myWindow, SW_HIDE);
	}
}

void
PlatformWindowWin32::move(int32_t x, int32_t y)
{
	myWindowFrameX = x;
	myWindowFrameY = y;

	if (myIsWindowFullScreen)
		return;

	MoveWindow(myWindow, myWindowFrameX, myWindowFrameY, 
				myIsWindowBorderless ? myWindowWidth : myWindowFrameWidth, 
				myIsWindowBorderless ? myWindowHeight : myWindowFrameHeight, 1);
}

void
PlatformWindowWin32::setBorderless(bool b)
{
	if (b) {
		if (myIsWindowBorderless)
			return;

		myIsWindowBorderless = true;
		if (myIsWindowFullScreen)
			return;

		SetWindowLong(myWindow, GWL_STYLE, MYWIN_BORDERLESS);
		MoveWindow(myWindow, myWindowFrameX, myWindowFrameY, 
								myWindowWidth, myWindowHeight, 1);
	}
	else {
		if (!myIsWindowBorderless)
			return;

		myIsWindowBorderless = false;
		if (myIsWindowFullScreen)
			return;

		SetWindowLong(myWindow, GWL_STYLE, MYWIN_BORDERLESS);
		MoveWindow(myWindow, myWindowFrameX, myWindowFrameY, 
								myWindowFrameWidth, myWindowFrameHeight, 1);
	}
}

void
PlatformWindowWin32::setFullScreen(bool fs)
{
	if (fs) {
		if (myIsWindowFullScreen)
			return;

		myIsWindowFullScreen = true;

		SetWindowLong(myWindow, GWL_STYLE, MYWIN_BORDERLESS);

		DEVMODE dmSettings;
		memset(&dmSettings,0,sizeof(dmSettings));
		EnumDisplaySettings(NULL,ENUM_CURRENT_SETTINGS,&dmSettings);
		dmSettings.dmPelsWidth = myFullScreenWidth;
		dmSettings.dmPelsHeight = myFullScreenHeight;
		dmSettings.dmDisplayFrequency = myCurrentFreq;
		int result = ChangeDisplaySettings(&dmSettings, CDS_FULLSCREEN);
		MoveWindow(myWindow, 0, 0, myFullScreenWidth, myFullScreenHeight, 1);
		SetForegroundWindow(myWindow);
		ShowWindow(myWindow, SW_SHOW);

		Event e(Event::RESIZE, Fusion::Basic::getTime());
		e.setSize((float) myFullScreenWidth, (float)myFullScreenHeight);
		EventManager::sendEvent(e);
	}
	else {
		if (!myIsWindowFullScreen)
			return;

		myIsWindowFullScreen = false;

		SetWindowLong(myWindow, GWL_STYLE, 
						myIsWindowBorderless ? MYWIN_BORDERLESS : MYWIN_NORMAL);
		int result = ChangeDisplaySettings(NULL, 0);

		if (myIsWindowBorderless)
			MoveWindow(myWindow, myWindowFrameX, myWindowFrameY, 
									myWindowWidth, myWindowHeight, 1);
		else
			MoveWindow(myWindow, myWindowFrameX, myWindowFrameY, 
									myWindowFrameWidth, myWindowFrameHeight, 1);

		ShowWindow(myWindow, SW_SHOWNA);
		UpdateWindow(myWindow);
		SetForegroundWindow(myWindow);

		Event e(Event::RESIZE, Fusion::Basic::getTime());
		e.setSize((float) myWindowWidth, (float) myWindowHeight);
		EventManager::sendEvent(e);
	}
}

void
PlatformWindowWin32::setFullScreenSize(int32_t width, int32_t height)
{
	int32_t i = myResolutions.find(width * height);
	if (i < 0) {
		// resolution not found. Find the closest
		int32_t closestIndex = -1;
		int32_t closeness = -1;
		for (uint32_t j = 0; j < myResolutions.getNum(); ++j) {
			if (closestIndex == -1) {
				closestIndex = j;
				closeness = myResolutions.getKey(j) - width * height;
				if (closeness < 0)
					closeness = -closeness;
			}
			else {
				int32_t testCloseness = myResolutions.getKey(j) - width * height;
				if (testCloseness < 0)
					testCloseness = -testCloseness;
				if (testCloseness < closeness) {
					closeness = testCloseness;
					closestIndex = j;
				}
			}
		}

		assert(closestIndex >= 0);
		if (closestIndex < 0)
			return;
		i = closestIndex;
		width = myResolutions[i].width;
		height = myResolutions[i].height;
	}

	myFullScreenWidth = width;
	myFullScreenHeight = height;
	myCurrentFreq = myResolutions[i].freq;

	if (myIsWindowFullScreen) {
		DEVMODE dmSettings;
		memset(&dmSettings,0,sizeof(dmSettings));
		EnumDisplaySettings(NULL,ENUM_CURRENT_SETTINGS,&dmSettings);
		dmSettings.dmPelsWidth = myFullScreenWidth;
		dmSettings.dmPelsHeight = myFullScreenHeight;
		dmSettings.dmDisplayFrequency = myCurrentFreq;
		int result = ChangeDisplaySettings(&dmSettings, CDS_FULLSCREEN);
		MoveWindow(myWindow, 0, 0, myFullScreenWidth, myFullScreenHeight, 1);

		Event e(Event::RESIZE, Fusion::Basic::getTime());
		e.setSize((float) myFullScreenWidth, (float)myFullScreenHeight);
		EventManager::sendEvent(e);
	}
}

uint32_t
PlatformWindowWin32::getDisplayWidth(bool f) const
{
	if (f)
		return GetSystemMetrics(SM_CXFULLSCREEN);

	RECT rect;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &rect, 0);
	return rect.right-rect.left;
}

uint32_t
PlatformWindowWin32::getDisplayHeight(bool f) const
{
	if (f)
		return GetSystemMetrics(SM_CYFULLSCREEN);

	RECT rect;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &rect, 0);
	return rect.bottom-rect.top;
}

void
PlatformWindowWin32::setIconVisible(bool b)
{
	SetWindowLong(myWindow, GWL_EXSTYLE, b ? 0 : WS_EX_TOOLWINDOW);
}

PlatformWindowWin32::~PlatformWindowWin32()
{
	close();
}

void
PlatformWindowWin32::close()
{
	_shutdownGL();
	hide();
	if (myWindow) {
		DestroyWindow(myWindow);
		myWindow = NULL;
	}
}

String
PlatformWindowWin32::run()
{
	// install the timer
	SetTimer(myWindow,1, (UINT) (RENDER_INTERVAL*1000), NULL);

    MSG	msg;
    // loop on the message queue
    while (1) {
		int retval = GetMessage(&msg, 0, 0, 0);
		if (retval < 0)
			Fusion::Engine::getEngine()->log(L_ERROR,"emcore","error receiving message");
		else {
			TranslateMessage (&msg);
			DispatchMessage (&msg);
		}
    }
	return "QUIT";
}

void
PlatformWindowWin32::setTitle(const String& title )
{
	/*
	CFStringRef s = CFStringCreateWithCString(kCFAllocatorDefault,title.getString(),kCFStringEncodingUTF8);
	SetWindowTitleWithCFString(myWindow, s);
	CFRelease(s);
	*/
}

String
PlatformWindowWin32::getTitle() const
{
	/*
	CFStringRef	t;
	
	CopyWindowTitleAsCFString(myWindow, &t);
	String s = CFStringGetCStringPtr(t, kCFStringEncodingUTF8);
	CFRelease(t);
	return s;
	*/
	return String();
}

bool
PlatformWindowWin32::isVisible() const
{
	/*
	return IsWindowVisible(myWindow);
	*/
	return false;
}

void
PlatformWindowWin32::select()
{
	/*
	SelectWindow(myWindow);
	*/
}

void
PlatformWindowWin32::invalidateArea(int32_t x, int32_t y, int32_t width, int32_t height)
{
	/*
	Rect rect = { x, y, width, height };
	InvalWindowRect(myWindow, &rect);
	*/
}

void
PlatformWindowWin32::update()
{
	/*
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
	*/
}

void
PlatformWindowWin32::draw()
{
}

void
PlatformWindowWin32::preRender()
{
    wglMakeCurrent(myDC, myGLContext);

	GLfloat mat_ambient[] = {0.2f, 0.2f, 0.2f, 1.0f};
	GLfloat mat_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
	GLfloat mat_specular[] = {0, 0, 0, 1.0f};
	GLfloat mat_shininess[] = {0.2f};

	GLfloat position[4] = {0.0f,0.0f,10,0.0f};
	GLfloat ambient[4]  = {0.2f,0.2f,0.2f,1.0f};
	GLfloat diffuse[4]  = {0.9f,0.9f,0.9f,1.0f};
	GLfloat specular[4] = {1.0f,1.0f,1.0f,1.0f};
	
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
	glClearColor(0, 0, 0, 1); /* set clear color */
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void
PlatformWindowWin32::postRender()
{
	glFlush();
	SwapBuffers(myDC);
}

void
PlatformWindowWin32::activated()
{
	draw();
}

void
PlatformWindowWin32::deactivated()
{
}

void
PlatformWindowWin32::resized()
{
	/*
	Rect rectPort;
	GetWindowPortBounds(myWindow, &rectPort);
	invalidateArea(0, 0, rectPort.right - rectPort.left, rectPort.bottom - rectPort.top);
	*/
}

void
PlatformWindowWin32::moved()
{
	/*
	Rect rectPort;
	GetWindowPortBounds(myWindow, &rectPort);
	invalidateArea(0, 0, rectPort.right - rectPort.left, rectPort.bottom - rectPort.top);
	*/
}

/*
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
*/

void
PlatformWindowWin32::_initGL()
{
    // get the device context (DC)
    myDC = GetDC(myWindow);

    // set the pixel format for the DC
    PIXELFORMATDESCRIPTOR pfd;
    ZeroMemory( &pfd, sizeof( pfd ) );
    pfd.nSize = sizeof( pfd );
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 16;
    pfd.iLayerType = PFD_MAIN_PLANE;
    int format = ChoosePixelFormat( myDC, &pfd );
    SetPixelFormat(myDC, format, &pfd );

    // create the render context
    myGLContext = wglCreateContext(myDC);
}

void
PlatformWindowWin32::_shutdownGL()
{
    if (myGLContext) {
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(myGLContext);
    }
    if (myWindow && myDC) {
        ReleaseDC(myWindow, myDC);
    }
    myDC = NULL;
	myGLContext = NULL;
}
