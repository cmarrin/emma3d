/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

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

//#include "vld.h"
#include "sdl.h"
#include "sdl_syswm.h" 

#include "Emma.h"
#include "FusionString.h"
#include "EmmaIBaseApp.h"
#include "EmmaIInstance.h"
#include "EmmaIWindow.h"
#include "FusionValue.h"
#include "EmmaEvent.h"
#include "EmmaEventHandler.h"
#include "FusionBasic.h"
#include "FusionDataStream.h"
#include "EmmaHttp.h"

#include "EmmaNormalGenerator.h"

#define DEFINED_WIDTH 1024
#define DEFINED_HEIGHT 768

using namespace Emma;
using namespace Fusion;

// SDL.h redefines main for some reason. Until we figure that out, get rid of it
#undef main

// handle the quit and some key events
class MyEventHandler : public EventHandler {
public:
	enum ReturnCode { NONE, QUIT, RELOAD, OPEN };

	MyEventHandler() : EventHandler(), myReturnCode(NONE)	{ }

	virtual bool		handleEvent(const Event& event)
	{
		if (event.getEvent().type == SDL_QUIT)
			myReturnCode = QUIT;
		else {
			if (event.getEvent().key.keysym.sym == SDLK_ESCAPE)
				myReturnCode = QUIT;
			else if (event.getEvent().key.keysym.sym == SDLK_r)
				myReturnCode = RELOAD;
			else if (event.getEvent().key.keysym.sym == SDLK_o)
				myReturnCode = OPEN;
			else {
				myReturnCode = NONE;
			}
		}

		return true;
	}

	ReturnCode getReturnCode()		{ return myReturnCode; }

private:
	ReturnCode myReturnCode;
};

class EmmaWindow : public IWindow {
public:
	// IWindow implementation
	virtual void * getHandle() { return myWindow; }

	virtual unsigned int getWidth() 
	{ 
		return myWidth; 
	}

	virtual unsigned int getHeight() 
	{ 
		return myHeight; 
	}

	void setWidth(unsigned int v) { myWidth = v; }
	void setHeight(unsigned int v) { myHeight = v; }

	EmmaWindow(void* wnd, unsigned int w, unsigned int h) : 
		myWindow(wnd), 
		myWidth(w), 
		myHeight(h)
	{
	}
	virtual ~EmmaWindow() {}
private:
	void *myWindow;
	unsigned int myWidth;
	unsigned int myHeight;
};

void
printUsage()
{
	//PRINT(T_COREERR, L"usage:emma <filename>\n");
}

int _main(Vector<String>&);

