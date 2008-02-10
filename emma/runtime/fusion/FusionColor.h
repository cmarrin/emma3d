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

#include "Fusion.h"
#include "FusionObject.h"
#include "FusionColor3f.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Color
//
//  Holds color constants and function to make adding colors to Emma easier
//
//////////////////////////////////////////////////////////////////////////////

namespace Fusion {

	#ifdef CDK
	/// Color contains functions to create color values, as well as a set
	/// of color constants.
	///
	/// The color constants defined by default include:
	/// <p><table border="0">
	/// <tr><td>	aliceblue</td><td>sRGB("0xF0F8FF"); </td></tr>
	/// <tr><td>	antiquewhite</td><td>sRGB("0xFAEBD7"); </td></tr> 
	/// <tr><td>	aqua</td><td>sRGB("0x00FFFF"); </td></tr> 
	/// <tr><td>	aquamarine</td><td>sRGB("0x7FFFD4"); </td></tr> 
	/// <tr><td>	azure</td><td>sRGB("0xF0FFFF"); </td></tr> 
	/// <tr><td>	beige</td><td>sRGB("0xF5F5DC"); </td></tr> 	
	/// <tr><td>	bisque</td><td>sRGB("0xFFE4C4"); </td></tr> 
	/// <tr><td>	black</td><td>sRGB("0x000000"); </td></tr> 
	/// <tr><td>	blanchedalmond</td><td>sRGB("0xFFEBCD"); </td></tr> 	
	/// <tr><td>	blue</td><td>sRGB("0x0000FF"); </td></tr> 	
	/// <tr><td>	blueviolet</td><td>sRGB("0x8A2BE2"); </td></tr> 
	/// <tr><td>	brown</td><td>sRGB("0xA52A2A"); </td></tr> 		
	/// <tr><td>	burlywood</td><td>sRGB("0xDEB887"); </td></tr> 
	/// <tr><td>	cadetblue</td><td>sRGB("0x5F9EA0"); </td></tr> 		
	/// <tr><td>	chartreuse</td><td>sRGB("0x7FFF00"); </td></tr> 
	/// <tr><td>	chocolate</td><td>sRGB("0xD2691E"); </td></tr> 		
	/// <tr><td>	coral</td><td>sRGB("0xFF7F50"); </td></tr> 
	/// <tr><td>	cornflowerblue</td><td>sRGB("0x6495ED"); </td></tr> 		
	/// <tr><td>	cornsilk</td><td>sRGB("0xFFF8DC"); </td></tr> 
	/// <tr><td>	crimson</td><td>sRGB("0xDC1436"); </td></tr> 		
	/// <tr><td>	cyan</td><td>sRGB("0x00FFFF"); </td></tr> 
	/// <tr><td>	darkblue</td><td>sRGB("0x00008B"); </td></tr> 		
	/// <tr><td>	darkcyan</td><td>sRGB("0x008B8B"); </td></tr> 
	/// <tr><td>	darkgoldenrod</td><td>sRGB("0xB8860B"); </td></tr> 		
	/// <tr><td>	darkgray</td><td>sRGB("0xA9A9A9"); </td></tr> 
	/// <tr><td>	darkgreen</td><td>sRGB("0x006400"); </td></tr> 		
	/// <tr><td>	darkkhaki</td><td>sRGB("0xBDB76B"); </td></tr> 
	/// <tr><td>	darkmagenta</td><td>sRGB("0x8B008B"); </td></tr> 		
	/// <tr><td>	darkolivegreen</td><td>sRGB("0x556B2F"); </td></tr> 
	/// <tr><td>	darkorange</td><td>sRGB("0xFF8C00"); </td></tr> 		
	/// <tr><td>	darkorchid</td><td>sRGB("0x9932CC"); </td></tr> 
	/// <tr><td>	darkred</td><td>sRGB("0x8B0000"); </td></tr> 		
	/// <tr><td>	darksalmon</td><td>sRGB("0xE9967A"); </td></tr> 
	/// <tr><td>	darkseagreen</td><td>sRGB("0x8FBC8F"); </td></tr> 		
	/// <tr><td>	darkslateblue</td><td>sRGB("0x483D8B"); </td></tr> 
	/// <tr><td>	darkslategray</td><td>sRGB("0x2F4F4F"); </td></tr> 		
	/// <tr><td>	darkturquoise</td><td>sRGB("0x00CED1"); </td></tr> 
	/// <tr><td>	darkviolet</td><td>sRGB("0x9400D3"); </td></tr> 		
	/// <tr><td>	deeppink</td><td>sRGB("0xFF1493"); </td></tr> 
	/// <tr><td>	deepskyblue</td><td>sRGB("0x00BFFF"); </td></tr> 		
	/// <tr><td>	dimgray</td><td>sRGB("0x696969"); </td></tr> 
	/// <tr><td>	dodgerblue</td><td>sRGB("0x1E90FF"); </td></tr> 		
	/// <tr><td>	feldspar</td><td>sRGB("0xD19275"); </td></tr> 		
	/// <tr><td>	firebrick</td><td>sRGB("0xB22222"); </td></tr> 
	/// <tr><td>	floralwhite</td><td>sRGB("0xFFFAF0"); </td></tr> 		
	/// <tr><td>	forestgreen</td><td>sRGB("0x228B22"); </td></tr> 
	/// <tr><td>	fuchsia</td><td>sRGB("0xFF00FF"); </td></tr> 
	/// <tr><td>	gainsboro</td><td>sRGB("0xDCDCDC"); </td></tr> 		
	/// <tr><td>	ghostwhite</td><td>sRGB("0xF8F8FF"); </td></tr> 
	/// <tr><td>	gold</td><td>sRGB("0xFFD700"); </td></tr> 		
	/// <tr><td>	goldenrod</td><td>sRGB("0xDAA520"); </td></tr> 
	/// <tr><td>	green</td><td>sRGB("0x008000"); </td></tr> 		
	/// <tr><td>	greenyellow</td><td>sRGB("0xADFF2F"); </td></tr> 		
	/// <tr><td>	honeydew</td><td>sRGB("0xF0FFF0"); </td></tr> 
	/// <tr><td>	hotpink</td><td>sRGB("0xFF69B4"); </td></tr> 		
	/// <tr><td>	indianred</td><td>sRGB("0xCD5C5C"); </td></tr> 
	/// <tr><td>	indigo</td><td>sRGB("0x4B0082"); </td></tr> 		
	/// <tr><td>	ivory</td><td>sRGB("0xFFFFF0"); </td></tr> 
	/// <tr><td>	khaki</td><td>sRGB("0xF0E68C"); </td></tr> 		
	/// <tr><td>	lavender</td><td>sRGB("0xE6E6FA"); </td></tr> 
	/// <tr><td>	lavenderblush</td><td>sRGB("0xFFF0F5"); </td></tr> 		
	/// <tr><td>	lawngreen</td><td>sRGB("0x7CFC00"); </td></tr> 
	/// <tr><td>	lemonchiffon</td><td>sRGB("0xFFFACD"); </td></tr> 		
	/// <tr><td>	lightblue</td><td>sRGB("0xADD8E6"); </td></tr> 
	/// <tr><td>	lightcoral</td><td>sRGB("0xF08080"); </td></tr> 		
	/// <tr><td>	lightcyan</td><td>sRGB("0xE0FFFF"); </td></tr> 
	/// <tr><td>	lightgoldenrodyellow</td><td>sRGB("0xFAFAD2"); </td></tr> 		
	/// <tr><td>	lightgreen</td><td>sRGB("0x90EE90"); </td></tr> 
	/// <tr><td>	lightgrey</td><td>sRGB("0xD3D3D3"); </td></tr> 		
	/// <tr><td>	lightpink</td><td>sRGB("0xFFB6C1"); </td></tr> 
	/// <tr><td>	lightsalmon</td><td>sRGB("0xFFA07A"); </td></tr> 		
	/// <tr><td>	lightseagreen</td><td>sRGB("0x20B2AA"); </td></tr> 
	/// <tr><td>	lightskyblue</td><td>sRGB("0x87CEFA"); </td></tr> 		
	/// <tr><td>	lightslategray</td><td>sRGB("0x778899"); </td></tr> 
	/// <tr><td>	lightsteelblue</td><td>sRGB("0xB0C4DE"); </td></tr> 		
	/// <tr><td>	lightyellow</td><td>sRGB("0xFFFFE0"); </td></tr> 
	/// <tr><td>	lime</td><td>sRGB("0x00FF00"); </td></tr> 		
	/// <tr><td>	limegreen</td><td>sRGB("0x32CD32"); </td></tr> 		
	/// <tr><td>	linen</td><td>sRGB("0xFAF0E6"); </td></tr> 
	/// <tr><td>	magenta</td><td>sRGB("0xFF00FF"); </td></tr> 		
	/// <tr><td>	maroon</td><td>sRGB("0x800000"); </td></tr> 		
	/// <tr><td>	mediumaquamarine</td><td>sRGB("0x66CDAA"); </td></tr> 
	/// <tr><td>	mediumblue</td><td>sRGB("0x0000CD"); </td></tr> 		
	/// <tr><td>	mediumorchid</td><td>sRGB("0xBA55D3"); </td></tr> 
	/// <tr><td>	mediumpurple</td><td>sRGB("0x9370DB"); </td></tr> 		
	/// <tr><td>	mediumseagreen</td><td>sRGB("0x3CB371"); </td></tr> 
	/// <tr><td>	mediumslateblue</td><td>sRGB("0x7B68EE"); </td></tr> 		
	/// <tr><td>	mediumspringgreen</td><td>sRGB("0x00FA9A"); </td></tr> 
	/// <tr><td>	mediumturquoise</td><td>sRGB("0x48D1CC"); </td></tr> 		
	/// <tr><td>	mediumvioletred</td><td>sRGB("0xC71585"); </td></tr> 
	/// <tr><td>	midnightblue</td><td>sRGB("0x191970"); </td></tr> 		
	/// <tr><td>	mintcream</td><td>sRGB("0xF5FFFA"); </td></tr> 
	/// <tr><td>	mistyrose</td><td>sRGB("0xFFE4E1"); </td></tr> 		
	/// <tr><td>	moccasin</td><td>sRGB("0xFFE4B5"); </td></tr> 
	/// <tr><td>	navajowhite</td><td>sRGB("0xFFDEAD"); </td></tr> 		
	/// <tr><td>	navy</td><td>sRGB("0x000080"); </td></tr> 		
	/// <tr><td>	oldlace</td><td>sRGB("0xFDF5E6"); </td></tr> 
	/// <tr><td>	olive</td><td>sRGB("0x808000"); </td></tr> 		
	/// <tr><td>	olivedrab</td><td>sRGB("0x6B8E23"); </td></tr> 		
	/// <tr><td>	orange</td><td>sRGB("0xFFA500"); </td></tr> 
	/// <tr><td>	orangered</td><td>sRGB("0xFF4500"); </td></tr> 		
	/// <tr><td>	orchid</td><td>sRGB("0xDA70D6"); </td></tr> 
	/// <tr><td>	palegoldenrod</td><td>sRGB("0xEEE8AA"); </td></tr> 		
	/// <tr><td>	palegreen</td><td>sRGB("0x98FB98"); </td></tr> 
	/// <tr><td>	paleturquoise</td><td>sRGB("0xAFEEEE"); </td></tr> 		
	/// <tr><td>	palevioletred</td><td>sRGB("0xDB7093"); </td></tr> 
	/// <tr><td>	papayawhip</td><td>sRGB("0xFFEFD5"); </td></tr> 		
	/// <tr><td>	peachpuff</td><td>sRGB("0xFFDAB9"); </td></tr> 
	/// <tr><td>	peru</td><td>sRGB("0xCD853F"); </td></tr> 		
	/// <tr><td>	pink</td><td>sRGB("0xFFC0CB"); </td></tr> 
	/// <tr><td>	plum</td><td>sRGB("0xDDA0DD"); </td></tr> 		
	/// <tr><td>	powderblue</td><td>sRGB("0xB0E0E6"); </td></tr> 
	/// <tr><td>	purple</td><td>sRGB("0x800080"); </td></tr> 
	/// <tr><td>	red</td><td>sRGB("0xFF0000"); </td></tr> 
	/// <tr><td>	rosybrown</td><td>sRGB("0xBC8F8F"); </td></tr> 		
	/// <tr><td>	royalblue</td><td>sRGB("0x4169E1"); </td></tr> 
	/// <tr><td>	saddlebrown</td><td>sRGB("0x8B4513"); </td></tr> 		
	/// <tr><td>	salmon</td><td>sRGB("0xFA8072"); </td></tr> 
	/// <tr><td>	sandybrown</td><td>sRGB("0xF4A460"); </td></tr> 		
	/// <tr><td>	seagreen</td><td>sRGB("0x2E8B57"); </td></tr> 
	/// <tr><td>	seashell</td><td>sRGB("0xFFF5EE"); </td></tr> 		
	/// <tr><td>	sienna</td><td>sRGB("0xA0522D"); </td></tr> 
	/// <tr><td>	silver</td><td>sRGB("0xC0C0C0"); </td></tr> 
	/// <tr><td>	skyblue</td><td>sRGB("0x87CEEB"); </td></tr> 		
	/// <tr><td>	slateblue</td><td>sRGB("0x6A5ACD"); </td></tr> 
	/// <tr><td>	slategray</td><td>sRGB("0x708090"); </td></tr> 		
	/// <tr><td>	snow</td><td>sRGB("0xFFFAFA"); </td></tr> 
	/// <tr><td>	springgreen</td><td>sRGB("0x00FF7F"); </td></tr> 		
	/// <tr><td>	steelblue</td><td>sRGB("0x4682B4"); </td></tr> 
	/// <tr><td>	tan</td><td>sRGB("0xD2B48C"); </td></tr> 		
	/// <tr><td>	teal</td><td>sRGB("0x008080"); </td></tr> 		
	/// <tr><td>	thistle</td><td>sRGB("0xD8BFD8"); </td></tr> 
	/// <tr><td>	tomato</td><td>sRGB("0xFF6347"); </td></tr> 		
	/// <tr><td>	turquoise</td><td>sRGB("0x40E0D0"); </td></tr> 
	/// <tr><td>	violet</td><td>sRGB("0xEE82EE"); </td></tr> 
	/// <tr><td>	violetred</td><td>sRGB("0xD02090"); </td></tr> 
	/// <tr><td>	wheat</td><td>sRGB("0xF5DEB3"); </td></tr> 
	/// <tr><td>	white</td><td>sRGB("0xFFFFFF"); </td></tr> 
	/// <tr><td>	whitesmoke</td><td>sRGB("0xF5F5F5"); </td></tr> 		
	/// <tr><td>	yellow</td><td>sRGB("0xFFFF00"); </td></tr> 
	/// <tr><td>	yellowgreen</td><td>sRGB("0x9ACD32"); </td></tr>
	/// </table>
	#endif //CDK

