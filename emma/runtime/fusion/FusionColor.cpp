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

#include "FusionColor.h"

using namespace Fusion;

ResultType
Color::finalizeClass()
{
	return OK;
}

ResultType
Color::initializeClass()
{
	registerStaticFunction("RGB", &Color::_RGB);
	registerStaticFunction("RGBA", &Color::_RGBA);
	registerStaticFunction("fRGB", &Color::fRGB);
	registerStaticFunction("fRGBA", &Color::fRGBA);
	registerStaticFunction("sRGB", &Color::sRGB);
	registerStaticFunction("sRGBA", &Color::sRGBA);

	// set color constants
	setProperty("aliceblue", sRGB("0xF0F8FF"));
	setProperty("antiquewhite", sRGB("0xFAEBD7"));
	setProperty("aqua", sRGB("0x00FFFF"));
	setProperty("aquamarine", sRGB("0x7FFFD4"));
	setProperty("azure", sRGB("0xF0FFFF"));
	setProperty("beige", sRGB("0xF5F5DC"));
	setProperty("bisque", sRGB("0xFFE4C4"));
	setProperty("black", sRGB("0x000000"));
	setProperty("blanchedalmond", sRGB("0xFFEBCD"));
	setProperty("blue", sRGB("0x0000FF"));
	setProperty("blueviolet", sRGB("0x8A2BE2"));
	setProperty("brown", sRGB("0xA52A2A"));
	setProperty("burlywood", sRGB("0xDEB887"));
	setProperty("cadetblue", sRGB("0x5F9EA0"));
	setProperty("chartreuse", sRGB("0x7FFF00"));
	setProperty("chocolate", sRGB("0xD2691E"));
	setProperty("coral", sRGB("0xFF7F50"));
	setProperty("cornflowerblue", sRGB("0x6495ED"));
	setProperty("cornsilk", sRGB("0xFFF8DC"));
	setProperty("crimson", sRGB("0xDC1436"));
	setProperty("cyan", sRGB("0x00FFFF"));
	setProperty("darkblue", sRGB("0x00008B"));
	setProperty("darkcyan", sRGB("0x008B8B"));
	setProperty("darkgoldenrod", sRGB("0xB8860B"));
	setProperty("darkgray", sRGB("0xA9A9A9"));
	setProperty("darkgreen", sRGB("0x006400"));
	setProperty("darkkhaki", sRGB("0xBDB76B"));
	setProperty("darkmagenta", sRGB("0x8B008B"));
	setProperty("darkolivegreen", sRGB("0x556B2F"));
	setProperty("darkorange", sRGB("0xFF8C00"));
	setProperty("darkorchid", sRGB("0x9932CC"));
	setProperty("darkred", sRGB("0x8B0000"));
	setProperty("darksalmon", sRGB("0xE9967A"));
	setProperty("darkseagreen", sRGB("0x8FBC8F"));
	setProperty("darkslateblue", sRGB("0x483D8B"));
	setProperty("darkslategray", sRGB("0x2F4F4F"));
	setProperty("darkturquoise", sRGB("0x00CED1"));
	setProperty("darkviolet", sRGB("0x9400D3"));
	setProperty("deeppink", sRGB("0xFF1493"));
	setProperty("deepskyblue", sRGB("0x00BFFF"));
	setProperty("dimgray", sRGB("0x696969"));
	setProperty("dodgerblue", sRGB("0x1E90FF"));
	setProperty("feldspar", sRGB("0xD19275"));
	setProperty("firebrick", sRGB("0xB22222"));
	setProperty("floralwhite", sRGB("0xFFFAF0"));
	setProperty("forestgreen", sRGB("0x228B22"));
	setProperty("fuchsia", sRGB("0xFF00FF"));
	setProperty("gainsboro", sRGB("0xDCDCDC"));
	setProperty("ghostwhite", sRGB("0xF8F8FF"));
	setProperty("gold", sRGB("0xFFD700"));
	setProperty("goldenrod", sRGB("0xDAA520"));
	setProperty("green", sRGB("0x008000"));
	setProperty("greenyellow", sRGB("0xADFF2F"));
	setProperty("honeydew", sRGB("0xF0FFF0"));
	setProperty("hotpink", sRGB("0xFF69B4"));
	setProperty("indianred", sRGB("0xCD5C5C"));
	setProperty("indigo", sRGB("0x4B0082"));
	setProperty("ivory", sRGB("0xFFFFF0"));
	setProperty("khaki", sRGB("0xF0E68C"));
	setProperty("lavender", sRGB("0xE6E6FA"));
	setProperty("lavenderblush", sRGB("0xFFF0F5"));
	setProperty("lawngreen", sRGB("0x7CFC00"));
	setProperty("lemonchiffon", sRGB("0xFFFACD"));
	setProperty("lightblue", sRGB("0xADD8E6"));
	setProperty("lightcoral", sRGB("0xF08080"));
	setProperty("lightcyan", sRGB("0xE0FFFF"));
	setProperty("lightgoldenrodyellow", sRGB("0xFAFAD2"));
	setProperty("lightgreen", sRGB("0x90EE90"));
	setProperty("lightgrey", sRGB("0xD3D3D3"));
	setProperty("lightpink", sRGB("0xFFB6C1"));
	setProperty("lightsalmon", sRGB("0xFFA07A"));
	setProperty("lightseagreen", sRGB("0x20B2AA"));
	setProperty("lightskyblue", sRGB("0x87CEFA"));
	setProperty("lightslategray", sRGB("0x778899"));
	setProperty("lightsteelblue", sRGB("0xB0C4DE"));
	setProperty("lightyellow", sRGB("0xFFFFE0"));
	setProperty("lime", sRGB("0x00FF00"));
	setProperty("limegreen", sRGB("0x32CD32"));
	setProperty("linen", sRGB("0xFAF0E6"));
	setProperty("magenta", sRGB("0xFF00FF"));
	setProperty("maroon", sRGB("0x800000"));
	setProperty("mediumaquamarine", sRGB("0x66CDAA"));
	setProperty("mediumblue", sRGB("0x0000CD"));
	setProperty("mediumorchid", sRGB("0xBA55D3"));
	setProperty("mediumpurple", sRGB("0x9370DB"));
	setProperty("mediumseagreen", sRGB("0x3CB371"));
	setProperty("mediumslateblue", sRGB("0x7B68EE"));
	setProperty("mediumspringgreen", sRGB("0x00FA9A"));
	setProperty("mediumturquoise", sRGB("0x48D1CC"));
	setProperty("mediumvioletred", sRGB("0xC71585"));
	setProperty("midnightblue", sRGB("0x191970"));
	setProperty("mintcream", sRGB("0xF5FFFA"));
	setProperty("mistyrose", sRGB("0xFFE4E1"));
	setProperty("moccasin", sRGB("0xFFE4B5"));
	setProperty("navajowhite", sRGB("0xFFDEAD"));
	setProperty("navy", sRGB("0x000080"));
	setProperty("oldlace", sRGB("0xFDF5E6"));
	setProperty("olive", sRGB("0x808000"));
	setProperty("olivedrab", sRGB("0x6B8E23"));
	setProperty("orange", sRGB("0xFFA500"));
	setProperty("orangered", sRGB("0xFF4500"));
	setProperty("orchid", sRGB("0xDA70D6"));
	setProperty("palegoldenrod", sRGB("0xEEE8AA"));
	setProperty("palegreen", sRGB("0x98FB98"));
	setProperty("paleturquoise", sRGB("0xAFEEEE"));
	setProperty("palevioletred", sRGB("0xDB7093"));
	setProperty("papayawhip", sRGB("0xFFEFD5"));
	setProperty("peachpuff", sRGB("0xFFDAB9"));
	setProperty("peru", sRGB("0xCD853F"));
	setProperty("pink", sRGB("0xFFC0CB"));
	setProperty("plum", sRGB("0xDDA0DD"));
	setProperty("powderblue", sRGB("0xB0E0E6"));
	setProperty("purple", sRGB("0x800080"));
	setProperty("red", sRGB("0xFF0000"));
	setProperty("rosybrown", sRGB("0xBC8F8F"));
	setProperty("royalblue", sRGB("0x4169E1"));
	setProperty("saddlebrown", sRGB("0x8B4513"));
	setProperty("salmon", sRGB("0xFA8072"));
	setProperty("sandybrown", sRGB("0xF4A460"));
	setProperty("seagreen", sRGB("0x2E8B57"));
	setProperty("seashell", sRGB("0xFFF5EE"));
	setProperty("sienna", sRGB("0xA0522D"));
	setProperty("silver", sRGB("0xC0C0C0"));
	setProperty("skyblue", sRGB("0x87CEEB"));
	setProperty("slateblue", sRGB("0x6A5ACD"));
	setProperty("slategray", sRGB("0x708090"));
	setProperty("snow", sRGB("0xFFFAFA"));
	setProperty("springgreen", sRGB("0x00FF7F"));
	setProperty("steelblue", sRGB("0x4682B4"));
	setProperty("tan", sRGB("0xD2B48C"));
	setProperty("teal", sRGB("0x008080"));
	setProperty("thistle", sRGB("0xD8BFD8"));
	setProperty("tomato", sRGB("0xFF6347"));
	setProperty("turquoise", sRGB("0x40E0D0"));
	setProperty("violet", sRGB("0xEE82EE"));
	setProperty("violetred", sRGB("0xD02090"));
	setProperty("wheat", sRGB("0xF5DEB3"));
	setProperty("white", sRGB("0xFFFFFF"));
	setProperty("whitesmoke", sRGB("0xF5F5F5"));
	setProperty("yellow", sRGB("0xFFFF00"));
	setProperty("yellowgreen", sRGB("0x9ACD32"));

	return OK;
}

int
Color::getIndex(lua_State* l)
{
	// Stack: self,key
	// Return: value
	Args args(l);

	if (args.isString(-1)) {
		String s = String(args.getString(-1));
		s = s.tolower();
		args.pushfenv(-2);			// obj,key,t
		args.push(s);				// obj,key,t,lckey
		args.pushTable(-2, true);	// obj,key,t,val
		if (!args.isNil(-1)) {
			args.insert(-4);		// val,obj,key,t
			args.pop(3);			// val
			return 1;
		}

		args.pop(2);
	}

	return Object::getIndex(l);
}

float
Color::sRGB(const String& s)
{
	uint32_t c = (uint32_t) s;
	c |= 0xff000000;
	return _convertHexToFloat(c);
}

float
Color::sRGBA(const String& s)
{
	uint32_t c = (uint32_t) s;
	return _convertHexToFloat(c);
}

