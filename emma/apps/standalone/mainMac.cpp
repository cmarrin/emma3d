//
//  main.c
//  standalone
//
//  Created by Chris Marrin on 6/10/07.
//  Copyright __MyCompanyName__ 2007. All rights reserved.
//

#include <Carbon/Carbon.h>

#define MACOS
#include "luafusion/FusionThread.h"
extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
}

class MyThread : public Fusion::Thread {
public:
	MyThread() : myState(NULL)	{ }
	
	virtual Fusion::ResultType execute()
	{
		myState = lua_open();
		
		// init the std libs
		lua_gc(myState, LUA_GCSTOP, 0);  /* stop collector during initialization */
		luaL_openlibs(myState);  /* open libraries */
		lua_gc(myState, LUA_GCRESTART, 0);
			
		CFBundleRef bundle = CFBundleGetBundleWithIdentifier(CFSTR("org.emma3d.emma"));
		CFURLRef url = CFBundleCopyResourceURL(bundle, CFSTR("standalone"), CFSTR("lua"), NULL);
		CFStringRef filepath = CFURLCopyFileSystemPath(url, kCFURLPOSIXPathStyle);
		char filename[PATH_MAX+1];
		CFStringGetCString(filepath, filename, PATH_MAX, kCFStringEncodingUTF8);		
        CFRelease(url);
        CFRelease(filepath);

		int status = luaL_loadfile(myState, filename);
		if (status == 0)
			status = lua_pcall(myState, 0, 0, 0);
		else
			printf("LOAD FAILED: %d\n", status);

		lua_close(myState);
		return Fusion::OK;
	}
	
private:
	lua_State *myState;
};

static Fusion::Vector<MyThread> mygThreads;

static OSStatus        AppEventHandler( EventHandlerCallRef inCaller, EventRef inEvent, void* inRefcon );
static OSStatus        HandleNew();
static OSStatus        WindowEventHandler( EventHandlerCallRef inCaller, EventRef inEvent, void* inRefcon );

static IBNibRef        sNibRef;

//--------------------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    OSStatus                    err;
    static const EventTypeSpec    kAppEvents[] =
    {
        { kEventClassCommand, kEventCommandProcess }
    };

    // Create a Nib reference, passing the name of the nib file (without the .nib extension).
    // CreateNibReference only searches into the application bundle.
    err = CreateNibReference( CFSTR("main"), &sNibRef );
    require_noerr( err, CantGetNibRef );
    
    // Once the nib reference is created, set the menu bar. "MainMenu" is the name of the menu bar
    // object. This name is set in InterfaceBuilder when the nib is created.
    err = SetMenuBarFromNib( sNibRef, CFSTR("MenuBar") );
    require_noerr( err, CantSetMenuBar );
    
    // Install our handler for common commands on the application target
    InstallApplicationEventHandler( NewEventHandlerUPP( AppEventHandler ),
                                    GetEventTypeCount( kAppEvents ), kAppEvents,
                                    0, NULL );
    
    // Create a new window. A full-fledged application would do this from an AppleEvent handler
    // for kAEOpenApplication.
    HandleNew();
    
    // Run the event loop
    RunApplicationEventLoop();

CantSetMenuBar:
CantGetNibRef:
    return err;
}

//--------------------------------------------------------------------------------------------
static OSStatus
AppEventHandler( EventHandlerCallRef inCaller, EventRef inEvent, void* inRefcon )
{
    OSStatus    result = eventNotHandledErr;
    
    switch ( GetEventClass( inEvent ) )
    {
        case kEventClassCommand:
        {
            HICommandExtended cmd;
            verify_noerr( GetEventParameter( inEvent, kEventParamDirectObject, typeHICommand, NULL, sizeof( cmd ), NULL, &cmd ) );
            
            switch ( GetEventKind( inEvent ) )
            {
                case kEventCommandProcess:
                    switch ( cmd.commandID )
                    {
                        case kHICommandNew:
                            result = HandleNew();
                            break;
                        case kHICommandOpen:
							printf("*** open ***\n");
                            break;
                        case kHICommandClose:
							printf("*** close ***\n");
                            break;
                        case kHICommandRevert:
							printf("*** reload ***\n");
                            break;
                        default:
                            break;
                    }
                    break;
            }
            break;
        }
            
        default:
            break;
    }
    
    return result;
}

//--------------------------------------------------------------------------------------------
static OSStatus
HandleNew()
{
	// launch standalone.lua here...
	MyThread& t = mygThreads.append();
	t.start();
	return noErr;
}
