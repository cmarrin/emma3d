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
#include "Gradient.h"
#include "Group.h"
#include "Material.h"
#include "Mesh.h"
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
		Fusion::Engine::getEngine()->getGlobal().setProperty("__emmacore", obj);
		Fusion::Engine::getEngine()->getGlobal().setProperty("System", obj);
		args.push(obj);
		return 1;
	}
}

Fusion::ResultType
emmacore::initializeClass()
{
	registerFunction("run", &emmacore::run);
	registerFunction("sendEvent", &emmacore::_sendEvent);
	registerFunction("registerEventHandler", &emmacore::_registerEventHandler);

	setProperty("Window", Window::getClassObject());
	setProperty("image", Image::getClassObject());	// alias for SVG
	setProperty("Image", Image::getClassObject());
	setProperty("Text", Text::getClassObject());
	setProperty("Timer", Timer::getClassObject());
	setProperty("Interpolator", Interpolator::getClassObject());
	
	setProperty("g", Group::getClassObject());							// alias for SVG
	setProperty("Group", Group::getClassObject());
	
	setProperty("path", Path::getClassObject());						// alias for SVG
	setProperty("Path", Path::getClassObject());
	
	setProperty("Mesh", Mesh::getClassObject());
	setProperty("Material", Material::getClassObject());
	
	setProperty("rect", SVGRect::getClassObject());						// alias for SVG
	setProperty("Rect", SVGRect::getClassObject());
	setProperty("circle", SVGCircle::getClassObject());					// alias for SVG
	setProperty("Circle", SVGCircle::getClassObject());
	setProperty("ellipse", SVGEllipse::getClassObject());				// alias for SVG
	setProperty("Ellipse", SVGEllipse::getClassObject());
	setProperty("line", SVGLine::getClassObject());						// alias for SVG
	setProperty("Line", SVGLine::getClassObject());
	setProperty("polyline", SVGPolyline::getClassObject());				// alias for SVG
	setProperty("Polyline", SVGPolyline::getClassObject());
	setProperty("polygon", SVGPolygon::getClassObject());				// alias for SVG
	setProperty("Polygon", SVGPolygon::getClassObject());
	setProperty("radialGradient", RadialGradient::getClassObject());	// alias for SVG
	setProperty("RadialGradient", RadialGradient::getClassObject());
	setProperty("linearGradient", LinearGradient::getClassObject());	// alias for SVG
	setProperty("LinearGradient", LinearGradient::getClassObject());
	setProperty("stop", Object::getClassObject());						// alias for SVG
	setProperty("Stop", Object::getClassObject());
	
	Fusion::Engine::getEngine()->getGlobal().setProperty("__windows", Fusion::Value::createTable());
	
	return Fusion::OK;
}

Fusion::ResultType
emmacore::finalizeClass()
{
	return Fusion::OK;
}

emmacore*
emmacore::getEmmaCore()
{
	return dynamic_cast<emmacore*>(Fusion::Engine::getEngine()->getGlobal().getProperty("__emmacore").getObject());
}

int
emmacore::run(Fusion::Args& args)
{
	// stack:root
	int32_t retval = 0;
	
	Fusion::Value windows = Fusion::Engine::getEngine()->getGlobal().getProperty("__windows");
	
	// if there are no windows, add one to the root
	if (windows.getNum() == 0) {
		Window* win = Window::create(0);
		Fusion::Value isSVG = getProperty("_isSVG");
		if (!isSVG.isUndefined() && isSVG.getBoolean())
			win->setProperty("backgroundColor", "1,1,1,1");
		
		// If the root node is renderable, just add that.
		// Otherwise add all the children of the root node
		// This deals with "unaware" files like SVG, which just
		// have an object as the root and all the children are
		// renderable.
		Fusion::Value root = args[2];
		if (root.isObject()) {
			RenderableNode* node = dynamic_cast<RenderableNode*>(root.getObject());
			if (node)
				win->addChild(root);
			else {
				uint32_t n = root.getObject()->getNumChildren();
				for (uint32_t j = 0; j < n; ++j)
					win->addChild(root.getObject()->getChild(j));
			}
		}
	}
	
	assert(windows.getNum() > 0);
	
	while (retval == 0) {
		retval = -1;
		for (uint32_t i = 1; i <= windows.getNum(); ++i) {
			Fusion::Value window = windows.getProperty(i);
			if (window.isObject() && window.hasProperty("run"))
				retval = window.callProperty("run", window).getInt32();
		}
	}
	
	// toss all the windows
	for (uint32_t i = 1; i <= windows.getNum(); ++i) {
		Fusion::Value window = windows.getProperty(i);
		window.callProperty("close", window);
		windows.setProperty(i, Fusion::Value());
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

void
emmacore::registerEventHandler(Event::EventType type, const Fusion::Value& func)
{
	int i = (int) type;
	if (i < 0) {
		getEngine()->log(Fusion::L_ERROR,"emcore", "invalid event type %d", i);
		return;
	}
	if (i >= (int) myEventList.getNum())
		myEventList.setNum(i+1);
	myEventList[i].append(func);
}

void
emmacore::_registerEventHandler(const Fusion::String& type, const Fusion::Value& func)
{
	registerEventHandler(Event::getEventTypeFromString(type), func);
}

int32_t
emmacore::processEvents(double ts)
{
	while (!myEventQueue.isEmpty()) {
		Event event = *(myEventQueue.get());
		myEventQueue.remove();
		//printf(">>> event: %s\n", event.getEventInfoString().getString());
		
		int t = (int) event.getType();
		if (t >= 0 && t < (int) myEventList.getNum() && myEventList[t].getNum() > 0) {
			// process events
			Fusion::Vector<Fusion::Value>& v = myEventList[t];
			
			for (uint32_t i = 0; i < v.getNum(); ++i) {
				int32_t ret = v[i].callValue(event.createEventTable()).getInt32();
				if (ret != 0)
					return ret;
			}
		}
	}
	return 0;
}

void
emmacore::_sendEvent(const Fusion::Value& event)
{
	Event e = Event::getEventFromTable(event);
	sendEvent(e);
}


