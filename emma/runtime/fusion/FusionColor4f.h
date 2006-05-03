/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)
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

#include "Fusion.h"
#include "FusionVec4f.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Color4f
	//
	//  4D vector used to represent an RGBA color. Each component of the vector is 
	// a floating-point number between 0.0 and 1.0 .
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Color4f : public Vec4f {
	public:
		static void create(Args& args, int32_t nargs);

		// Default constructor
		Color4f();

		// Constructor given an BbVec4f
		Color4f(const Vec4f vec4f) { setValue(vec4f.getValue()); }

		// Constructor given an array of 4 components
		Color4f(const float rgba[4])				{ setValue(rgba); }

		// Constructor given 4 individual components
		Color4f(float r, float g, float b, float a)			{ setValue(r, g, b, a); }


		//
		// HSV routines. Those are 3 floats containing the Hue, Saturation and
		// Value (same as brightness) of the color.
		//

		// Sets value of color vector from 3 hsv components plus alpha
		Color4f &	setHSVAValue(float h, float s, float v, float a);

		// Sets value of color vector from array of 3 hsv components plus alpha
		Color4f &	setHSVAValue(const float hsva[4])
				{ return setHSVAValue(hsva[0], hsva[1], hsva[2], hsva[3]); }

		// Returns 3 individual hsv components plus alpha
		void	getHSVAValue(float &h, float &s, float &v, float &a) const;

		// Returns an array of 3 hsv components plus alpha
		void	getHSVAValue(float hsva[4]) const
 				{ getHSVAValue(hsva[0], hsva[1], hsva[2], hsva[3]); }

	};

}
