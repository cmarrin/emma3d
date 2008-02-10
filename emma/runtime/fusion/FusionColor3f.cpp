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

#include <math.h>
#include "FusionColor3f.h"
#include "FusionArgs.h"

using namespace Fusion;

#define CLAMP(v)    (((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))

//
// Default constructor. Defined here to reduce warnings.
//

Color3f::Color3f()
{
}

//
// Sets value of vector from 3 individual hsv components
//
Color3f &
Color3f::setHSVValue(float hue, float sat, float val)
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
	case 0: myVec[0] = CLAMP(val); myVec[1] = CLAMP(t);   myVec[2] = CLAMP(p);   break;
	case 1: myVec[0] = CLAMP(q);   myVec[1] = CLAMP(val); myVec[2] = CLAMP(p);   break;
	case 2: myVec[0] = CLAMP(p);   myVec[1] = CLAMP(val); myVec[2] = CLAMP(t);   break;
	case 3: myVec[0] = CLAMP(p);   myVec[1] = CLAMP(q);   myVec[2] = CLAMP(val); break;
	case 4: myVec[0] = CLAMP(t);   myVec[1] = CLAMP(p);   myVec[2] = CLAMP(val); break;
	case 5: myVec[0] = CLAMP(val); myVec[1] = CLAMP(p);   myVec[2] = CLAMP(q);   break;
    }

    return (*this);
}

//
// Returns 3 individual hsv components
//
void
Color3f::getHSVValue(float* hsv, const float* rgb)
{
    float max,min;
    
    max = (rgb[0] > rgb[1]) ? ((rgb[0] > rgb[2]) ? rgb[0] : rgb[2]) : ((rgb[1] > rgb[2]) ? rgb[1] : rgb[2]);
    min = (rgb[0] < rgb[1]) ? ((rgb[0] < rgb[2]) ? rgb[0] : rgb[2]) : ((rgb[1] < rgb[2]) ? rgb[1] : rgb[2]);
    
    // brightness
    hsv[2] = max;
    
    // saturation
	hsv[1] = (max != 0.0f) ? ((max-min)/max) : 0.0f;
    
    // finally the hue
    if (hsv[1] != 0.0f) {
    	float h;
	
		if (rgb[0]  ==  max) 
			h = (rgb[1] - rgb[2]) / (max-min);
		else if (rgb[1]  ==  max)
			h = 2.0f + (rgb[2] - rgb[0]) / (max-min);
		else
			h = 4.0f + (rgb[0] - rgb[1]) / (max-min);
		if (h < 0.0f)
			h += 6.0f;
		hsv[0] = h/6.0f;
    }
    else
    	hsv[0] = 0.0f;
}

//========== Lua Support ==========

static int
__gethsv(lua_State* L)
{
	Args args(L);
	Color3f* c = (Color3f*) args.getUserData(-1);
	if (c == NULL)
		return 0;

	float h,s,v;
	c->getHSVValue(h,s,v);
	args.push(h);
	args.push(s);
	args.push(v);
	return 3;
}

static int
__sethsv(lua_State* L)
{
	// stack: obj,h,s,v
	Args args(L);
	Color3f* c = (Color3f*) args.getUserData(-4);
	if (c == NULL) {
		args.push("invalid arguments for sethsv");
		args.error();
		return 0;
	}

	float h = (float) args[-3].getNumber();
	float s = (float) args[-2].getNumber();
	float v = (float) args[-1].getNumber();

	if (IS_NAN(h) || IS_NAN(s) || IS_NAN(v)) {
		args.push("invalid arguments for sethsv");
		args.error();
		return 0;
	}

	c->setHSVValue(h,s,v);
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
	}
	else if (args.isNumber(-1))
		i = (int) args.getNumber(-1);

	if (i > 2) {
		args.push("index out of range for Color3f");
		args.error();
		return 0;
	}

	if (i < 0) {
		// look in the metatable
		args.pushProperty("__Color3f_mt");
		args.dup(-2);
		args.pushTable(-2, true);
	}
	else {
		Color3f* c = (Color3f*) args.getUserData(-2);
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
	}
	else if (args.isNumber(-2))
		i = (int) args.getNumber(-2);

	if (i > 2) {
		args.push("index out of range for Color3f");
		args.error();
		return 0;
	}

	if (i < 0) {
		args.push("invalid property for Color3f");
		args.error();
	}
	else {
		Color3f* c = (Color3f*) args.getUserData(-3);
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

static int __call(lua_State* L) { Args args(L); Color3f::create(args, args.getNum()-1); return 1; }

static int __tostring(lua_State* L)
{
	Args args(L);
	Color3f* c = (Color3f*) args.getUserData(1);
	if (c == NULL)
		return 0;
	args.push(Value(*c).getString());
	return 1;
}

static void
__setargs(Args& args, int32_t nargs)
{
	// stack:	obj
	//			Color3f,obj
	//			number,number,number,obj
	Color3f c;

	switch(nargs) {
		case 0:
		case 1: return;
		case 2:
			args[-2].getValue(c);
			break;
		default:
			if (nargs <= 1 || nargs == 3) {
				args.push("invalid number of initializers for Color3f");
				args.error();
			}
			else {
				c.setValue((float) args[-4].getNumber(), (float) args[-3].getNumber(), (float) args[-2].getNumber());
			}
			break;
	}

	Color3f* cc = (Color3f*) args.getUserData(-1);
	if (cc != NULL)
		*cc = c;
	Value obj = args[-1];
	args.pop(nargs);
	args.push(obj);
}

void
Color3f::create(Args& args, int32_t nargs)
{
	args.createUserData(sizeof(Color3f));
	args.pushProperty("__Color3f_mt");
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
		args.push(__gethsv);
		args.setProperty("gethsv", -2);
		args.push(__sethsv);
		args.setProperty("sethsv", -2);
		args.push(__concat);
		args.setProperty("__concat", -2);
		args.push(__tostring);
		args.setProperty("__tostring", -2);

		// get the type from Value
		Color3f v;
		Value val(v);
		args.push(Value((int32_t) val.getType()));
		args.setProperty(-1, -2);
		args.dup(-1);
		args.setProperty("__Color3f_mt");
	}

	args.setMetatable(-2);
	__setargs(args, nargs+1);
}


