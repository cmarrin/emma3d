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
#include "FusionThread.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: EventManager
//
//  Handler for receiving and distributing events
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// EventManager is used for receiving and distributing events
#endif //CDK

#ifdef SDK
/// EventManager is used for receiving and distributing events
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class Event
{
public:
	enum EventType { NO_EVENT, QUIT, RESIZE, DISPLAY_RESIZE, REDRAW, BUTTON,
						LMOUSE, MMOUSE, RMOUSE, MOVEMOUSE };
	enum ButtonType { 
		ENTER, 
		LEFTARROW, RIGHTARROW, UPARROW, DOWNARROW,
		SHIFT, CONTROL, ALT, 
		PAGEUP, PAGEDOWN, HOME, END, INSERT, DEL, BACKSPACE,
		TAB, ESC,
		F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, 
		KP_MULTIPLY,KP_ADD, KP_SUBTRACT, KP_DIVIDE, KP_ENTER,
		NO_BUTTON	
	};

	Event() : myType(NO_EVENT), myTime(0)								{ }
	Event(EventType event, double time) : myType(event), myTime(time)	{ }
	
	void setSize(float w, float h)	{ u.mySize[0] = w; u.mySize[1] = h; }
	void setButtonState(bool shift, bool ctl, bool alt, bool command)
	{
		u.myButton.c = 0;
		u.myButton.b = NO_BUTTON;
		u.myButton.shift = shift;
		u.myButton.ctl = ctl;
		u.myButton.alt = alt;
		u.myButton.command = command;
		u.myButton.pressed = false;
	}

	void		setButton(ButtonType b)			{ u.myButton.b = b; }
	ButtonType	getButton() const				{ return u.myButton.b; }

	void		setButtonChar(uint16_t c)		{ u.myButton.c = c; }
	uint16_t	getButtonChar() const			{ return u.myButton.c; }
	void		setButtonPressed(bool b)		{ u.myButton.pressed = b; }
	
	bool		isShift() const					{ return u.myButton.shift; }
	bool		isControl() const				{ return u.myButton.ctl; }
	bool		isAlt() const					{ return u.myButton.alt; }
	bool		isCommand() const				{ return u.myButton.command; }
	bool		isButtonPressed() const			{ return u.myButton.pressed; }

	void		setMouseState(bool left, bool middle, bool right)
	{
		u.myMouse.left = left;
		u.myMouse.middle = middle;
		u.myMouse.right = right;
	}

	void		setMousePos(uint16_t x, uint16_t y)
	{
		u.myMouse.x = x;
		u.myMouse.y = y;
	}

	void		setMousePressed(bool b)			{ u.myMouse.pressed = b; }
	bool		isMousePressed() const			{ return u.myMouse.pressed; }
	
	EventType				getType() const					{ return myType; }
	double					getTime() const					{ return myTime; }
	Fusion::String			getEventInfoString() const;
	Fusion::Value			createEventTable() const;
	
	static Event			getEventFromTable(const Fusion::Value& t);
	static const char*		getButtonString(const ButtonType type);
	static const char*		getTypeString(const EventType type);
	static EventType		getEventTypeFromString(const Fusion::String& s);
	static ButtonType		getButtonTypeFromString(const Fusion::String& s);
	
private:
	EventType	myType;
	double		myTime;
	union {
		float mySize[2];
		struct {
			uint16_t c;
			ButtonType b : 10;
			bool shift : 1;
			bool ctl : 1;
			bool alt : 1;
			bool command : 1;
			bool pressed : 1;
		} myButton;
		struct {
			uint16_t x;
			uint16_t y;
			bool left : 1;
			bool middle : 1;
			bool right : 1;
			bool pressed : 1;
		} myMouse;
	} u;
};
