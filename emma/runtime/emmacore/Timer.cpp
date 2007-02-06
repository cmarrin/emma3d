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

#include "emmacore.h"
#include "Timer.h"
#include "luafusion/FusionEngine.h"
#include "luafusion/FusionDataStream.h"

Fusion::ResultType
Timer::initializeClass()
{
	registerFunction("handleEvent", &Timer::handleEvent);
	return Fusion::OK;
}

Fusion::ResultType
Timer::finalizeClass()
{
	return Fusion::OK;
}

Timer::Timer() : myLoop(false), myInterval(1)
{
}

Fusion::ResultType
Timer::initialize(int32_t nargs)
{
	Fusion::Object::initialize(nargs);
	
	Fusion::Args args(getEngine());
	emmacore::registerTimer(this);
	return Fusion::OK;
}

int
Timer::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("loop", -2))
			myLoop = args[-1].getBoolean();
		else if (args.isEqual("interval", -2))
			myInterval = args[-1].getNumber();
		else if (args.isEqual("onFraction", -2)) {
			// if we have a string, convert it into a function
			Fusion::Value f = args[-1];
			if (f.isString()) {
				if (f.getString().isEmpty())
					f.setValue();
				else
					f = createEventFunction(f.getString());
			}
			else if (!f.isCallable()) {
				f.setValue();
				getEngine()->log(Fusion::L_ERROR,"emcore ", "invalid value set for 'onFraction'");
			}
			
			setProperty("__onFraction", f);
			myOnFractionFunc = f;
		}
	}

	return Fusion::Object::setIndex(l);
}

void
Timer::handleEvent(double ts)
{
	// for now always handle as if loop is true
	double fraction = fmod(ts, myInterval) / myInterval;
	Fusion::Value val;
	
	if (myOnFractionFunc.isFunction()) {
		myOnFractionFunc.callValue(Fusion::Value(this), Fusion::Value(fraction));
	}
}
