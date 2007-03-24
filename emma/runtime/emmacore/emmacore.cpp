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
#include "Window.h"
#include "Image.h"
#include "Group.h"
#include "Path.h"
#include "Text.h"
#include "Timer.h"
#include "Interpolator.h"
#include "FusionEngine.h"
#include "FusionArray.h"
#include "FusionArgs.h"

extern "C" {
	// Exported function
	FUSION_DIRECT_EXPORT int luaopen_emmacore (lua_State *L) {
		Fusion::Args args(L);
		Fusion::Object* obj = emmacore::getClassObject();
		args.push(obj);
		return 1;
	}
}

Fusion::ResultType
emmacore::initializeClass()
{
	registerStaticFunction("run", &emmacore::run);

	setProperty("Window", Window::getClassObject());
	setProperty("image", Image::getClassObject());	// alias for SVG
	setProperty("Image", Image::getClassObject());
	setProperty("Text", Text::getClassObject());
	setProperty("Timer", Timer::getClassObject());
	setProperty("Interpolator", Interpolator::getClassObject());
	
	setProperty("g", Group::getClassObject());		// alias for SVG
	setProperty("Group", Group::getClassObject());
	
	setProperty("path", Path::getClassObject());		// alias for SVG
	setProperty("Path", Path::getClassObject());
	
	setProperty("rect", SVGRect::getClassObject());		// alias for SVG
	setProperty("Rect", SVGRect::getClassObject());
	setProperty("circle", SVGCircle::getClassObject());		// alias for SVG
	setProperty("Circle", SVGCircle::getClassObject());
	setProperty("ellipse", SVGEllipse::getClassObject());		// alias for SVG
	setProperty("Ellipse", SVGEllipse::getClassObject());
	setProperty("line", SVGLine::getClassObject());		// alias for SVG
	setProperty("Line", SVGLine::getClassObject());
	setProperty("polyline", SVGPolyline::getClassObject());		// alias for SVG
	setProperty("Polyline", SVGPolyline::getClassObject());
	setProperty("polygon", SVGPolygon::getClassObject());		// alias for SVG
	setProperty("Polygon", SVGPolygon::getClassObject());
	
	Fusion::Engine::getEngine()->getGlobal().setProperty("__windows", Fusion::Value::createTable());
	Fusion::Engine::getEngine()->getGlobal().setProperty("run", getProperty("run"));
	
	return Fusion::OK;
}

Fusion::ResultType
emmacore::finalizeClass()
{
	return Fusion::OK;
}

int
emmacore::run(Fusion::Args& args)
{
	// stack:root
	Fusion::String retval = "NONE";
	
	Fusion::Value windows = Fusion::Engine::getEngine()->getGlobal().getProperty("__windows");
	
	// if there are no windows, add one to the root
	if (windows.getNum() == 0) {
		Window* win = Window::create(0);
		
		// now add all the children of the root node to the window
		Fusion::Value root = args[1];
		if (root.isObject()) {
			uint32_t n = root.getObject()->getNumChildren();
			for (uint32_t j = 0; j < n; ++j) {
				win->addChild(root.getObject()->getChild(j));
			}
		}
	}
	
	assert(windows.getNum() > 0);
	
	while (retval == "NONE") {
		retval = "QUIT";
		for (uint32_t i = 1; i <= windows.getNum(); ++i) {
			Fusion::Value window = windows.getProperty(i);
			if (window.isObject() && window.hasProperty("run"))
				retval = window.callProperty("run", window).getString();
		}
	}
	
	args.push(retval);
	return 1;
}

void
emmacore::registerTimer(Fusion::Object* timer)
{
	// for now list of times goes in global
	Fusion::Value global = Fusion::Engine::getEngine()->getGlobal();
	Fusion::Value array = global.getProperty("__timers");
	if (!array.isObject()) {
		array = Fusion::Array::create(0);
		global.setProperty("__timers", array);
	}
	
	array.callProperty("append", array, timer);
}

void
emmacore::callTimers(double ts)
{
	Fusion::Value global = Fusion::Engine::getEngine()->getGlobal();
	Fusion::Value array = global.getProperty("__timers");
	if (array.isNil())
		return;
		
	uint32_t n = array.getNum();
	for (uint32_t i = 0; i < n; ++i) {
		Fusion::Value val = array.getProperty(i);
		Timer* timer = dynamic_cast<Timer*>(val.getObject());
		if (timer != NULL)
			timer->handleEvent(ts);
		else {
			if (val.hasProperty("handleEvent"))
				val.callProperty("handleEvent", val, ts);
		}
	}
}


