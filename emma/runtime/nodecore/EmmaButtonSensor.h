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
#pragma once

#include "Emma.h"
#include "EmmaDeviceSensorNode.h"
#include "FusionVector.h"

namespace Emma {

#define DEFAULT_BUTTON_OFFSET	0x7f010000
	
	#ifdef CDK
	/// ButtonSensor listens for button events on the desired
	/// device (keyboard and mouse by default).
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// ButtonSensor {
	/// 		// from DeviceSensorNode
	/// 	field		SFBoolean	enabled				true
	///		field		SFURL		device				""
	///
	///		field		MFString	buttonOfInterest	[ ]
	///
	///		eventOut	SFDouble	pressTime
	///		eventOut	SFDouble	releaseTime
	///		eventOut	SFString	string
	/// }
	/// @endcode
	///
	/// @param enabled controls whether this node will emit any events.
	/// Default value: true
	/// @param device is a string identifying the device this sensor is listening to.
	/// Default value: ""
	/// @param buttonOfInterest is a list of one or more buttons which will cause this
	///	node to fire its events. Each string can contain a single button or a range, 
	/// specified as the first button, followed by '-', followed by the last button.
	///	A range can only be specified for any keyboard keys which have a natural
	/// ordering. "A-Z" specifies all upper case characters, "F1-F12" specifies all twelve
	/// function keys on a standard PC keyboard, and "UP" specifies the
	/// up-arrow key. The "SHIFT", "CONTROL" and "ALT" keys can also be specified. Note that
	/// if the ButtonSensor is sensitive to, for instance, "A", press events will be
	/// generated for SHIFT, then A, and then release events will be generated for both
	/// when they are released. A button may also be a number in hex, octal or decimal format.
	///	The button to which a given number corresponds is device dependent. For keyboards, the 
	/// number is the unicode value of the key.
	/// Default value: [ ]
	/// @param pressTime emits the event time when a buttonOfInterest is pressed.
	/// @param releaseTime emits the event time when a buttonOfInterest is released.
	/// @param string emits a string corresponding to the most recently pressed or released
	/// button. This event is generated before the corresponding pressTime or releaseTime.
	/// Therefore, to read keyboard keys, listen for pressTime and then read string.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	///	...
	/// </p>
	/// <p>
	/// The key string constants defined by default include:
	/// <p><table border="0">
	/// <tr><td>"BACKSPACE"</td><td>Backspace key</td></tr>
	/// <tr><td>"TAB"</td><td>Tab key</td></tr>
	/// <tr><td>"CLEAR"</td><td>Clear key</td></tr>
	/// <tr><td>"RETURN"</td><td>Return key</td></tr>
	/// <tr><td>"PAUSE"</td><td>Pause key</td></tr>
	/// <tr><td>"ESCAPE"</td><td>Escape key</td></tr>
	/// <tr><td>"SPACE"</td><td>Space bar</td></tr>
	/// <tr><td>"DELETE"</td><td>Delete key</td></tr>
	/// <tr><td></td><td> </td></tr>
	/// <tr><td>"KP0"</td><td>KeyPad 0 key</td></tr>
	/// <tr><td>"KP1"</td><td>KeyPad 1 key</td></tr>
	/// <tr><td>"KP2"</td><td>KeyPad 2 key</td></tr>
	/// <tr><td>"KP3"</td><td>KeyPad 3 key</td></tr>
	/// <tr><td>"KP4"</td><td>KeyPad 4 key</td></tr>
	/// <tr><td>"KP5"</td><td>KeyPad 5 key</td></tr>
	/// <tr><td>"KP6"</td><td>KeyPad 6 key</td></tr>
	/// <tr><td>"KP7"</td><td>KeyPad 7 key</td></tr>
	/// <tr><td>"KP8"</td><td>KeyPad 8 key</td></tr>
	/// <tr><td>"KP9"</td><td>KeyPad 9 key</td></tr>
	/// <tr><td>"KP_PERIOD"</td><td>KeyPad Period key</td></tr>
	/// <tr><td>"KP_DIVIDE"</td><td>KeyPad Divide key</td></tr>
	/// <tr><td>"KP_MULTIPLY"</td><td>KeyPad Multiply key</td></tr>
	/// <tr><td>"KP_MINUS"</td><td>KeyPad Minus key</td></tr>
	/// <tr><td>"KP_PLUS"</td><td>KeyPad Plus key</td></tr>
	/// <tr><td>"KP_ENTER"</td><td>KeyPad Enter key</td></tr>
	/// <tr><td>"KP_EQUALS"</td><td>KeyPad Equals key</td></tr>
	/// <tr><td></td><td> </td></tr>
	/// <tr><td>"UP"</td><td>Up Arrow key</td></tr>
	/// <tr><td>"DOWN"</td><td>Down Arrow key</td></tr>
	/// <tr><td>"RIGHT"</td><td>Right Arrow key</td></tr>
	/// <tr><td>"LEFT"</td><td>Left Arrow key</td></tr>
	/// <tr><td>"INSERT"</td><td>Insert key</td></tr>
	/// <tr><td>"HOME"</td><td>Home key</td></tr>
	/// <tr><td>"END"</td><td>End key</td></tr>
	/// <tr><td>"PAGEUP"</td><td>Page Up key</td></tr>
	/// <tr><td>"PAGEDOWN"</td><td>Page Down key</td></tr>
	/// <tr><td></td><td> </td></tr>
	/// <tr><td>"F1"</td><td>F1 function key</td></tr>
	/// <tr><td>"F2"</td><td>F2 function key</td></tr>
	/// <tr><td>"F3"</td><td>F3 function key</td></tr>
	/// <tr><td>"F4"</td><td>F4 function key</td></tr>
	/// <tr><td>"F5"</td><td>F5 function key</td></tr>
	/// <tr><td>"F6"</td><td>F6 function key</td></tr>
	/// <tr><td>"F7"</td><td>F7 function key</td></tr>
	/// <tr><td>"F8"</td><td>F8 function key</td></tr>
	/// <tr><td>"F9"</td><td>F9 function key</td></tr>
	/// <tr><td>"F10"</td><td>F10 function key</td></tr>
	/// <tr><td>"F11"</td><td>F11 function key</td></tr>
	/// <tr><td>"F12"</td><td>F12 function key</td></tr>
	/// <tr><td>"F13"</td><td>F13 function key</td></tr>
	/// <tr><td>"F14"</td><td>F14 function key</td></tr>
	/// <tr><td>"F15"</td><td>F15 function key</td></tr>
	/// <tr><td></td><td> </td></tr>
	/// <tr><td>"NUMLOCK"</td><td>Num Lock key</td></tr>
	/// <tr><td>"CAPSLOCK"</td><td>Caps Lock key</td></tr>
	/// <tr><td>"SCROLLOCK"</td><td>Scroll Lock key</td></tr>
	/// <tr><td>"RSHIFT"</td><td>Right Shift key</td></tr>
	/// <tr><td>"LSHIFT"</td><td>Left Shift key</td></tr>
	/// <tr><td>"RCTRL"</td><td>Right Ctrl key</td></tr>
	/// <tr><td>"LCTRL"</td><td>Left Ctrl key</td></tr>
	/// <tr><td>"RALT"</td><td>Right Alt key</td></tr>
	/// <tr><td>"LALT"</td><td>Left Alt key</td></tr>
	/// <tr><td>"RMETA"</td><td>Right Meta key</td></tr>
	/// <tr><td>"LMETA"</td><td>Left Meta key</td></tr>
	/// <tr><td>"LSUPER"</td><td>Left "Windows" key</td></tr>
	/// <tr><td>"RSUPER"</td><td>Right "Windows" key</td></tr>
	/// <tr><td>"MODE"</td><td>"Alt Gr" key</td></tr>
	/// <tr><td>"COMPOSE"</td><td>Multi-key compose key</td></tr>
	/// <tr><td></td><td> </td></tr>
	/// <tr><td>"HELP"</td><td>Help key</td></tr>
	/// <tr><td>"PRINT"</td><td>Print key</td></tr>
	/// <tr><td>"SYSREQ"</td><td>SysReq key</td></tr>
	/// <tr><td>"BREAK"</td><td>Break key</td></tr>
	/// <tr><td>"MENU"</td><td>Menu key</td></tr>
	/// <tr><td>"POWER"</td><td>Power Macintosh Power key</td></tr>
	/// <tr><td>"EURO"</td><td>Euro key on European keyboards</td></tr>
	/// <tr><td>"UNDO"</td><td>Undo key on the Atari keyboard</td></tr>
	/// <tr><td></td><td> </td></tr>
	/// <tr><td>"MOUSELBUTTON"</td><td>Left mouse button</td></tr>
	/// <tr><td>"MOUSEMBUTTON"</td><td>Middle mouse button</td></tr>
	/// <tr><td>"MOUSERBUTTON"</td><td>Right mouse button</td></tr>
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// ButtonSensor listens for button events on the desired
	/// device (keyboard and mouse by default).
	/// @remarks Base class DeviceSensorNode
	/// @author Chris Marrin @date 8/30/2005
	#endif // SDK

	class ButtonSensor : public DeviceSensorNode {
	public:
		ButtonSensor();
		virtual ~ButtonSensor();

		DECLARE_CLASS(ButtonSensor, DeviceSensorNode);
		
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value);
		virtual bool		handleEvent(const Event& event);

	protected:

	private:
		// button codes reserve space for unicode characters, which
		// currently go from 0 to 0x10FFFF. So all device specific
		// codes (e.g., keyboard keys like uparrow) will be outside
		// this range. For now, all these will have 0x7F in the
		// most significant byte. The next byte will be 0x00 for
		// the default (keyboard and mouse) device. That leaves
		// 64,000 codes for each device to use.
		class ButtonRange {
		public:
			int32_t		myFirstButton;
			int32_t		myLastButton;
		};
		Fusion::Vector<ButtonRange>				myButtonList;
	};
}