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

#include <cmath>
#include "FusionColor4f.h"
#include "FusionArgs.h"

using namespace Fusion;

//
// Default constructor. Defined here to reduce warnings.
//

Color4f::Color4f()
{
}

//
// Sets value of vector from 3 individual hsv components
//
Color4f &
Color4f::setHSVAValue(float hue, float sat, float val, float alpha)
{
    float f,q,t,p;
    int i;
    
    if (hue == 1.0f)
	hue = 0.0f;
    else
	hue *= 6.0f;
    i = (int)(floor(hue));
    f = hue-i;
    p = val*(1.0f-sat);
    q = val*(1.0f-(sat*f));
    t = val*(1.0f-(sat*(1.0f-f)));
    switch (i) {
	case 0: myVec[0] = val; myVec[1] = t; myVec[2] = p; break;
	case 1: myVec[0] = q; myVec[1] = val; myVec[2] = p; break;
	case 2: myVec[0] = p; myVec[1] = val; myVec[2] = t; break;
	case 3: myVec[0] = p; myVec[1] = q; myVec[2] = val; break;
	case 4: myVec[0] = t; myVec[1] = p; myVec[2] = val; break;
	case 5: myVec[0] = val; myVec[1] = p; myVec[2] = q; break;
    }

    myVec[3] = alpha;

    return (*this);
}

//
// Returns 3 individual hsv components
//
void
Color4f::getHSVAValue(float &hue, float &sat, float &val, float &alpha) const
{
    float max,min;
    
    max = (myVec[0] > myVec[1]) ? 
	((myVec[0] > myVec[2]) ? myVec[0] : myVec[2]) : 
	((myVec[1] > myVec[2]) ? myVec[1] : myVec[2]);
    min = (myVec[0] < myVec[1]) ? 
	((myVec[0] < myVec[2]) ? myVec[0] : myVec[2]) : 
	((myVec[1] < myVec[2]) ? myVec[1] : myVec[2]);
    
    // brightness
    val = max;
    
    // saturation
    if (max != 0.0f) 
	sat = (max-min)/max;
    else
	sat = 0.0f;
    
    // finally the hue
    if (sat  !=  0.0f) {
    	float h;
	
	if (myVec[0]  ==  max) 
	    h = (myVec[1] - myVec[2]) / (max-min);
	else if (myVec[1]  ==  max)
	    h = 2.0f + (myVec[2] - myVec[0]) / (max-min);
	else
	    h = 4.0f + (myVec[0] - myVec[1]) / (max-min);
	if (h < 0.0f)
	    h += 6.0f;
	hue = h/6.0f;
    }
    else
    	hue = 0.0f;

    alpha = myVec[3];
}

//========== Lua Support ==========

static int
__gethsva(lua_State* L)
{
	Args args(L);
	Color4f* c = (Color4f*) args.getUserData(-1);
	if (c == NULL)
		return 0;

	float h,s,v,a;
	c->getHSVAValue(h,s,v,a);
	args.push(h);
	args.push(s);
	args.push(v);
	args.push(a);
	return 4;
}

static int
__sethsva(lua_State* L)
{
	// stack: obj,h,s,v,a
	Args args(L);
	Color4f* c = (Color4f*) args.getUserData(-5);
	if (c == NULL) {
		args.push("invalid arguments for sethsva");
		args.error();
		return 0;
	}

	float h = (float) args[-4].getNumber();
	float s = (float) args[-3].getNumber();
	float v = (float) args[-2].getNumber();
	float a = (float) args[-1].getNumber();

	if (IS_NAN(h) || IS_NAN(s) || IS_NAN(v) || IS_NAN(a)) {
		args.push("invalid arguments for sethsva");
		args.error();
		return 0;
	}

	c->setHSVAValue(h,s,v,a);
	return 0;
}

static int __index(lua_State* L)
{
	Args args(L);
	int i = -1;

	if (args.isString(-1)) {
		const char* prop = args.getString(-1);
		if (prop[0] == 'r' && prop[1] == '\0')
			i = 0;
		else if (prop[0] == 'g' && prop[1] == '\0')
			i = 1;
		else if (prop[0] == 'b' && prop[1] == '\0')
			i = 2;
		else if (prop[0] == 'a' && prop[1] == '\0')
			i = 3;
	}
	else if (args.isNumber(-1))
		i = (int) args.getNumber(-1);

	if (i > 3) {
		args.push("index out of range for Color4f");
		args.error();
		return 0;
	}

	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Color4f_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Color4f* c = (Color4f*) args.getUserData(-2);
		args.push((*c)[i]);
	}
	return 1;
}

static int __newindex(lua_State* L)
{
	Args args(L);
	int i = -1;

	if (args.isString(-2)) {
		const char* prop = args.getString(-2);
		if (prop[0] == 'r' && prop[1] == '\0')
			i = 0;
		else if (prop[0] == 'g' && prop[1] == '\0')
			i = 1;
		else if (prop[0] == 'b' && prop[1] == '\0')
			i = 2;
		else if (prop[0] == 'a' && prop[1] == '\0')
			i = 3;
	}
	else if (args.isNumber(-2))
		i = (int) args.getNumber(-2);

	if (i > 3) {
		args.push("index out of range for Color4f");
		args.error();
		return 0;
	}

	if (i < 0) {
		args.push("invalid property for Color4f");
		args.error();
	}
	else {
		Color4f* c = (Color4f*) args.getUserData(-3);
		(*c)[i] = (float) args[-1].getNumber();
	}
	return 0;
}

static int
__concat(lua_State* L)
{
	// convert both sides to strings
	Args args(L);
	String s = args[1].getString();
	s += args[2].getString();
	args.push(s);
	return 1;
}

static int __call(lua_State* L) { Args args(L); Color4f::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Color4f* c = (Color4f*) args.getUserData(1);
	if (c == NULL)
		return 0;
	args.push(Value(*c).getString());
	return 1;
}

static void
__setargs(Args& args, int32_t nargs)
{
	// stack:	obj
	//			Color4f,obj
	//			number,number,number,obj
	//			number,number,number,number,obj
	Color4f c;

	switch(nargs) {
		case 0:
		case 1: return;
		case 2:
			args[-2].getValue(c);
			break;
		case 4:
			c.setValue((float) args[-4].getNumber(), (float) args[-3].getNumber(), 
						(float) args[-2].getNumber(), 1);
			break;
		default:
			if (nargs <= 1 || nargs == 3) {
				args.push("invalid number of initializers for Color4f");
				args.error();
			}
			else {
				c.setValue((float) args[-5].getNumber(), (float) args[-4].getNumber(), 
							(float) args[-3].getNumber(), (float) args[-2].getNumber());
			}
			break;
	}

	Color4f* cc = (Color4f*) args.getUserData(-1);
	if (cc != NULL)
		*cc = c;
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Color4f::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Color4f));
	args.pushProperty("__Color4f_mt");
	if (args.isNil(-1)) {
		// create the metatable
		args.pop();
		args.createTable();
		args.push(__index);
		args.setProperty("__index", -2);
		args.push(__newindex);
		args.setProperty("__newindex", -2);
		args.push(__call);
		args.setProperty("__call", -2);
		args.push(__gethsva);
		args.setProperty("gethsva", -2);
		args.push(__sethsva);
		args.setProperty("sethsva", -2);
		args.push(__concat);
		args.setProperty("__concat", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);

		// get the type from Value
		Color4f v;
		Value val(v);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Color4f_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}


