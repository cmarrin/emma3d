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

#include <Carbon/Carbon.h>

#include "fusion/FusionEngine.h"
#include "fusion/FusionBasic.h"

//------------------------------------------------------------------------
OSStatus doAppQuit (EventHandlerCallRef nextHandler, EventRef theEvent, void* userData)
{
	Fusion::Engine* engine = static_cast<Fusion::Engine*>(userData);
	engine->setShouldQuit();
	return CallNextEventHandler (nextHandler, theEvent);
}

int main(int argc, char* argv[])
{
	Fusion::Engine *engine = Fusion::Engine::createEngine();
	engine->ref();
	
	// setup the app event handler
	EventTypeSpec eventType;
	eventType.eventClass = kEventClassApplication;
	eventType.eventKind = kEventAppQuit;
	EventHandlerUPP handlerUPP = NewEventHandlerUPP(doAppQuit);
	InstallApplicationEventHandler (handlerUPP, 1, &eventType, engine, nil);

	Fusion::String filename = Fusion::Basic::getResourcePath("org.emma3d.emma", "standalone.lua");

	Fusion::Value retval;
	engine->load(filename, retval, Fusion::Value(), "standalone.lua");

	printf("Return value='%s'\n", retval.getString().getString());
	engine->unref();
	QuitApplicationEventLoop();
	QuitApplicationEventLoop();
	exit(0);
}