#if defined(WIN32) && defined(NDEBUG)
#include <shellapi.h>
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	int argc;
	LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

	Vector<String> args;
	args.setNum(argc);

	for (int i = 0; i < argc; ++i) {
		args[i] = String(argv[i]);
	}

	return _main(args);
}
#else
int main(int argc, char* argv[])
{
	/*
	{
		// test NormalGenerator
		NormalGenerator gen(true);
		gen.triangle(Vec3f(-1,-1,0), Vec3f(1,-1,0), Vec3f(1,1,0));
		gen.triangle(Vec3f(1,-1,0), Vec3f(1,-1,-1), Vec3f(1,1,0));
		gen.generate(1.6f);
		int num = gen.getNumNormals();
		printf("Found %d normals:\n", num);

		for (int i = 0; i < num; ++i) {
			Vec3f v = gen.getNormal(i);
			printf("    normal[%d] = (%g, %g, %g)\n", i, v[0], v[1], v[2]);
		}
	}
	*/

	Vector<String> args;
	args.setNum(argc);

	for (int i = 0; i < argc; ++i) {
		args[i] = String(argv[i]);
	}

	return _main(args);
}
#endif
int
_main(Vector<String>& args)
{
	IBaseApp* myEmmaBaseApp = NULL;
	IInstance* myEmmaInstance = NULL;

	// If the executable name is emmalua or the -c flag is
	// present this is the filter processing mode. That 
	// means we don't bring up any windows or the console,
	// and we use stdin as the input if no file name is 
	// specified.
	bool filterMode = false;

	if (args.getNum() > 0) {
		String rootname = args[0].resolveFileName("");
		int32_t i = rootname.last('/');
		if (i >= 0) {
			rootname = rootname.getSubString(i+1);
		}
		i = rootname.last('.');
		if (i > 0) {
			rootname = rootname.getSubString(0,i-1);
		}
		if (rootname == "emmalua") {
			filterMode = true;
		}
	}

	String filename, oldfilename;
	for (uint32_t i = 1; i < args.getNum(); ++i) {
		if (args[i][0] == '-') {
			if (args[i][1] == 'c')
				filterMode = true;
		}
		else {
			filename = args[i];
			break;
		}
	}

	EmmaWindow* myWindow = NULL;
	SDL_Surface* iconsurf = NULL;

	if (!filterMode) {
		//initialize SDL
		SDL_Init(SDL_INIT_VIDEO);
		// set the title bar
		SDL_WM_SetCaption("Emma", "Emma");
		iconsurf = SDL_LoadBMP("emmalogo.bmp");
		SDL_WM_SetIcon(iconsurf, NULL);
		SDL_SetVideoMode(DEFINED_WIDTH, DEFINED_HEIGHT, 0, SDL_RESIZABLE);
		static SDL_SysWMinfo pInfo;
		SDL_VERSION(&pInfo.version);
		SDL_GetWMInfo(&pInfo);

		// this window handle is for the parent window, not the client rectangle that
		// ogre will be rendering into...
		myWindow = new EmmaWindow(pInfo.window, DEFINED_WIDTH, DEFINED_HEIGHT );
	}

	myEmmaBaseApp = Emma::IBaseApp::createBaseApp("");
	if (filterMode) {
		Basic::setenv("$FILTER_MODE", "true");
	}
	assert(NULL!=myEmmaBaseApp);

	// handle command line options

	// get the filename to load
	bool istmpfile = false;

	if (filterMode && filename.isEmpty()) {
		// get the incoming file from stdin
		filename = String(tmpnam(NULL));
		istmpfile = true;

		// by default suffix is .ema
		filename += ".ema";
		FILE* out = fopen(String(filename).getString(), "wb");
		int c = getchar();
		while (c != EOF) {
			putc(c, out);
			c = getchar();
		}
		fclose(out);
	}

	while(1) {
		if (filename.isEmpty()) {
			char* filter[] = {
				"Emma Files (.lua,.luc,.ema,.xma,.mesh)",
				"*.lua;*.luc;*.ema;*.xma;*.mesh",
				"All Files (*.*)",
				";*.*",
				"\0" };
			Basic::openFileDialog(filename, (const char**) filter);

			if (filename.isEmpty()) {
				if (!oldfilename.isEmpty())
					filename = oldfilename;
				else {
					printUsage();
					return -1;
				}
			}
		}

		filename = filename.resolveFileName(Basic::getcwd());
		oldfilename = filename;

		// instantiate the Emma runtime, passing the file
		Basic::setenv("$CONTAINER_NAME", "standalone");
		MyEventHandler eventHandler;

		const char* str = "require 'extensions@EmmaEmaTranslator.emx'\n"
						  "require 'extensions@EmmaXmaTranslator.lua'\n"
						  "require 'extensions@EmmaMeshTranslator.emx'\n";
		myEmmaInstance = myEmmaBaseApp->createInstance(filename, str);

	if (!filterMode) {
			myEmmaInstance->registerEventHandler(SDL_QUITMASK|SDL_KEYDOWNMASK, &eventHandler);
			myEmmaInstance->setWindow( static_cast<IWindow*>(myWindow) );
		}

		SDL_Event event;

		// message pump
		bool isTerminating = false;

		while (!filterMode)
		{
			// look for an event
			if (SDL_WaitEvent(&event)) {
				if ( event.type == SDL_VIDEORESIZE )
				{
					myWindow->setWidth(event.resize.w);
					myWindow->setHeight(event.resize.h);
					SDL_SetVideoMode(event.resize.w, event.resize.h, 0, SDL_RESIZABLE);
				}
				else if (event.type == Event::TERM_COMPLETE) {
					break;
				}

				SDL_Surface* surf = SDL_GetVideoSurface();

				myEmmaInstance->processEvent(Event(&event, myEmmaInstance->getCurrentTime()));
				if (!isTerminating && eventHandler.getReturnCode() != MyEventHandler::NONE) {
					// terminate
					isTerminating = true;
					myEmmaInstance->requestTerminate();
				}
			}
		}

		MyEventHandler::ReturnCode rc = MyEventHandler::QUIT;

		if (!filterMode) {
			rc = eventHandler.getReturnCode();
			myEmmaInstance->unregisterEventHandler(SDL_QUITMASK|SDL_KEYDOWNMASK, &eventHandler);
		}

		myEmmaBaseApp->destroyInstance(myEmmaInstance);
		myEmmaInstance = NULL;

		if (rc == MyEventHandler::QUIT)
			break;
		if (rc == MyEventHandler::OPEN)
			filename = "";
	}

	myEmmaBaseApp->destroyBaseApp();
	myEmmaBaseApp = NULL;

	if (iconsurf != NULL) {
		SDL_FreeSurface(iconsurf);
	}

	if (!filterMode) {
		/* cleanup SDL */
		SDL_Quit();
	}
	else {
		if (!filename.isEmpty() && istmpfile) {
			unlink(String(filename).getString());
		}
	}

	if (myWindow != NULL) {
		delete myWindow;
	}
	return 0;
}

