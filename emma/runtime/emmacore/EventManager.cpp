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

#include "EventManager.h"

void
EventManager::sendEvent(Event& event)
{
	printf(">>> event: %s\n", event.getEventInfoString().getString());
}

const char*
Event::getTypeString() const
{
	switch(myType) {
		case QUIT:				return "QUIT";
		case RESIZE:			return "RESIZE";
		case DISPLAY_RESIZE:	return "DISPLAY_RESIZE";
		case REDRAW:			return "REDRAW";
		case BUTTON:			return "BUTTON";
		case LMOUSE:			return "LMOUSE";
		case MMOUSE:			return "MMOUSE";
		case RMOUSE:			return "RMOUSE";
		case MOVEMOUSE:			return "MOVEMOUSE";
		default:				return "UNKNOWN";
	}
}

const char*
Event::getButtonString() const
{
	switch(u.myButton.b) {
		case ENTER:			return "ENTER";
		case LEFTARROW:		return "LEFTARROW";
		case RIGHTARROW:	return "RIGHTARROW";
		case UPARROW:		return "UPARROW";
		case DOWNARROW:		return "DOWNARROW";
		case SHIFT:			return "SHIFT";
		case CONTROL:		return "CONTROL";
		case ALT:			return "ALT";
		case PAGEUP:		return "PAGEUP";
		case PAGEDOWN:		return "PAGEDOWN";
		case HOME:			return "HOME";
		case END:			return "END";
		case INSERT:		return "INSERT";
		case DEL:			return "DEL";
		case TAB:			return "TAB";
		case ESC:			return "ESC";
		case F1:			return "F1";
		case F2:			return "F2";
		case F3:			return "F3";
		case F4:			return "F4";
		case F5:			return "F5";
		case F6:			return "F6";
		case F7:			return "F7";
		case F8:			return "F8";
		case F9:			return "F9";
		case F10:			return "F10";
		case F11:			return "F11";
		case F12:			return "F12";
		case KP_MULTIPLY:	return "KP_MULTIPLY";
		case KP_ADD:		return "KP_ADD";
		case KP_SUBTRACT:	return "KP_SUBTRACT";
		case KP_DIVIDE:		return "KP_DIVIDE";
		case KP_ENTER:		return "KP_ENTER";
		default:			return "NO_BUTTON";
	}
}

Fusion::String
Event::getEventInfoString() const
{
	Fusion::String s = getTypeString();
	
	switch(myType) {
		case QUIT:
		case REDRAW:			break;
		case RESIZE:			
		case DISPLAY_RESIZE:	s += ": size="; s += u.mySize[0]; s += "x"; s += u.mySize[1]; break; 
		case BUTTON:
			s += ": ";
			if (u.myButton.c != 0) {
				s += "char=";
				s += u.myButton.c;
				s += ",";
			}
			if (u.myButton.b != NO_BUTTON) {
				s += "type=";
				s += getButtonString();
				s += ",";
			}
			s += "shift=";
			s += u.myButton.shift ? "true" : "false";
			s += ",";
			s += "ctl=";
			s += u.myButton.ctl ? "true" : "false";
			s += ",";
			s += "alt=";
			s += u.myButton.alt ? "true" : "false";
			s += ",";
			s += "ispressed=";
			s += u.myButton.pressed ? "true" : "false";
			break;
		case LMOUSE:
		case MMOUSE:
		case RMOUSE:
		case MOVEMOUSE:
			s += ": pos=";
			s += u.myMouse.x;
			s += "x";
			s += u.myMouse.y;
			s += "left=";
			s += u.myMouse.left ? "true" : "false";
			s += ",";
			s += "middle=";
			s += u.myMouse.middle ? "true" : "false";
			s += ",";
			s += "right=";
			s += u.myMouse.right ? "true" : "false";
			s += ",";
			s += "ispressed=";
			s += u.myMouse.pressed ? "true" : "false";
			break;
	}
	return s;
}

