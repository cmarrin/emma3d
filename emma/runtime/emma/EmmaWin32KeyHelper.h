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

namespace Emma {


#ifndef VK_0
#define VK_0	'0'
#define VK_1	'1'
#define VK_2	'2'
#define VK_3	'3'
#define VK_4	'4'
#define VK_5	'5'
#define VK_6	'6'
#define VK_7	'7'
#define VK_8	'8'
#define VK_9	'9'
#define VK_A	'A'
#define VK_B	'B'
#define VK_C	'C'
#define VK_D	'D'
#define VK_E	'E'
#define VK_F	'F'
#define VK_G	'G'
#define VK_H	'H'
#define VK_I	'I'
#define VK_J	'J'
#define VK_K	'K'
#define VK_L	'L'
#define VK_M	'M'
#define VK_N	'N'
#define VK_O	'O'
#define VK_P	'P'
#define VK_Q	'Q'
#define VK_R	'R'
#define VK_S	'S'
#define VK_T	'T'
#define VK_U	'U'
#define VK_V	'V'
#define VK_W	'W'
#define VK_X	'X'
#define VK_Y	'Y'
#define VK_Z	'Z'
#endif /* VK_0 */

	/* These keys haven't been defined, but were experimentally determined */
#define VK_SEMICOLON	0xBA
#define VK_EQUALS	0xBB
#define VK_COMMA	0xBC
#define VK_MINUS	0xBD
#define VK_PERIOD	0xBE
#define VK_SLASH	0xBF
#define VK_GRAVE	0xC0
#define VK_LBRACKET	0xDB
#define VK_BACKSLASH	0xDC
#define VK_RBRACKET	0xDD
#define VK_APOSTROPHE	0xDE
#define VK_BACKTICK	0xDF

	static SDLKey VK_keymap[SDLK_LAST];

