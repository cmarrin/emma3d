/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005 Manyone Foundation http://www.manyone.net
Also see acknowledgements in ***

This library is free software; you can redistribute it and/or modify it
under the terms of the GNU Lesser General Public License (LGPL) as 
published by the Free Software Foundation; either version 2.1 of the 
License, or (at your option) any later version.

This library is distributed in the hope that it will be useful, but 
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY 
or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public 
License for more details.

You should have received a copy of the GNU Lesser General Public License 
along with this library; if not, write to the Free Software Foundation, 
Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA or go to
http://www.gnu.org/copyleft/lesser.txt
-------------------------------------------------------------------------*/

#include "sdl.h"

#include "EmmaButtonSensor.h"
#include "EmmaEvent.h"
#include "EmmaIInstance.h"

using namespace Emma;
using namespace Fusion;

#define MOUSELBUTTON (DEFAULT_BUTTON_OFFSET+400)
#define MOUSEMBUTTON (DEFAULT_BUTTON_OFFSET+401)
#define MOUSERBUTTON (DEFAULT_BUTTON_OFFSET+402)

ResultType
ButtonSensor::initializeClass()
{
	// init the default button map
	addInterestMap("BACKSPACE", 8);
	addInterestMap("TAB", 9);
	addInterestMap("CLEAR", 12);
	addInterestMap("RETURN", 13);
	addInterestMap("PAUSE", 19);
	addInterestMap("ESCAPE", 27);
	addInterestMap("SPACE", 32);
	addInterestMap("DELETE", 127);

	addInterestMap("KP0", DEFAULT_BUTTON_OFFSET+256);
	addInterestMap("KP1", DEFAULT_BUTTON_OFFSET+257);
	addInterestMap("KP2", DEFAULT_BUTTON_OFFSET+258);
	addInterestMap("KP3", DEFAULT_BUTTON_OFFSET+259);
	addInterestMap("KP4", DEFAULT_BUTTON_OFFSET+260);
	addInterestMap("KP5", DEFAULT_BUTTON_OFFSET+261);
	addInterestMap("KP6", DEFAULT_BUTTON_OFFSET+262);
	addInterestMap("KP7", DEFAULT_BUTTON_OFFSET+263);
	addInterestMap("KP8", DEFAULT_BUTTON_OFFSET+264);
	addInterestMap("KP9", DEFAULT_BUTTON_OFFSET+265);
	addInterestMap("KP_PERIOD", DEFAULT_BUTTON_OFFSET+266);
	addInterestMap("KP_DIVIDE", DEFAULT_BUTTON_OFFSET+267);
	addInterestMap("KP_MULTIPLY", DEFAULT_BUTTON_OFFSET+268);
	addInterestMap("KP_MINUS", DEFAULT_BUTTON_OFFSET+269);
	addInterestMap("KP_PLUS", DEFAULT_BUTTON_OFFSET+270);
	addInterestMap("KP_ENTER", DEFAULT_BUTTON_OFFSET+271);
	addInterestMap("KP_EQUALS", DEFAULT_BUTTON_OFFSET+272);

	addInterestMap("UP", DEFAULT_BUTTON_OFFSET+273);
	addInterestMap("DOWN", DEFAULT_BUTTON_OFFSET+274);
	addInterestMap("RIGHT", DEFAULT_BUTTON_OFFSET+275);
	addInterestMap("LEFT", DEFAULT_BUTTON_OFFSET+276);
	addInterestMap("INSERT", DEFAULT_BUTTON_OFFSET+277);
	addInterestMap("HOME",DEFAULT_BUTTON_OFFSET+ 278);
	addInterestMap("END", DEFAULT_BUTTON_OFFSET+279);
	addInterestMap("PAGEUP", DEFAULT_BUTTON_OFFSET+280);
	addInterestMap("PAGEDOWN", DEFAULT_BUTTON_OFFSET+281);

	addInterestMap("F1", DEFAULT_BUTTON_OFFSET+282);
	addInterestMap("F2", DEFAULT_BUTTON_OFFSET+283);
	addInterestMap("F3", DEFAULT_BUTTON_OFFSET+284);
	addInterestMap("F4", DEFAULT_BUTTON_OFFSET+285);
	addInterestMap("F5", DEFAULT_BUTTON_OFFSET+286);
	addInterestMap("F6", DEFAULT_BUTTON_OFFSET+287);
	addInterestMap("F7", DEFAULT_BUTTON_OFFSET+288);
	addInterestMap("F8", DEFAULT_BUTTON_OFFSET+289);
	addInterestMap("F9", DEFAULT_BUTTON_OFFSET+290);
	addInterestMap("F10", DEFAULT_BUTTON_OFFSET+291);
	addInterestMap("F11", DEFAULT_BUTTON_OFFSET+292);
	addInterestMap("F12", DEFAULT_BUTTON_OFFSET+293);
	addInterestMap("F13", DEFAULT_BUTTON_OFFSET+294);
	addInterestMap("F14", DEFAULT_BUTTON_OFFSET+295);
	addInterestMap("F15", DEFAULT_BUTTON_OFFSET+296);

	addInterestMap("NUMLOCK", DEFAULT_BUTTON_OFFSET+300);
	addInterestMap("CAPSLOCK", DEFAULT_BUTTON_OFFSET+301);
	addInterestMap("SCROLLOCK", DEFAULT_BUTTON_OFFSET+302);
	addInterestMap("RSHIFT", DEFAULT_BUTTON_OFFSET+303);
	addInterestMap("LSHIFT", DEFAULT_BUTTON_OFFSET+304);
	addInterestMap("RCTRL", DEFAULT_BUTTON_OFFSET+305);
	addInterestMap("LCTRL", DEFAULT_BUTTON_OFFSET+306);
	addInterestMap("RALT", DEFAULT_BUTTON_OFFSET+307);
	addInterestMap("LALT", DEFAULT_BUTTON_OFFSET+308);
	addInterestMap("RMETA", DEFAULT_BUTTON_OFFSET+309);
	addInterestMap("LMETA", DEFAULT_BUTTON_OFFSET+310);
	addInterestMap("LSUPER", DEFAULT_BUTTON_OFFSET+311);	/* Left "Windows" key */
	addInterestMap("RSUPER", DEFAULT_BUTTON_OFFSET+312);	/* Right "Windows" key */
	addInterestMap("MODE", DEFAULT_BUTTON_OFFSET+313);		/* "Alt Gr" key */
	addInterestMap("COMPOSE", DEFAULT_BUTTON_OFFSET+314);	/* Multi-key compose key */

	addInterestMap("HELP", DEFAULT_BUTTON_OFFSET+315);
	addInterestMap("PRINT", DEFAULT_BUTTON_OFFSET+316);
	addInterestMap("SYSREQ", DEFAULT_BUTTON_OFFSET+317);
	addInterestMap("BREAK", DEFAULT_BUTTON_OFFSET+318);
	addInterestMap("MENU", DEFAULT_BUTTON_OFFSET+319);
	addInterestMap("POWER", DEFAULT_BUTTON_OFFSET+320);	/* Power Macintosh power key */
	addInterestMap("EURO", DEFAULT_BUTTON_OFFSET+321);		/* Some european keyboards */
	addInterestMap("UNDO", DEFAULT_BUTTON_OFFSET+322);		/* Atari keyboard has Undo */

	addInterestMap("MOUSELBUTTON", MOUSELBUTTON);
	addInterestMap("MOUSEMBUTTON", MOUSEMBUTTON);
	addInterestMap("MOUSERBUTTON", MOUSERBUTTON);

	registerField("buttonOfInterest",	"MFString");
	registerField("pressTime",			"SFDouble");
	registerField("releaseTime",		"SFDouble");
	registerField("string",				"SFString");

	return OK;
}