	#ifdef SDK
	/// Color contains functions to create color values and a set
	/// of color contants
	/// @remarks Base class Object
	/// @author Chris Marrin @date 7/13/2005
	#endif // SDK

	class Color : public Fusion::Object {
	protected:
		FUSION_EXPORT Color()	{ }
		FUSION_EXPORT virtual ~Color()	{ }

	public:
		DECLARE_CLASS(Color, Object);

		FUSION_EXPORT virtual int		getIndex(lua_State* l);

		// color functions

		/// Return a 32 bit value representing the passed RGB color
		/// Value contains the ARGB values at 4 8 bit values from 0 to 255.
		/// Returns a float which gives a value color when placed in a MFFloat
		/// array (for instance, the vertex field of Mesh). Alpha is set to 255.
		static float _RGB(int32_t r, int32_t g, int32_t b) { return _RGBA(r,g,b,255); }

		/// This function behaves the same as RGB, except that alpha is set to the passed value rather than 255.
		static float _RGBA(int32_t r, int32_t g, int32_t b, int32_t a)
		{
			if (r < 0) r = 0; else if (r > 255) r = 255;
			if (g < 0) g = 0; else if (g > 255) g = 255;
			if (b < 0) b = 0; else if (b > 255) b = 255;
			if (a < 0) a = 0; else if (a > 255) a = 255;
			return _convertHexToFloat(a<<24 | r<<16 | g<<8 | b);
		}