	void InitKeymap()
	{
		int i;

		/* Map the VK keysyms */
		for ( i=0; i<SDL_TABLESIZE(VK_keymap); ++i )
			VK_keymap[i] = SDLK_UNKNOWN;

		VK_keymap[VK_BACK] = SDLK_BACKSPACE;
		VK_keymap[VK_TAB] = SDLK_TAB;
		VK_keymap[VK_CLEAR] = SDLK_CLEAR;
		VK_keymap[VK_RETURN] = SDLK_RETURN;
		VK_keymap[VK_PAUSE] = SDLK_PAUSE;
		VK_keymap[VK_ESCAPE] = SDLK_ESCAPE;
		VK_keymap[VK_SPACE] = SDLK_SPACE;
		VK_keymap[VK_APOSTROPHE] = SDLK_QUOTE;
		VK_keymap[VK_COMMA] = SDLK_COMMA;
		VK_keymap[VK_MINUS] = SDLK_MINUS;
		VK_keymap[VK_PERIOD] = SDLK_PERIOD;
		VK_keymap[VK_SLASH] = SDLK_SLASH;
		VK_keymap[VK_0] = SDLK_0;
		VK_keymap[VK_1] = SDLK_1;
		VK_keymap[VK_2] = SDLK_2;
		VK_keymap[VK_3] = SDLK_3;
		VK_keymap[VK_4] = SDLK_4;
		VK_keymap[VK_5] = SDLK_5;
		VK_keymap[VK_6] = SDLK_6;
		VK_keymap[VK_7] = SDLK_7;
		VK_keymap[VK_8] = SDLK_8;
		VK_keymap[VK_9] = SDLK_9;
		VK_keymap[VK_SEMICOLON] = SDLK_SEMICOLON;
		VK_keymap[VK_EQUALS] = SDLK_EQUALS;
		VK_keymap[VK_LBRACKET] = SDLK_LEFTBRACKET;
		VK_keymap[VK_BACKSLASH] = SDLK_BACKSLASH;
		VK_keymap[VK_RBRACKET] = SDLK_RIGHTBRACKET;
		VK_keymap[VK_GRAVE] = SDLK_BACKQUOTE;
		VK_keymap[VK_BACKTICK] = SDLK_BACKQUOTE;
		VK_keymap[VK_A] = SDLK_a;
		VK_keymap[VK_B] = SDLK_b;
		VK_keymap[VK_C] = SDLK_c;
		VK_keymap[VK_D] = SDLK_d;
		VK_keymap[VK_E] = SDLK_e;
		VK_keymap[VK_F] = SDLK_f;
		VK_keymap[VK_G] = SDLK_g;
		VK_keymap[VK_H] = SDLK_h;
		VK_keymap[VK_I] = SDLK_i;
		VK_keymap[VK_J] = SDLK_j;
		VK_keymap[VK_K] = SDLK_k;
		VK_keymap[VK_L] = SDLK_l;
		VK_keymap[VK_M] = SDLK_m;
		VK_keymap[VK_N] = SDLK_n;
		VK_keymap[VK_O] = SDLK_o;
		VK_keymap[VK_P] = SDLK_p;
		VK_keymap[VK_Q] = SDLK_q;
		VK_keymap[VK_R] = SDLK_r;
		VK_keymap[VK_S] = SDLK_s;
		VK_keymap[VK_T] = SDLK_t;
		VK_keymap[VK_U] = SDLK_u;
		VK_keymap[VK_V] = SDLK_v;
		VK_keymap[VK_W] = SDLK_w;
		VK_keymap[VK_X] = SDLK_x;
		VK_keymap[VK_Y] = SDLK_y;
		VK_keymap[VK_Z] = SDLK_z;
		VK_keymap[VK_DELETE] = SDLK_DELETE;

		VK_keymap[VK_NUMPAD0] = SDLK_KP0;
		VK_keymap[VK_NUMPAD1] = SDLK_KP1;
		VK_keymap[VK_NUMPAD2] = SDLK_KP2;
		VK_keymap[VK_NUMPAD3] = SDLK_KP3;
		VK_keymap[VK_NUMPAD4] = SDLK_KP4;
		VK_keymap[VK_NUMPAD5] = SDLK_KP5;
		VK_keymap[VK_NUMPAD6] = SDLK_KP6;
		VK_keymap[VK_NUMPAD7] = SDLK_KP7;
		VK_keymap[VK_NUMPAD8] = SDLK_KP8;
		VK_keymap[VK_NUMPAD9] = SDLK_KP9;
		VK_keymap[VK_DECIMAL] = SDLK_KP_PERIOD;
		VK_keymap[VK_DIVIDE] = SDLK_KP_DIVIDE;
		VK_keymap[VK_MULTIPLY] = SDLK_KP_MULTIPLY;
		VK_keymap[VK_SUBTRACT] = SDLK_KP_MINUS;
		VK_keymap[VK_ADD] = SDLK_KP_PLUS;

		VK_keymap[VK_UP] = SDLK_UP;
		VK_keymap[VK_DOWN] = SDLK_DOWN;
		VK_keymap[VK_RIGHT] = SDLK_RIGHT;
		VK_keymap[VK_LEFT] = SDLK_LEFT;
		VK_keymap[VK_INSERT] = SDLK_INSERT;
		VK_keymap[VK_HOME] = SDLK_HOME;
		VK_keymap[VK_END] = SDLK_END;
		VK_keymap[VK_PRIOR] = SDLK_PAGEUP;
		VK_keymap[VK_NEXT] = SDLK_PAGEDOWN;

		VK_keymap[VK_F1] = SDLK_F1;
		VK_keymap[VK_F2] = SDLK_F2;
		VK_keymap[VK_F3] = SDLK_F3;
		VK_keymap[VK_F4] = SDLK_F4;
		VK_keymap[VK_F5] = SDLK_F5;
		VK_keymap[VK_F6] = SDLK_F6;
		VK_keymap[VK_F7] = SDLK_F7;
		VK_keymap[VK_F8] = SDLK_F8;
		VK_keymap[VK_F9] = SDLK_F9;
		VK_keymap[VK_F10] = SDLK_F10;
		VK_keymap[VK_F11] = SDLK_F11;
		VK_keymap[VK_F12] = SDLK_F12;
		VK_keymap[VK_F13] = SDLK_F13;
		VK_keymap[VK_F14] = SDLK_F14;
		VK_keymap[VK_F15] = SDLK_F15;

		VK_keymap[VK_NUMLOCK] = SDLK_NUMLOCK;
		VK_keymap[VK_CAPITAL] = SDLK_CAPSLOCK;
		VK_keymap[VK_SCROLL] = SDLK_SCROLLOCK;
		VK_keymap[VK_RSHIFT] = SDLK_RSHIFT;
		VK_keymap[VK_LSHIFT] = SDLK_LSHIFT;
		VK_keymap[VK_RCONTROL] = SDLK_RCTRL;
		VK_keymap[VK_LCONTROL] = SDLK_LCTRL;
		VK_keymap[VK_RMENU] = SDLK_RALT;
		VK_keymap[VK_LMENU] = SDLK_LALT;
		VK_keymap[VK_RWIN] = SDLK_RSUPER;
		VK_keymap[VK_LWIN] = SDLK_LSUPER;

		VK_keymap[VK_HELP] = SDLK_HELP;
#ifdef VK_PRINT
		VK_keymap[VK_PRINT] = SDLK_PRINT;
#endif
		VK_keymap[VK_SNAPSHOT] = SDLK_PRINT;
		VK_keymap[VK_CANCEL] = SDLK_BREAK;
		VK_keymap[VK_APPS] = SDLK_MENU;

		VK_keymap[VK_SHIFT] = SDLK_LSHIFT;
		VK_keymap[VK_CONTROL] = SDLK_LCTRL;
		VK_keymap[VK_MENU   ] = SDLK_LALT;

	}


} // end namespace