ResultType
ButtonSensor::finalizeClass()
{
	return OK;
}

ButtonSensor::ButtonSensor()
{
}

ButtonSensor::~ButtonSensor()
{
}

ResultType
ButtonSensor::initialize()
{
	// listen for the default device events
	IInstance::getIInstance()->registerEventHandler(
		SDL_KEYDOWNMASK|SDL_KEYUPMASK|SDL_MOUSEBUTTONDOWNMASK|SDL_MOUSEBUTTONUPMASK, this);

	return OK;
}

ResultType
ButtonSensor::finalize()
{
	// TODO: CFM - for now we assume we are still using the default device
	IInstance::getIInstance()->unregisterEventHandler(
		SDL_KEYDOWNMASK|SDL_KEYUPMASK|SDL_MOUSEBUTTONDOWNMASK|SDL_MOUSEBUTTONUPMASK, this);
	return OK;
}

ResultType
ButtonSensor::endFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("buttonOfInterest", property) == 0) {
		myButtonList.clear();

		Value field;
		getProperty(property, field);

		Value val;
		field.getProperty("length", val);
		uint32_t n = (uint32_t) val.getNumber();

		for (uint32_t i = 0; i < n; ++i) {
			field.getProperty(i, val);
			String s = val.getString();
			if (s.isEmpty())
				continue;

			// see if it is a range
			Vector<String> a;
			s.split("-", a);

			if (a.getNum() == 0 || a.getNum() > 2) {
				IInstance::log(L_ERROR,"ncore ", "invalid buttonOfInterest value '%s'", s.getString());
				continue;
			}

			String s1, s2;
			s1 = a[0];

			if (a.getNum() == 2) {
				s2 = a[1];
			}

			ButtonRange range;
			range.myFirstButton = interestNameToNumber(s1);
			range.myLastButton = s2.isEmpty() ? range.myFirstButton : interestNameToNumber(s2);

			if (range.myFirstButton >= 0 && range.myLastButton >= 0) {
				myButtonList.append(range);
			}
		}
	}
	return OK;
}

