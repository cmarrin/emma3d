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
#include "FusionEngine.h"

const char*
Event::getTypeString(const EventType type)
{
	switch(type) {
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
Event::getButtonString(const ButtonType type)
{
	switch(type) {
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
	Fusion::String s = getTypeString(myType);
	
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
				s += getButtonString(u.myButton.b);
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

Fusion::Value
Event::createEventTable() const
{
	Fusion::Value event = Fusion::Value::createTable();
	
	event.setProperty("type", getTypeString(myType));
	event.setProperty("time", myTime);
	
	wchar_t c[2] = L" ";
	
	switch(myType) {
		case QUIT:
		case REDRAW:
			break;
		case RESIZE:			
		case DISPLAY_RESIZE:
			event.setProperty("width", (double) u.mySize[0]);
			event.setProperty("height", (double) u.mySize[1]);
			break;
		case BUTTON:
			c[0]  = (wchar_t) u.myButton.c;
			event.setProperty("char", Fusion::String(Fusion::UString(c)));
			event.setProperty("button", getButtonString(u.myButton.b));
			event.setProperty("shift", u.myButton.shift);
			event.setProperty("control", u.myButton.ctl);
			event.setProperty("alt", u.myButton.alt);
			event.setProperty("command", u.myButton.command);
			event.setProperty("pressed", u.myButton.pressed);
			break;
		case LMOUSE:
		case MMOUSE:
		case RMOUSE:
		case MOVEMOUSE:
			event.setProperty("x", (double) u.myMouse.x);
			event.setProperty("y", (double) u.myMouse.y);
			event.setProperty("left", u.myMouse.left);
			event.setProperty("middle", u.myMouse.middle);
			event.setProperty("right", u.myMouse.right);
			event.setProperty("pressed", u.myMouse.pressed);
			break;
	}
	return event;
}

Event
Event::getEventFromTable(const Fusion::Value& event)
{
	// construct an event from the value
	Event::EventType type = Event::getEventTypeFromString(event.getProperty("type").getString());
	
	Event e(type, Fusion::Basic::getTime());
	switch(type) {
		case Event::QUIT:
			break;
		case Event::RESIZE:
		case Event::DISPLAY_RESIZE:	
		case Event::REDRAW:
			e.setSize((float) event.getProperty("width").getNumber(), 
						(float) event.getProperty("height").getNumber());
			break;
		case Event::BUTTON:
		{
			e.setButtonState(event.getProperty("shift").getBoolean(),
								event.getProperty("control").getBoolean(),
								event.getProperty("alt").getBoolean(),
								event.getProperty("command").getBoolean());
								
			Event::ButtonType buttonType = Event::getButtonTypeFromString(event.getProperty("button").getString());
			
			e.setButton(buttonType);
			e.setButtonChar((uint16_t) event.getProperty("char").getNumber());
			e.setButtonPressed(event.getProperty("pressed").getBoolean());
			break;
		}
		case Event::LMOUSE:
		case Event::MMOUSE:
		case Event::RMOUSE:
		case Event::MOVEMOUSE:
			e.setMouseState(event.getProperty("left").getBoolean(), 
								event.getProperty("middle").getBoolean(), 
								event.getProperty("right").getBoolean());
			e.setMousePos((uint16_t) event.getProperty("x").getNumber(), 
							(uint16_t) event.getProperty("y").getNumber());
			break;
	}
	
	return e;
}

Event::EventType
Event::getEventTypeFromString(const Fusion::String& t)
{
	EventType type = NO_EVENT;
	
	if (t == "QUIT")				type = Event::QUIT;
	else if (t == "RESIZE")			type = Event::RESIZE;
	else if (t == "DISPLAY_RESIZE")	type = Event::DISPLAY_RESIZE;
	else if (t == "REDRAW")			type = Event::REDRAW;
	else if (t == "BUTTON")			type = Event::BUTTON;
	else if (t == "LMOUSE")			type = Event::LMOUSE;
	else if (t == "MMOUSE")			type = Event::MMOUSE;
	else if (t == "RMOUSE")			type = Event::RMOUSE;
	else if (t == "MOVEMOUSE")		type = Event::MOVEMOUSE;
	else
		Fusion::Engine::getEngine()->log(Fusion::L_ERROR,"emcore", "unrecognized event type '%s'", t.getString());
	return type;
}

Event::ButtonType
Event::getButtonTypeFromString(const Fusion::String& bt)
{
	ButtonType buttonType = NO_BUTTON;
	
	if (bt == "ENTER")				buttonType = Event::ENTER;
	else if (bt == "LEFTARROW")		buttonType = Event::LEFTARROW;
	else if (bt == "RIGHTARROW")	buttonType = Event::RIGHTARROW;
	else if (bt == "UPARROW")		buttonType = Event::UPARROW;
	else if (bt == "DOWNARROW")		buttonType = Event::DOWNARROW;
	else if (bt == "SHIFT")			buttonType = Event::SHIFT;
	else if (bt == "CONTROL")		buttonType = Event::CONTROL;
	else if (bt == "ALT")			buttonType = Event::ALT;
	else if (bt == "PAGEUP")		buttonType = Event::PAGEUP;
	else if (bt == "PAGEDOWN")		buttonType = Event::PAGEDOWN;
	else if (bt == "HOME")			buttonType = Event::HOME;
	else if (bt == "END")			buttonType = Event::END;
	else if (bt == "INSERT")		buttonType = Event::INSERT;
	else if (bt == "DEL")			buttonType = Event::DEL;
	else if (bt == "BACKSPACE")		buttonType = Event::BACKSPACE;
	else if (bt == "TAB")			buttonType = Event::TAB;
	else if (bt == "ESC")			buttonType = Event::ESC;
	else if (bt == "F1")			buttonType = Event::F1;
	else if (bt == "F2")			buttonType = Event::F2;
	else if (bt == "F3")			buttonType = Event::F3;
	else if (bt == "F4")			buttonType = Event::F4;
	else if (bt == "F5")			buttonType = Event::F5;
	else if (bt == "F6")			buttonType = Event::F6;
	else if (bt == "F7")			buttonType = Event::F7;
	else if (bt == "F8")			buttonType = Event::F8;
	else if (bt == "F9")			buttonType = Event::F9;
	else if (bt == "F10")			buttonType = Event::F10;
	else if (bt == "F11")			buttonType = Event::F11;
	else if (bt == "F12")			buttonType = Event::F12;
	else if (bt == "KP_MULTIPLY")	buttonType = Event::KP_MULTIPLY;
	else if (bt == "KP_ADD")		buttonType = Event::KP_ADD;
	else if (bt == "KP_SUBTRACT")	buttonType = Event::KP_SUBTRACT;
	else if (bt == "KP_DIVIDE")		buttonType = Event::KP_DIVIDE;
	else if (bt == "KP_ENTER")		buttonType = Event::KP_ENTER;
	else if (bt == "NO_BUTTON")		buttonType = Event::NO_BUTTON;
	else
		Fusion::Engine::getEngine()->log(Fusion::L_ERROR,"emcore", "unrecognized button type '%s'", bt.getString());
		
	return buttonType;
}


