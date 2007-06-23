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
#include "luafusion/FusionEngine.h"
extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
}

class MyThread : public Fusion::Thread {
public:
	MyThread() : myEngine(NULL)	{ }
	
	virtual Fusion::ResultType execute()
	{
		myEngine = Fusion::Engine::createEngine();
		myEngine->ref();
		
		CFBundleRef bundle = CFBundleGetBundleWithIdentifier(CFSTR("org.emma3d.emma"));
		CFURLRef url = CFBundleCopyResourceURL(bundle, CFSTR("standalone"), CFSTR("lua"), NULL);
		CFStringRef filepath = CFURLCopyFileSystemPath(url, kCFURLPOSIXPathStyle);
		char filename[PATH_MAX+1];
		CFStringGetCString(filepath, filename, PATH_MAX, kCFStringEncodingUTF8);		
        CFRelease(url);
        CFRelease(filepath);

		Fusion::Value retval;
		myEngine->load(filename, retval, Fusion::Value(), "standalone.lua");

		printf("Return value='%s'\n", retval.getString().getString());
		myEngine->unref();
		return Fusion::OK;
	}
	
private:
	Fusion::Engine *myEngine;
};

static Fusion::Vector<MyThread> mygThreads;

static OSStatus        AppEventHandler( EventHandlerCallRef inCaller, EventRef inEvent, void* inRefcon );
static OSStatus        HandleNew();
static OSStatus        WindowEventHandler( EventHandlerCallRef inCaller, EventRef inEvent, void* inRefcon );

static IBNibRef        sNibRef;

static Fusion::Engine*	mygEngine = NULL;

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
static int
handleEvent(lua_State* L)
{
	/*
	if not event.pressed then
		if (event.command and event.char == "r") or event.char == "\18" then
			return 1
		elseif (event.command and event.char == "o") or event.char == "\15" then
			return 2
		elseif (event.command and event.char == "q") or event.char == "\17" then
			return -1
		end
	end
	return 0
	*/
	return 0;
}

static OSStatus
HandleNew()
{
	// toss any old instances of the engine
	if (mygEngine != NULL)
		mygEngine->unref();
	mygEngine = NULL;
	
	// get the requested filename
	Fusion::String filename;
	const char* types[] =	{
								"Emma Files (.lua,.luc,.ema,.xma)",
								"*.lua;*.luc;*.ema;*.xma",
								"All Files (*.*)",
								";*.*"
							};
							
	if (!Fusion::Basic::openFileDialog(filename, types))
		return noErr;
	
	// create the engine
	mygEngine = Fusion::Engine::createEngine();
	mygEngine->ref();
	
	// load the file
	Fusion::Value retval;
	mygEngine->load(filename, retval, Fusion::Value(), filename);

	// if the return value is a file, execute it
	if (retval.isCallable()) {
		Fusion::Value root = retval.callValue();

		Fusion::Value system = mygEngine->getGlobal().getProperty("System");
		if (!system.isUndefined()) {
			system.callProperty("registerEventHandler", system, Fusion::String("BUTTON"), Fusion::Value(handleEvent));
			Fusion::Value rc = system.callProperty("run", system, root);
			
			/*
			if (rc == -1 or rc == nil) then
				break
			elseif (rc == 2) then
				filename = nil
			elseif (rc ~= 1) then
				log("ERROR", "sa    ", "Unexpected return code '", rc, "'")
				break
			end
			*/

			printf("Return value='%d'\n", rc.getInt32());
		}
		else
			printf("No System object found\n");
	}
	else
		printf("Loaded object not callable\n");
		
	mygEngine->unref();
	return Fusion::OK;
}