bool
ButtonSensor::handleEvent(const Event& event)
{
	int32_t key = -1;
	bool isDown = true;

	if (event.getEvent().type == SDL_KEYDOWN || event.getEvent().type == SDL_KEYUP) {
		isDown = event.getEvent().type == SDL_KEYDOWN;
		key = event.getEvent().key.keysym.sym;

		// convert the sym to our number system
		if (key < 0)
			return true;

		// TODO: CFM - this conversion is specific to the default device
		if (key > 255)
			key += DEFAULT_BUTTON_OFFSET;
	}
	else {
		// must be a mouse button
		isDown = event.getEvent().type == SDL_MOUSEBUTTONDOWN;
		switch(event.getEvent().button.button) {
			case SDL_BUTTON_LEFT:	key = MOUSELBUTTON; break;
			case SDL_BUTTON_MIDDLE:	key = MOUSEMBUTTON; break;
			case SDL_BUTTON_RIGHT:	key = MOUSERBUTTON; break;
		}
	}

	// see if it is in range
	for (uint32_t i = 0; i < myButtonList.getNum(); ++i) {
		if (key >= myButtonList[i].myFirstButton && key <= myButtonList[i].myLastButton) {
			setProperty("string", interestNumberToName(key));
			setProperty(isDown ? "pressTime" : "releaseTime", event.getTimeStamp());
			// this means this handler processed this event
			return false;
		}
	}
	return true;
}

/*	This is old code from Environment that returns the event structure
	in case we want to use it for anything.
bool
Environment::getSystemEvent(IObject* obj)
{
	const char* type = "";
	switch(myLastEvent.getEvent().type) {
		case SDL_KEYDOWN:			type = "KEYDOWN";			break;
		case SDL_KEYUP:				type = "KEYUP";				break;
		case SDL_MOUSEMOTION:		type = "MOUSEMOTION";		break;
		case SDL_MOUSEBUTTONDOWN:	type = "MOUSEBUTTONDOWN";	break;
		case SDL_MOUSEBUTTONUP:		type = "MOUSEBUTTONUP";		break;
	}

	if (type[0] == '\0')
		return false;

	obj->setProperty("type", type);

	switch(myLastEvent.getEvent().type) {
		case SDL_KEYDOWN:
		case SDL_KEYUP:
			obj->setProperty("which", (int32_t) myLastEvent.getEvent().key.which);
			obj->setProperty("state", (int32_t) myLastEvent.getEvent().key.state);
			obj->setProperty("scancode", (int32_t) myLastEvent.getEvent().key.keysym.scancode);
			obj->setProperty("character", (int32_t) myLastEvent.getEvent().key.keysym.unicode);
			obj->setProperty("modifier", (int32_t) myLastEvent.getEvent().key.keysym.mod);
			obj->setProperty("symbol", (int32_t) myLastEvent.getEvent().key.keysym.sym);
			break;
		case SDL_MOUSEMOTION:
			obj->setProperty("which", (int32_t) myLastEvent.getEvent().motion.which);
			obj->setProperty("state", (int32_t) myLastEvent.getEvent().motion.state);
			obj->setProperty("x", (int32_t) myLastEvent.getEvent().motion.x);
			obj->setProperty("y", (int32_t) myLastEvent.getEvent().motion.y);
			obj->setProperty("xrel", (int32_t) myLastEvent.getEvent().motion.xrel);
			obj->setProperty("yrel", (int32_t) myLastEvent.getEvent().motion.yrel);
			break;
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP:
			obj->setProperty("which", (int32_t) myLastEvent.getEvent().button.which);
			obj->setProperty("state", (int32_t) myLastEvent.getEvent().button.state);
			obj->setProperty("button", (int32_t) myLastEvent.getEvent().button.button);
			obj->setProperty("x", (int32_t) myLastEvent.getEvent().button.x);
			obj->setProperty("y", (int32_t) myLastEvent.getEvent().button.y);
			break;
	}

	return true;
}

*/