		/// This function behaves the same as RGB except that the values are floating
		/// point, between 0 and 1.
		static float fRGB(float r, float g, float b) { return fRGBA(r,g,b,1); }

		/// This function behaves the same as fRGB except that the alpha is set to the passed value rather than 255
		static float fRGBA(float r, float g, float b, float a)
		{
			if (r < 0) r = 0; else if (r > 1) r = 1;
			if (g < 0) g = 0; else if (g > 1) g = 1;
			if (b < 0) b = 0; else if (b > 1) b = 1;
			if (a < 0) a = 0; else if (a > 1) a = 1;
			uint32_t ir = (uint32_t) (r*255);
			uint32_t ig = (uint32_t) (g*255);
			uint32_t ib = (uint32_t) (b*255);
			uint32_t ia = (uint32_t) (a*255);
			return _convertHexToFloat(ia<<24 | ir<<16 | ig<<8 | ib);
		}

		/// This function converts the passed string into a 32 bit integer 
		/// representing a color value. The string can be in any of the 
		/// numeric format supported in the Emma file format. The upper 8 bits
		/// of the number are set to 0xff, representing an alpha value of 255.
		/// Returns a float which gives a value color when placed in a MFFloat
		/// array (for instance, the vertex field of Mesh). Alpha is set to 255.
		static float sRGB(const Fusion::String& s);

		/// This function behaves the same as sRGB, except that the upper 8 bits are
		/// left unmodified, allowing an alpha value to be included.
		static float sRGBA(const Fusion::String& s);

	private:
		static float _convertHexToFloat(uint32_t c)	{ return *((float*) &c);	}
		Fusion::Color3f myValue;
	};

} // end namespace Emma

