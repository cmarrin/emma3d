//
//  main.c
//  standalone
//
//  Created by Chris Marrin on 6/10/07.
//  Copyright __MyCompanyName__ 2007. All rights reserved.
//

#include "luafusion/FusionEngine.h"

int main(int argc, char* argv[])
{
	Fusion::Engine *engine = Fusion::Engine::createEngine();
	engine->ref();
	
	CFBundleRef bundle = CFBundleGetBundleWithIdentifier(CFSTR("org.emma3d.emma"));
	CFURLRef url = CFBundleCopyResourceURL(bundle, CFSTR("standalone"), CFSTR("lua"), NULL);
	CFStringRef filepath = CFURLCopyFileSystemPath(url, kCFURLPOSIXPathStyle);
	char filename[PATH_MAX+1];
	CFStringGetCString(filepath, filename, PATH_MAX, kCFStringEncodingUTF8);		
	CFRelease(url);
	CFRelease(filepath);

	Fusion::Value retval;
	engine->load(filename, retval, Fusion::Value(), "standalone.lua");

	printf("Return value='%s'\n", retval.getString().getString());
	engine->unref();
	return 0;
}
