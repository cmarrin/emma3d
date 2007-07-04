//
//  main.c
//  standalone
//
//  Created by Chris Marrin on 6/10/07.
//  Copyright __MyCompanyName__ 2007. All rights reserved.
//

#include "luafusion/FusionEngine.h"
#include "luafusion/FusionBasic.h"

int main(int argc, char* argv[])
{
	Fusion::Engine *engine = Fusion::Engine::createEngine();
	engine->ref();
	
	Fusion::String filename = Fusion::Basic::getResourcePath("org.emma3d.emma", "standalone.lua");

	Fusion::Value retval;
	engine->load(filename, retval, Fusion::Value(), "standalone.lua");

	printf("Return value='%s'\n", retval.getString().getString());
	engine->unref();
	return 0;
}
