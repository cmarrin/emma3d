/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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

#include "sdl.h"
#include "sdl_syswm.h" 

#include <direct.h>
#include <cstdarg>

extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
}

#include "EmmaInstance.h"
#include "EmmaIWindow.h"
#include "EmmaBaseApp.h"
#include "FusionEngine.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderManager2D.h"
#include "EmmaEvent.h"
#include "FusionBasic.h"
#include "FusionEngine.h"
#include "FusionObject.h"
#include "FusionValue.h"
#include "FusionDataStream.h"
#include "FusionArgs.h"
#include "FusionFile.h"

#include "EmmaIParent.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaColor.h"
#include "EmmaNode.h"
#include "EmmaChildNode.h"
#include "EmmaStream.h"
#include "EmmaSFMatrix3D.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaMFString.h"
#include "EmmaMFScalar.h"
#include "EmmaMFVec2f.h"
#include "EmmaMFVec3f.h"
#include "EmmaMFVec4f.h"
#include "EmmaMFRotation.h"
#include "EmmaMFColor3f.h"
#include "EmmaMFColor4f.h"
#include "EmmaTranslator.h"

#include "EmmaSceneRootHelper.h"

#include "initlua.inc"

#define FRAME_RATE 60

extern const char* getCHANGELIST();
extern const char* getBUILD_DATE();
extern const char* getBUILD_USER();

using namespace Emma;
using namespace Fusion;

//#define SHOW_DEBUG_MESSAGES

Fusion::tlskey_t	Instance::mygTLSKey = TLS_NOKEY;

// static mutex
Mutex	Instance::myMutex;

// Global Lua functions
static int _gcEmma(lua_State* L)
{
	// stack: table
	lua_getfield(L, -1, "__emma");
	Emma::Instance** inst = static_cast<Emma::Instance**>(lua_touserdata(L, -1));
	if (inst != NULL) {
		delete *inst;
	}
	lua_pop(L, 2);
	return 0;
}

static int _load(lua_State* L)
{
	// stack: emma object, filename
	Emma::Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	if (inst == NULL) {
		return 0;
	}

	inst->setRootFileName(lua_tostring(L,2));
	return 0;
}

class SAWindow : public IWindow {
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

	SAWindow(void* wnd, unsigned int w, unsigned int h) : 
		myWindow(wnd), 
		myWidth(w), 
		myHeight(h)
	{
	}
	virtual ~SAWindow() {}
private:
	void *myWindow;
	unsigned int myWidth;
	unsigned int myHeight;
};

static int _createWindow(lua_State* L)
{
	// stack: emma object, title, width, height, icon bitmap
	Emma::Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	const char* title = lua_tostring(L, 2);
	double width = lua_tonumber(L, 3);
	double height = lua_tonumber(L, 4);
	const char* bitmap = lua_tostring(L, 5);

	if (width <= 0 || IS_NAN(width)) {
		width = 1024;
	}

	if (height <= 0 || IS_NAN(height)) {
		height = 768;
	}

	String bmp = inst->resolveFileName(bitmap, "");

	//initialize SDL
	SDL_Init(SDL_INIT_VIDEO);

	// set the title bar
	SDL_WM_SetCaption(title, title);
	SDL_Surface* iconsurf = SDL_LoadBMP(bmp.getString());
	SDL_WM_SetIcon(iconsurf, NULL);
	SDL_SetVideoMode((int32_t) width, (int32_t) height, 0, SDL_RESIZABLE);
	static struct SDL_SysWMinfo pInfo;
	SDL_VERSION(&pInfo.version);
	SDL_GetWMInfo(&pInfo);

	// this window handle is for the parent window, not the client rectangle that
	// ogre will be rendering into...
	inst->setWindow(new SAWindow(pInfo.window, (int32_t) width, (int32_t) height));
	inst->setThreadOwner(true);
	return 0;
}

// handle the quit and some key events
class SAEventHandler : public EventHandler {
public:
	SAEventHandler(Instance* inst, SAWindow* win, const Value& handler) : myInstance(inst), myWindow(win), myHandler(handler) { }

	virtual bool		handleEvent(const Event& event)
	{
		SDL_Event ev;

		while (SDL_PollEvent(&ev)) {
			if ( ev.type == SDL_VIDEORESIZE )
			{
				myWindow->setWidth(ev.resize.w);
				myWindow->setHeight(ev.resize.h);
				SDL_SetVideoMode(ev.resize.w, ev.resize.h, 0, SDL_RESIZABLE);
			}
			else if (ev.type == SDL_QUIT) {
				myReturnCode = "QUIT";
				myInstance->requestTerminate();
			}
			else {
				if (ev.key.keysym.sym == SDLK_ESCAPE) {
					myReturnCode = "QUIT";
					myInstance->requestTerminate();
				}
				else if (ev.key.keysym.sym == SDLK_r) {
					myReturnCode = "RELOAD";
					myInstance->requestTerminate();
				}
				else if (ev.key.keysym.sym == SDLK_o) {
					myReturnCode = "OPEN";
					myInstance->requestTerminate();
				}
			}

			myInstance->processEvent(Event(&ev, myInstance->getCurrentTime()));
		}
		return true;
	}

	String getReturnCode()
	{
		return (myReturnCode == "") ? "FAILED" : myReturnCode;
	}

private:
	Instance*	myInstance;
	SAWindow*	myWindow;
	Value		myHandler;
	String	myReturnCode;
};

static int _run(lua_State* L)
{
	// stack: emma object, event handler
	Emma::Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	if (inst == NULL) {
		return 0;
	}

	Args args(L);
	Value handler = args[2];

	// setup an event handler
	SAEventHandler* h = new SAEventHandler(inst, dynamic_cast<SAWindow*>(inst->getIWindow()), handler);
	inst->registerEventHandler(Event::hookMask(PREUPDATE), h);

	// if we have not set a window, set a null one now (this will
	// open the gate so we can start rendering
	if (inst->getIWindow() == NULL) {
		inst->setWindow(NULL);
	}

	inst->setThreadOwner(true);

	inst->run();

	// TODO: CFM - handle return types of "OPEN" and "RELOAD"
	lua_pushstring(L, h->getReturnCode().getString());
	delete h;
	return 1;
}

static int
_registerEventHandler(lua_State *L)
{
	Args args(L);

	Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	if (inst == NULL) {
		return 0;
	}

	int32_t i = inst->registerEventHandler(args[1], args.getString(2), args[3], args[4]);
	args.push(i);
	return 1;
}

static int
_unregisterEventHandler(lua_State *L)
{
	Args args(L);
	int32_t i = args[1];

	Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	if (inst == NULL) {
		return 0;
	}

	inst->unregisterEventHandler(i);
	return 0;
}

static int
_registerStreamHandler(lua_State *L)
{
	// stack: ext,mimetype,object
	Args args(L);
	String ext = args[1];
	String mimetype = args[2];
	IObject* obj = args[3];

	Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	if (inst == NULL) {
		return 0;
	}

	int32_t r = (int32_t) inst->registerStreamHandler(ext, mimetype, obj);
	args.push(r);
	return 1;
}

static int
_unregisterStreamHandler(lua_State *L)
{
	// stack: ext,mimetype
	Args args(L);
	String ext = args[1];
	String mimetype = args[2];

	Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	if (inst == NULL) {
		return 0;
	}

	inst->unregisterStreamHandler(ext, mimetype);
	return 0;
}

static int
_getCurrentTime(lua_State *L)
{
	lua_pushnumber(L, IInstance::getIInstance()->getCurrentTime());
	return 1;
}

static int
_extCall(lua_State *L)
{
	// first arg is func name, the rest are string params
	Fusion::Args args(L);
	if (args.getNum() < 1)
		return 0;

	Fusion::String func = args[1].getString();
	Fusion::Vector<const char*> vals;
	for (int32_t i = 2; i <= args.getNum(); ++i) {
		vals.append(strdup(args[i].getString().getString()));
	}

	Instance* inst = dynamic_cast<Instance*>(IInstance::getIInstance());
	inst->handleExternalCall(func, vals);

	return 0;
}

static const luaL_reg emmalib[] = {
	{"__gc", _gcEmma },
	{"load", _load },
	{"createWindow", _createWindow },
	{"run", _run },
	{"getCurrentTime", _getCurrentTime},
	{"registerEventHandler", _registerEventHandler},
	{"unregisterEventHandler", _unregisterEventHandler},
	{"registerStreamHandler", _registerStreamHandler},
	{"unregisterStreamHandler", _unregisterStreamHandler},
	{"extCall", _extCall},
	{NULL, NULL}
};

static const luaL_reg emmagloballib[] = {
	{NULL, NULL}
};

// Exported function
extern "C" {
	EMMA_EXPORT int luaopen_emma(lua_State *L) {
		// add loaders
		Args args(L);
		Instance::setLuaEnvironment(args);

		// setup environment as needed
		Instance::setAppEnvironment("emma", "");

		// register globals
		lua_pushvalue(L, LUA_GLOBALSINDEX);			// globals
		luaL_register(L, NULL, emmagloballib);		// globals

		// register functions
		luaL_register(L, "emma", emmalib);			// globals,emma

		// TOS now has new table
		lua_pushvalue(L, -1);						// globals,emma,emma
		lua_setfield(L, -2, "__index");				// globals,emma
		lua_pushvalue(L, -1);						// globals,emma,emma

		// we need a userdata to hold a pointer to the instance
		// so we can put an __gc metamethod on it to delete
		// the instance when we are done.
		Emma::Instance* inst = new Emma::Instance(L);
		void* ud = lua_newuserdata(L, sizeof(Emma::Instance*));	// globals,emma,emma,ud
		*((Emma::Instance**) ud) = inst;

		// make the emma table the metatable, because it has a __gc metamethod
		lua_pushvalue(L, -2);						// globals,emma,emma,ud,emma
		lua_setmetatable(L, -2);					// globals,emma,emma,ud

		// and put a pointer to the ud in the table
		lua_setfield(L, -2, "__emma");				// globals,emma,emma
		return 1;									// return emma
	}
}

void
Instance::handleExternalCall(const Fusion::String& func, 
							 const Fusion::Vector<const char*>& vals)
{
	for (uint32_t j = 0; j < myExternalCallHandlers.getNum(); ++j) {
		if (myExternalCallHandlers[j] != NULL) {
			myExternalCallHandlers[j]->handleExternalCall(func, vals);
		}
	}
}

// static IInstance log method
void IInstance::log(LogLevelType l, const char* m, const char* s, ... )
{
	Instance* i = Instance::getInstance();
	assert(NULL!=i);
	if (NULL!= i && !i->isTerminationRequested() )
	{
		va_list	arguments;
		va_start(arguments, s);
		i->getLogger()->log(l, m, s, arguments);
		va_end(arguments);
	}
}

Instance::Instance(lua_State* L) :
myRenderManager(NULL),
myRenderManager2D(NULL),
myIWindow(NULL),
myScene(NULL),
myEngine(NULL),
myState(L),
myRoot(NULL),
myErrorLogHandler(NULL),
myTerminationRequested(false),
myNumEventsProcessedList(0),
myNumInitializeList(0),
myAudioManager(NULL)
{
	// do TLS init
	setThreadOwner(true);

	registerInternalEventHandler(SDL_KEYDOWNMASK, this);
	myIsLastMouseValid = false;
	myFilterMode = Basic::getenv("$FILTER_MODE") == "true";
	myFrameRateDisplayType = NONE;

	registerEventHandler(Event::hookMask(PREUPDATE), this);
	registerEventHandler(Event::hookMask(POSTUPDATE), this);

	// override if this symbol is specified
#ifdef SHOW_DEBUG_MESSAGES
	myLogger.setCurrentLevel(L_DEBUG);
#else
	myLogger.setCurrentLevel(L_INFO);
#endif

	myLogger.setOutput( LOG_SCREEN ); // | Emma::LOG_FILE );

	// get the audio manager
	myAudioManager = BaseApp::getAudioManager();
	assert(myAudioManager);

	_initialize();
}

Instance::~Instance()
{
	_finalize();
}

ResultType
Instance::_finalize()
{
	// One thread at a time
	Instance::myMutex.lock();

	if (!myFilterMode && NULL != myRenderManager )
	{
		IInstance::log(L_INFO,M_BASE,"Finalizing Render Manager");
		IObject* o = dynamic_cast<IObject*>(myRenderManager);
		if (o != NULL) {
			o->unref();
		}
		myRenderManager = NULL;
	}

	if (!myFilterMode && NULL != myRenderManager2D )
	{
		IInstance::log(L_INFO,M_BASE,"Finalizing 2D Render Manager");
		IObject* o = dynamic_cast<IObject*>(myRenderManager2D);
		if (o != NULL) {
			o->unref();
		}
		myRenderManager2D = NULL;
	}

	if (myEngine != NULL) {
		myEngine->setLogger(NULL);
	}

	unregisterInternalEventHandler(SDL_KEYDOWNMASK, this);

	//finalize first terminates Thread1
	//then cleans everything else
	IInstance::log(L_DEBUG,M_BASE,"Finalizing Instance");

	IInstance::log(L_DEBUG,M_BASE,"Terminating Instance Render Thread");

	myEventsProcessedList.setValue();
	myNumEventsProcessedList = 0;
	myInitializeList.setValue();
	myNumInitializeList = 0;
	unregisterEventHandler(Event::hookMask(PREUPDATE), this);
	unregisterEventHandler(Event::hookMask(POSTUPDATE), this);

	myLogger.finalize();

	for (int32_t i = 0; i < LASTHOOK; ++i) {
		assert(0==myHookHandlers[i].getNum());
	}
	for (uint32_t i = 0; i < 32; ++i) {
		assert(0==myInternalEventHandlers[i].getNum());
		assert(0==myEventHandlers[i].getNum());
	}

	// One thread at a time
	setThreadOwner(false);
	Instance::myMutex.unlock();

	return OK;
}

bool
Instance::handleEvent(const Event& event)
{
	if (event.getEvent().type == SDL_KEYDOWN && event.getEvent().key.keysym.sym == SDLK_EQUALS) {
		//myLogger.showWindow();
		toggleFrameRateDisplay();
	}
	else if (event.getEvent().type == SDL_KEYDOWN && event.getEvent().key.keysym.sym == SDLK_h) {
		myLogger.showWindow();
		IInstance::log(L_INFO,M_BASE, "Emma Keyboard shortcuts:");
		IInstance::log(L_INFO,M_BASE, "c : Show this console");
		IInstance::log(L_INFO,M_BASE, "= : Toggle frame rate display");
		IInstance::log(L_INFO,M_BASE, "- : Print Ogre statistics/frame rate");
		IInstance::log(L_INFO,M_BASE, "0 : Print Emma scene graph");
		IInstance::log(L_INFO,M_BASE, "9 : Toggle scene bounding box");
		IInstance::log(L_INFO,M_BASE, "8 : Show suggested viewpoint ( bsp and terrain only )");
		IInstance::log(L_INFO,M_BASE, "7 : Show current viewpoint");
		IInstance::log(L_INFO,M_BASE, "i : Save screenshot to file ( in the content directory if possible )");
		IInstance::log(L_INFO,M_BASE, "p : Change scene level detail");
		IInstance::log(L_INFO,M_BASE, "l : Toggle headlight on/off (NOTE: Viewer-dependent!!)");
	}
	else if (event.getEvent().type == SDL_KEYDOWN && event.getEvent().key.keysym.sym == SDLK_0) {
		myLogger.showWindow();
		_printScene();
	}
	else if (event.getEvent().type == SDL_KEYDOWN && 
				( event.getEvent().key.keysym.sym == SDLK_0 ||
				  event.getEvent().key.keysym.sym == SDLK_MINUS ||
				  event.getEvent().key.keysym.sym == SDLK_8 
				  // do not pop up the console for the following events
				  //event.getEvent().key.keysym.sym == SDLK_i ||
				  //event.getEvent().key.keysym.sym == SDLK_p ||
				  //event.getEvent().key.keysym.sym == SDLK_l 
				  ) )
	{
		myLogger.showWindow();
	}
#ifdef _DEBUG
	else if (event.getEvent().type == SDL_KEYDOWN && event.getEvent().key.keysym.sym == SDLK_BREAK )
	{
		// crash emma, for testing of course :)
		IInstance *i = NULL;
		i->run();
	}
#endif
	else if (event.getEvent().type == Event::HOOK && event.getEvent().user.code == PREUPDATE) {
		// handle initialize
		Value val;

		for (uint32_t i = 0; i < myNumInitializeList; ++i) {
			myInitializeList.getProperty(i, val);
			Node* node = dynamic_cast<Node*>(val.getObject());
			if (node != NULL) {
				node->initialize();
				node->callProperty("initialize", val);
				node->clearHasInitialize();
				//node->handleDeferredParentChanged();
			}
			myInitializeList.setProperty(i, Value());
		}

		myNumInitializeList = 0;
	}
	else if (event.getEvent().type == Event::HOOK && event.getEvent().user.code == POSTUPDATE) {
		// handle eventsProcessed
		Value val;

		for (uint32_t i = 0; i < myNumEventsProcessedList; ++i) {
			myEventsProcessedList.getProperty(i, val);
			Node* node = dynamic_cast<Node*>(val.getObject());
			if (node != NULL) {
				node->eventsProcessed();
				node->clearHasEventsProcessed();
			}
			myEventsProcessedList.setProperty(i, Value());
		}
		myNumEventsProcessedList = 0;
	}

	return true;
}

ResultType Instance::setWindow(IWindow* w)
{
	// this is called on the main thread
	// register this instance for this thread for now
	setThreadOwner(true);

	myIWindow = w;

	// remove this thread from the thread map
	setThreadOwner(false);

	// window is all set, let the rendering begin
	myStartGate.open();

	return OK;
}

class LuaEventHandler : public EventHandler {
public:
	LuaEventHandler(const Value& self, const String& name, const Value& handler) : 
												mySelf(self), myName(name), myHandler(handler) { }
	virtual ~LuaEventHandler() { }

	virtual bool		handleEvent(const Event& event)
	{
		if (myHandler.getState() == NULL)
			return true;

		Args args(myHandler.getState());
		args.push(mySelf);
		args.push(myName);

		// for now we won't send along anything from event
		Value retval;
		myHandler.callValue(retval, args, 2);
		return true;
	}

	int32_t getRef() const	{ return myHandler.getRef(); }

private:
	Value		mySelf, myHandler;
	String	myName;
};

int32_t
Instance::registerEventHandler(const Fusion::Value& self, const Fusion::String& name, 
							   const Fusion::Value& handler, const Fusion::Value& param)
{
	Args args(myState);
	args.push(handler);
	if (!args.isCallable(-1)) {
		args.pop();
		return -1;
	}

	HookType hook = NOHOOK;

	if (name == "SCENELOADED") {
		hook = SCENELOADED;
	}
	else if (name == "PREUPDATE") {
		hook = PREUPDATE;
	}
	else if (name == "POSTUPDATE") {
		hook = POSTUPDATE;
	}
	else if (name == "PRERENDER") {
		hook = PRERENDER;
	}
	else if (name == "POSTRENDER") {
		hook = POSTRENDER;
	}
	else if (name == "PRESCRIPTRUN") {
		hook = PRESCRIPTRUN;
	}
	else if (name == "POSTSCRIPTRUN") {
		hook = POSTSCRIPTRUN;
	}
	else if (name == "PRENODEINITIALIZE") {
		hook = PRENODEINITIALIZE;
	}
	else if (name == "POSTNODEINITIALIZE") {
		hook = POSTNODEINITIALIZE;
	}
	else if (name == "PRENODEUPDATE") {
		hook = PRENODEUPDATE;
	}
	else if (name == "POSTNODEUPDATE") {
		hook = POSTNODEUPDATE;
	}
	else if (name == "CAMERABOUND") {
		hook = CAMERABOUND;
	}
	else if (name == "CAMERAMOVED") {
		hook = CAMERAMOVED;
	}

	if (hook == NOHOOK) {
		return -1;
	}

	LuaEventHandler* h = new LuaEventHandler(self, name, handler);
	registerEventHandler(Event::hookMask(hook), h);
	return h->getRef();
}

void
Instance::unregisterEventHandler(int32_t ref)
{
	// if passed in ref is invalid, assert.
	assert(-1!=ref);
	// for now, just look at the hook handlers
	for (int32_t i = 0; i < LASTHOOK; ++i) {
		for (uint32_t j = 0; j < myHookHandlers[i].getNum(); ++j) {
			LuaEventHandler* handler = dynamic_cast<LuaEventHandler*>(myHookHandlers[i][j]);
			if (handler != NULL && handler->getRef() == ref) {
				// found it
				myHookHandlers[i].removeIndex(j);
				return;
			}
		}
	}
	// if we couldn't find, assert
	assert(0);
}

// keyboard shortcuts etc should be registered with this function
// these are only called if the content's callbacks return true

ResultType
Instance::registerInternalEventHandler(uint32_t mask, EventHandler* handler)
{
	for (uint32_t i = 0; i < 32; ++i) {
		if (mask & SDL_EVENTMASK(i))
			myInternalEventHandlers[i].append(handler);
	}
	return OK;
}

ResultType
Instance::registerEventHandler(uint32_t mask, EventHandler* handler,  Value* param)
{
	// TODO: CFM - need to handle param for hooks like PRENODEINITIALIZE

	// If the mask has its high order bit set, this is the HOOK event.
	// In this case, the lower 31 bits are the HookType.
	if ((mask & SDL_EVENTMASK(Event::HOOK)) != 0) {
		uint32_t hookType = mask & ~SDL_EVENTMASK(Event::HOOK);
		if (hookType < LASTHOOK) {
			myHookHandlers[hookType].append(handler);
		}
	}
	else {
		for (uint32_t i = 0; i < 32; ++i) {
			if (mask & SDL_EVENTMASK(i))
				myEventHandlers[i].append(handler);
		}
	}
	return OK;
}
ResultType
Instance::unregisterInternalEventHandler(uint32_t mask, EventHandler* handler)
{
	for (uint32_t i = 0; i < 32; ++i) {
		if (mask & SDL_EVENTMASK(i))
			myInternalEventHandlers[i].removeItem(handler);
	}
	return OK;
}

ResultType
Instance::unregisterEventHandler(uint32_t mask, EventHandler* handler, Value* param)
{
	// If the mask has its high order bit set, this is the HOOK event.
	// In this case, the lower 31 bits are the HookType.
	if ((mask & SDL_EVENTMASK(Event::HOOK)) != 0) {
		uint32_t hookType = mask & ~SDL_EVENTMASK(Event::HOOK);
		if (hookType < LASTHOOK) {
			myHookHandlers[hookType].removeItem(handler);
		}
	}
	else {
		for (uint32_t i = 0; i < 32; ++i) {
			if (mask & SDL_EVENTMASK(i))
				myEventHandlers[i].removeItem(handler);
		}
	}
	return OK;
}

ResultType
Instance::registerExternalCallHandler(ExternalCallHandler* handler)
{
	myExternalCallHandlers.append(handler);
	return OK;
}

ResultType
Instance::unregisterExternalCallHandler(ExternalCallHandler* handler)
{
	myExternalCallHandlers.removeItem(handler);
	return OK;
}

ResultType
Instance::processEvent(const Event& event)
{
	// if we already have a mouse event in the queue, just update it.
	if (event.getEvent().type == SDL_MOUSEMOTION) {
		myMouseMutex.lock();
		myLastMouseEvent = event;
		if (!myIsLastMouseValid) {
			myEventQueue.add(event);
			myIsLastMouseValid = true;
		}
		myMouseMutex.unlock();
	}
	else
		myEventQueue.add(event);

	return OK;
}

bool
Instance::_handleSystemEvents()
{
	while (!myEventQueue.isEmpty()) {
		Event* event = myEventQueue.get();
		assert(event != NULL);
		if (event == NULL) {
			return true;
		}

		if (event->getEvent().type == Event::TERM_REQUEST) {
			// we need to terminate, return false
			return false;
		}

		if (event->getEvent().type == SDL_MOUSEMOTION) {
			myMouseMutex.lock();
			Event event = myLastMouseEvent;
			myEventQueue.remove();
			myIsLastMouseValid = false;
			myMouseMutex.unlock();
			_callEventHandlers(event);
		}
		else {
			_callEventHandlers(*event);
			myEventQueue.remove();
		}
	}

	return true;
}

ResultType Instance::registerStreamHandler(const String& ext, const String& mimetype, IObject* t)
{
	if (myEngine != NULL) {
		IInstance::log(L_DEBUG,M_BASE,"Registering stream handler for [%s]",mimetype.getString());
		Value val;
		Args args(myState);
		args.push(Value(ext));
		args.push(Value(mimetype));
		args.push(Value(t));
		myEngine->callProperty("addStream", val, args, 3);
	}
	return OK;
}

ResultType Instance::unregisterStreamHandler(const String& ext, const String& mimetype)
{
	if (myEngine != NULL) {
		IInstance::log(L_DEBUG,M_BASE,"Unregistering Stream Handler for [%s]",mimetype.getString());
		Value val;
		Args args(myState);
		args.push(Value(ext));
		args.push(Value(mimetype));
		myEngine->callProperty("removeStream", val, args, 2);
	}
	return OK;
}

ResultType Instance::registerProtocolHandler(const String& protocol, IDataStreamHandlerFactory* h)
{
	DataStream::addProtocolHandler(protocol,h);
	return OK;
}

ResultType Instance::unregisterProtocolHandler(const String& protocol)
{
	DataStream::removeProtocolHandler(protocol);
	return OK;
}

ResultType Instance::setRenderManager(IObject* r)
{
	if (NULL != myRenderManager) {
		IObject* obj = dynamic_cast<IObject*>(myRenderManager);
		if (obj != NULL) {
			obj->unref();
		}
	}

	myRenderManager = dynamic_cast<IRenderManager*>(r);
	if (myRenderManager != NULL) {
		r->ref();
	}
	return OK;
}

ResultType
Instance::setRenderManager2D(IObject* r)
{
	if (NULL != myRenderManager2D) {
		IObject* obj = dynamic_cast<IObject*>(myRenderManager2D);
		if (obj != NULL) {
			obj->unref();
		}
	}

	myRenderManager2D = dynamic_cast<IRenderManager2D*>(r);
	if (myRenderManager2D != NULL) {
		r->ref();
	}

	return OK;
}

// *********************************************************************
// Private methods
// *********************************************************************

static void
_registerGlobalObject(IEngine* engine, const char* name, Object* obj)
{
	engine->setProperty(name, obj);
	if (obj != NULL)
		obj->unref();
}

// This thread-safe so multiple threads cannot enter this at the same time
ResultType
Instance::_initialize()
{
	// One thread at a time
	Instance::myMutex.lock();	

	myLogger.setEnabled(true);

	// This is the real initialization
	// Now we have the source file
	// initialize everything, load scene, node managers etc	

	IInstance::log(L_DEBUG,M_BASE,"Starting Thread 1");

	if (!myFilterMode) {
		IInstance::log(L_INFO,M_BASE, "=================== Welcome to Emma3D ===================");
		IInstance::log(L_INFO,M_BASE, "");
		IInstance::log(L_INFO,M_BASE, "Version: %s %d.%d", 
						Basic::getenv("$CONTAINER_NAME").getString(), EMMA_VERSION_MAJOR, EMMA_VERSION_MINOR);

		int32_t CHANGELIST = (int32_t) String(getCHANGELIST());
		if (CHANGELIST >= 0) {
			IInstance::log(L_INFO,M_BASE, "Build  : %hs_%hs_%hs (%d)", 
							EMMA_VERSION_NAME, getBUILD_DATE(), getBUILD_USER(), CHANGELIST);
		}
		else {
			IInstance::log(L_INFO,M_BASE, "Build  : %hs_%hs_%hs", 
							EMMA_VERSION_NAME, getBUILD_DATE(), getBUILD_USER());
		}

		IInstance::log(L_INFO,M_BASE, "");

		// put all this info into env vars
		Basic::setenv("$BUILD_REVISION", getCHANGELIST());
		Basic::setenv("$BUILD_USER", getBUILD_USER());
		Basic::setenv("$BUILD_DATE", getBUILD_DATE());
		Basic::setenv("$MAJOR_VERSION", String::format("%d", EMMA_VERSION_MAJOR));
		Basic::setenv("$MINOR_VERSION", String::format("%d", EMMA_VERSION_MINOR));
		Basic::setenv("$VERSION_NAME", EMMA_VERSION_NAME);

#ifdef _DEBUG
		Basic::setenv("$BUILD_CONFIG", "debug");
#else
		Basic::setenv("$BUILD_CONFIG", "release");
#endif
	}

	// Load the engine (this does not open the passed file. It simply sets
	// up the environment and loads all the .lua init files).
	IInstance::log(L_DEBUG,M_BASE,"Loading Fusion Engine");

	_createEngine();

	// add a loader for Emma style filenames
	_addPackageLoader();

	// register globals
	if (myEngine != NULL) {
		Value _val;

		// alias the vector classes
		getIEngine()->getProperty("Vec2f", _val);
		getIEngine()->setProperty("SFVec2f", _val);
		getIEngine()->getProperty("Vec3f", _val);
		getIEngine()->setProperty("SFVec3f", _val);
		getIEngine()->getProperty("Vec4f", _val);
		getIEngine()->setProperty("SFVec4f", _val);
		getIEngine()->getProperty("Rotation", _val);
		getIEngine()->setProperty("SFRotation", _val);
		getIEngine()->getProperty("Color3f", _val);
		getIEngine()->setProperty("SFColor3f", _val);
		getIEngine()->getProperty("Color4f", _val);
		getIEngine()->setProperty("SFColor4f", _val);

		// register all the known objects
		_registerGlobalObject(myEngine, "Color", Color::newClassObject());
		_registerGlobalObject(myEngine, "Node", Node::newClassObject());
		_registerGlobalObject(myEngine, "ChildNode", ChildNode::newClassObject());
		_registerGlobalObject(myEngine, "Stream", Stream::newClassObject());
		_registerGlobalObject(myEngine, "SFMatrix3D", SFMatrix3D::newClassObject());
		_registerGlobalObject(myEngine, "SFURL", SFURL::newClassObject());
		_registerGlobalObject(myEngine, "MFNode", MFNode::newClassObject());
		_registerGlobalObject(myEngine, "MFField", MFField::newClassObject());
		_registerGlobalObject(myEngine, "MFBoolean", MFBoolean::newClassObject());
		_registerGlobalObject(myEngine, "MFInt32", MFInt32::newClassObject());
		_registerGlobalObject(myEngine, "MFFloat", MFFloat::newClassObject());
		_registerGlobalObject(myEngine, "MFDouble", MFDouble::newClassObject());
		_registerGlobalObject(myEngine, "MFString", MFString::newClassObject());
		_registerGlobalObject(myEngine, "MFURL", MFURL::newClassObject());
		_registerGlobalObject(myEngine, "MFVec2f", MFVec2f::newClassObject());
		_registerGlobalObject(myEngine, "MFVec3f", MFVec3f::newClassObject());
		_registerGlobalObject(myEngine, "MFVec4f", MFVec4f::newClassObject());
		_registerGlobalObject(myEngine, "MFRotation", MFRotation::newClassObject());
		_registerGlobalObject(myEngine, "MFColor3f", MFColor3f::newClassObject());
		_registerGlobalObject(myEngine, "MFColor4f", MFColor4f::newClassObject());
		_registerGlobalObject(myEngine, "Translator", Translator::newClassObject());

		// Now load the init.lua file
		Value val;
		DataStream ds;
		String s(::initlua);

		if (ds.openString(s)) {
			myEngine->load(&ds, val, Value(), "@init.lua");
			ds.close();
		}

		// add ACL entries for the system
		myEngine->clearACL();
		myEngine->addACLEntry(Basic::getenv("$SYS_DIR"), ACL_ALLOW|ACL_READ|ACL_DIR);
		myEngine->addACLEntry(Basic::getenv("$LIB_DIR"), ACL_ALLOW|ACL_READ|ACL_DIR);
		myEngine->addACLEntry(Basic::getenv("$SYSFONTS_DIR"), ACL_ALLOW|ACL_READ|ACL_DIR);
		myEngine->addACLEntry(Basic::getenv("$USER_DIR"), ACL_ALLOW|ACL_READ|ACL_WRITE|ACL_RENAME|ACL_REMOVE|ACL_DIR);
		myEngine->addACLEntry(Basic::getenv("$PERSIST_DIR"), ACL_ALLOW|ACL_READ|ACL_WRITE|ACL_RENAME|ACL_REMOVE|ACL_DIR);

		// load local.lua if it exists
		for (uint32_t i = 0; ; ++i) {
			String local = resolveFileName("<<$SYS_DIR>>local.lua", "", i);
			if (local.isEmpty())
				break;

			if (ds.open(local)) {
				myEngine->load(&ds, val, Value(), "@local.lua");
				ds.close();
				break;
			}
		}
	}

	// do early event processing, in case there are CALL events to process before the scene
	bool termPending = !_handleSystemEvents();

	// One thread at a time
	Instance::myMutex.unlock();

	// TODO: CFM - we need to enter the event loop from elsewhere
	//return _enterEventLoop();
	return OK;
}

void
Instance::setRootFileName(const String& filename)
{
	myRootFileName = resolveFileName(filename.getString(), "");
	int32_t tail = myRootFileName.last('/');
	if (tail <= 0) {
		myRootFileBase = "/";
	}
	else {
		myRootFileBase = myRootFileName.getSubString(0, tail);
	}

	if (myFilterMode) {
		Basic::print(String::format("Translating '%s'", myRootFileName.getSubString(tail+1).getString()).getString());
	}
	else {
		IInstance::log(L_INFO,M_BASE, "Opening '%s'", myRootFileName.getSubString(tail+1).getString());
	}

	Basic::setenv("$APP_DIR", myRootFileBase.getString());

	Args args(myEngine);
	setLuaAppPath(args, myRootFileBase);

	myEngine->addACLEntry(Basic::getenv("$APP_DIR"), ACL_ALLOW|ACL_READ|ACL_WRITE|ACL_EXEC|ACL_RENAME|ACL_REMOVE|ACL_DIR);

	// If we are loading a local file as the root, allow full access to the filesystem
	if (myRootFileBase.getSubString(0,4) != "http:" && myRootFileBase.getSubString(0,5) != "https:") {
		myEngine->clearACL();
		myEngine->addACLEntry("", ACL_ALLOW|ACL_READ|ACL_WRITE|ACL_EXEC|ACL_RENAME|ACL_REMOVE|ACL_DIR);
	}

	// set the media paths, now that we know APP_PATH
	Value retval;
	myEngine->callProperty("setDefaultMediaPaths", retval, Basic::getenv("$APP_DIR"));

	Value val;

	// try to load app.lua
	for (uint32_t i = 0; ; i++) {
		String app = resolveFileName("<<$APP_DIR>>app.lua", "", i);
		if (app.isEmpty()) {
			break;
		}

		DataStream ds;

		if (ds.open(app)) {
			myEngine->load(&ds, val, NULL, "@app.lua");
			ds.close();
		}
	}

	// load the extensions
	Value ext;
	getSettingsValue("extensions", ext);
	int32_t n = ext.getNum();
	for (int32_t i = 0; i < n; ++i) {
		ext.getProperty(i, val);
		String s = val.getString();
		if (!s.isEmpty()) {
			// do the load
			myEngine->callProperty("getStream", val, Value(s));
		}
	}

	// now that app.lua and local.lua have been loaded
	// read root.settings.log values and send them to the console
	_setConsoleLogSettingsFromRootSettings();
}

void
Instance::_printScene()
{
	assert(dynamic_cast<Node*>(myRoot));
	Node* n = dynamic_cast<Node*>(myRoot);
	n->printSelf(0);
}

void
Instance::_setRoot(IObject* n)
{
	if (myRoot != NULL) {
		myRoot->unref();
	}

	myRoot = dynamic_cast<Object*>(n);

	if (myRoot != NULL) {
		myRoot->ref();

		// This uses a helper class to initialize the "scene root" and all of
		// its associated nodes (e.g. Environment, Camera, etc.)
		mySceneRootHelper.initialize(myEngine, myRoot, myScene);
		
		// Stick the root of the scene under the "real" root
		Value root;
		if ( getRoot(root) ) {
			root.getObject()->setProperty("scene", myRoot);

			mySceneRootHelper.setDefaultViewer();

			// fire the SCENELOADED event
			_callEventHandlers(Event(SCENELOADED, getCurrentTime() ));
		}
	}
	else
	{
		// there is nothing renderable in the scene,
		// create a dummy ogre camera and viewport to render blank
		// if we don't do this, ogre does not clean the frame buffer, showing cruft
		// the above structure doesn't allow for any other way than this,  unfortunately
		if ( getRenderManager() != NULL)
		{
			getRenderManager()->setProperty("__camera",Value("null"));
		}

	}
	
	if (n != NULL && getRenderManager() != NULL)
	{
		// now make sure the scene node of this object replaces the current ogre scene node root
		if (getRenderManager()->getRootRenderableGroup() && dynamic_cast<IParent*>(n->queryInterface("IParent")) &&
				dynamic_cast<IParent*>(n->queryInterface("IParent"))->get_IRenderableGroup()) {
			getRenderManager()->getRootRenderableGroup()->
					addChildRenderableGroup(dynamic_cast<IParent*>(n->queryInterface("IParent"))->get_IRenderableGroup() );
		}
	}

}

void
Instance::_loadRootFile()
{
	if (myRootFileName.isEmpty()) {
		return;
	}

	// process the file. Use Lua to instantiate the root node
	Value objval;
	IObject* obj = NULL;

	Args args(myState);
	args.push(Value(myRootFileName));
	args.push(Value(""));

	Value root;
	getRoot(root);
	if (root.isObject()) {
		root.getObject()->setProperty("filename", myRootFileName);
	}

	// Get stream object
	myEngine->callProperty("getStream", objval, args, 2);
	if (objval.isObject()) {
		Value retval;
		// Return the root object's prototype from the stream
		objval.callProperty("renderObject", retval, objval);
		if (retval.isObject()) {
			// Create an instance of this object's prototype
			obj = retval.getObject()->create();
		}
	}
	_setRoot(obj);
}

ResultType
Instance::_setWindow()
{
	if (myIWindow == NULL) {
		myFilterMode = true;
	}

	// Set the window on the render manager
	if (!myFilterMode && NULL!=myRenderManager) {
		assert(myFilterMode || NULL!=myIWindow);
		// Create the IScene that we will use to render into.  Later, when
		// _setRoot() is called, we will create the actual scene root Object.
		myScene = myRenderManager->createRootScene(this, myIWindow);
		if (NULL == myScene) {
			IInstance::log(L_ERROR,M_BASE, "Render Manager could not create root scene!");
			return FAILED;
		}
	}
	else if (!myFilterMode) {
		IInstance::log(L_DEBUG,M_BASE, "Render Manager could not be created!");
		return FAILED;
	}
	return OK;
}

ResultType
Instance::run()
{
	// wait until the window is set
	myStartGate.wait();

	ResultType returnCode = OK;

	// set the window
	if (myIWindow != NULL) {
		if ( OK != ( returnCode = _setWindow()) )
		{
			return returnCode;
		}

		Logger::splashScreen(myIWindow);
	}


	// first load the root file, if any
	_loadRootFile();

	Event event;
	int frameRateCount = 0;
	double totTime = 0;
	double totCollectTime = 0;
	bool isRendering = true;

	while ( OK == returnCode ) {
		double eventTime = getCurrentTime();

		_callEventHandlers(Event(PREUPDATE, eventTime));

		if (!myTerminationRequested) {
			// process a time tick event
			_callEventHandlers(Event(NULL, eventTime));
		}

		// process events
		if (!_handleSystemEvents()) {
			// we are terminating
			SDL_Event event;
			event.type = Event::TERM_COMPLETE;
			SDL_PushEvent(&event);
			returnCode = FAILED;
			continue;
		}

		if (!myTerminationRequested) {
			_callEventHandlers(Event(POSTUPDATE, eventTime));
			_callEventHandlers(Event(PRERENDER, eventTime));

			//call the render manager to render another frame
			if (!myFilterMode && myRenderManager != NULL && isRendering) {
				if (OK != myRenderManager->render(this) )
				{
					isRendering = false;
					continue;
				}
			}

			_callEventHandlers(Event(POSTRENDER, eventTime));

			eventTime = getCurrentTime()-eventTime;

			totTime += eventTime;

			double ct = getCurrentTime();
			lua_gc(myState, LUA_GCSTEP, 10);
			ct = getCurrentTime() - ct;
			totCollectTime += ct;

			if (++frameRateCount >= 60) {
				totTime /= 60;
				totCollectTime /= 60;

				if (myFrameRateDisplayType != NONE) {
					String fps = (totTime > 0) ? String(1/totTime) : "xxx";
					int memused = lua_gc(myState, LUA_GCCOUNT, 0);
					log(L_INFO, M_BASE, "avg render time=%fms (%s fps), Lua mem usage=%dKB, avg collect time=%fms", 
										totTime*1000, fps.getString(), memused, totCollectTime*1000);
				}

				totTime = 0;
				frameRateCount = 0;
			}
		}

		Basic::sleep((eventTime<0 || eventTime>(1.0/FRAME_RATE)) ? 
					0 : (int32_t) (((1.0/FRAME_RATE)-eventTime)*1000));
	}

	return returnCode;
}

ResultType
Instance::_callEventHandlers(const Event& event)
{
	if (event.getEvent().type >= 32)
		return FAILED;

	// set the global eventTime
	myEngine->setProperty("eventTime", event.getTimeStamp());

	if (event.getEvent().type == Event::DEFERRED_EVENT) {
		// set the property
		const Event::DeferredEvent* de = event.getDeferredEvent();
		if (de != NULL) {
			// first see if this is an eval
			if (de->id.isString() && de->id == "") {
				// this is an eval, we should have one param, which is a string
				if (de->vals.getNum() > 0) {
					Value retval;
					getIEngine()->eval(de->vals[0].getString().getString(), retval, Value(), Value(), "page.call", true);
				}
			}
			else if (de->isCall) {
				Value retval;
				Args args(myState);
				for (uint32_t i = 0; i < de->vals.getNum(); ++i) {
					args.push(de->vals[i]);
				}

				de->self->callProperty(de->id, retval, args, de->vals.getNum());
			}
			else {
				de->self->setProperty(de->id, de->vals[0]);
			}
		}
		return OK;
	}

	Vector<EventHandler*>* handlers;

	if (event.getEvent().type == Event::HOOK) {
		handlers = &(myHookHandlers[event.getEvent().user.code]);
	}
	else {
		handlers = &(myEventHandlers[event.getEvent().type]);
	}

	bool bEventHandled = false;
	for (uint32_t i = 0; i < handlers->getNum(); ++i) {
		if ( (*handlers)[i]->isEnabled() )
		{
			if ( !((*handlers)[i]->handleEvent(event)) ) 
			{
				// handler returned false, meaning it had processed the event
				bEventHandled = true;
				// returning false means this handler processed this event
				// and the internal event will not be processed
				// but keep on processing more content-callbacks if there are more
				// so don't break
				//break;
			}
		}
	}

	if (event.getEvent().type != Event::HOOK && !bEventHandled ) {
		// now call the internal handlers if the content handlers have not handled the event
		handlers = &(myInternalEventHandlers[event.getEvent().type]);
		for (uint32_t i = 0; i < handlers->getNum(); ++i) {
			if ((*handlers)[i]->isEnabled() && !(*handlers)[i]->handleEvent(event))
				break;
		}
	}

	return OK;
}

void
Instance::_setConsoleLogSettingsFromRootSettings()
{
	Value logValue;
	if (getSettingsValue("log", logValue))
	{

		// first set the level
		Value val;
		if ( logValue.isObject() )
		{
			// log object exists, read its values
			if ( OK == logValue.getObject()->getProperty("level", val) )
			{
				// set log level
				String r = val.getString();
				if ( r == "INFO" )
				{
					myLogger.setCurrentLevel(L_INFO);
				}
				else if ( r == "ERROR" )
				{
					myLogger.setCurrentLevel(L_ERROR);
				}
				else if ( r == "WARNING" )
				{
					myLogger.setCurrentLevel(L_WARNING);
				}
				else if ( r == "DEBUG" )
				{
					myLogger.setCurrentLevel(L_DEBUG);
				}
			}

			// now set file
			if ( OK == logValue.getObject()->getProperty("file", val) )
			{
				if ( val.getBoolean() )
				{
					myLogger.setOutput( myLogger.getOutput() | LOG_FILE );
				}
			}

			Value x, y, w, h;
			if ( OK == logValue.getObject()->getProperty("screenX", x) )
			{
				if ( OK == logValue.getObject()->getProperty("screenY", y) )
				{
					if ( OK == logValue.getObject()->getProperty("screenWidth", w) )
					{
						if ( OK == logValue.getObject()->getProperty("screenHeight", h) )
						{
							myLogger.setWindowPositionAndSize(x.getInt32(),
															  y.getInt32(),
															  w.getInt32(),
															  h.getInt32() );
						}
					}
				}
			}
				
		}
	}
	// override if this symbol is specified
#ifdef SHOW_DEBUG_MESSAGES
	myLogger.setCurrentLevel(L_DEBUG);
#endif
}

void
Instance::saveScreenshotToFile(String name) 
{
	// add this thread id to the thread map
	if ( NULL == Instance::getInstance() )
	{
		setThreadOwner(true);
	}

	if ( myRenderManager )
	{
		myRenderManager->saveScreenshotToFile(name);
	}
}

void
Instance::_createEngine()
{
	// load Fusion, using Lua
	assert(myState != NULL);
	if (myState == NULL) {
		return;
	}

	Args args(myState);

	args.pushProperty("require");
	args.push("luafusion");
	if (args.call(1,1) != 0) {
		String err = args[-1].getString();
		args.pop();
		assert(false);
		log(L_ERROR,M_ENGINE,"require \"luafusion\" failed: %s", err.getString());
		return;
	}

	// get the engine pointer from fusion
	args.pushProperty("__fusion", -1);
	Fusion::Engine** engine = static_cast<Fusion::Engine**>(args[-1].getUserData());
	if (engine != NULL) {
		myEngine = *engine;
		myEngine->setLogger(&myLogger);
	}

	assert(myEngine != NULL);
	args.pop(2);

	if (myEngine != NULL) {
		// load init files
	}
}

void
Instance::addEventsProcessed(Fusion::IObject* obj)
{
	Args args(myState);

	if (myEventsProcessedList.isNil()) {
		args.createTable();
		args.get(-1, myEventsProcessedList);
		args.pop();
	}

	myEventsProcessedList.setProperty(myNumEventsProcessedList++, Value(obj));
}

void
Instance::addInitialize(Fusion::IObject* obj)
{
	Args args(myState);

	if (myInitializeList.isNil()) {
		args.createTable();
		args.get(-1, myInitializeList);
		args.pop();
	}

	myInitializeList.setProperty(myNumInitializeList++, Value(obj));
}

ResultType
Instance::addDeferredEvent(IObject* self, const Id& id, const Value& val)
{
	Event event(self, id, val, getCurrentTime());
	return processEvent(event);
}

ResultType
Instance::addDeferredEvent(IObject* self, const Id& id, const Vector<Value>& vals)
{
	Event event(self, id, vals, getCurrentTime());
	return processEvent(event);
}

ResultType
Instance::addDeferredEvent(const char* str)
{
	Event event(NULL, "", Value(str), getCurrentTime());
	return processEvent(event);
}

void
Instance::requestTerminate()
{
	// set the window to NULL. This will make sure we don't try
	// to use it anymore and will open the gate if no one ever
	// called it.
	setWindow(NULL);
	//setThreadOwner(true);

	myTerminationRequested=true;
	SDL_Event event;
	event.type = Event::TERM_REQUEST;
	processEvent(Event(&event, getCurrentTime()));
}

IInstance*
IInstance::getIInstance()
{
	return Instance::getInstance();
}

void
IInstance::setIInstance(IInstance* i)
{
	return Instance::setIInstance(i);
}

String
Instance::resolveFileName(const String& fileName, const String& fileBase, int32_t index) const
{
	String fullPathName;
	Value val;

	int atsign = fileName.first('@');
	if (atsign != -1) {
		// we have a media filename.  If it is not relative, parse it and create the name

		String filePart = fileName.getSubString(atsign+1, -1);
		String mediaPath;
		if (!_hasMediaPath(String(fileName.getSubString(0, atsign-1)))) {
			// we could not find the prefix, just handle this as a relative path name
			IEngine::getIEngine()->log(L_WARNING, "engine", "Could not find media prefix '%s' for \"%s\", ignoring\n",
									   fileName.getSubString(0, atsign-1).getString(), fileName.getString());
			if (index > 0)
				return String();
		}
		else if (!_getMediaPath(String(fileName.getSubString(0, atsign-1)), index, 
								/*returns*/mediaPath)) {
			// we are asking for more prefixes for this media type, but there are none.
			// Just return an empty string
			return String();
		}
			
		// Before checking for a trailing "/" below, we first resolve any
		// <<var>> variable substitutions.
		_resolveVarSub(mediaPath);

		bool relativePath = (filePart.first(':') == -1 && filePart.getString()[0] != '\\' && filePart.getString()[0] != '/');
			
		// we have a good media path prefix.  If the prefix ends in a
		// trailing "/", append the relative path 'filePart'.  Otherwise,
		// *ignore* filePart altogether and just use the media path entry.
		// NOTE: getSubString(-2) is secret code for "get the last
		// character" of the string
		if ( mediaPath.getSubString(-2) != "/" && mediaPath.getSubString(-2) != "\\" )
		{
			// Override, ignore filePart
			fullPathName = mediaPath;
		}
		else if ( relativePath ) {
			fullPathName = mediaPath + filePart;
		}
		else {
			fullPathName = filePart;
		}
		assert( fullPathName != "" );
	}
	else if (index > 0) {
		return String();
	}
	else {
		fullPathName = fileName;
	}

	// now resolve any <<var>> variable substitions again, in case there were
	// any in the filePart.
	_resolveVarSub(fullPathName);

	fullPathName = fullPathName.resolveFileName(fileBase);

	// now resolve any <<var>> variables substitions again, in case there are
	// some in fileBase 
	_resolveVarSub(fullPathName);

	// Handle path names with embedded hex spaces
	if (fullPathName.first("%20") >= 0) {
		Vector<String> array;
		fullPathName = String::join(fullPathName.split("%20", array), " ");
	}

	return fullPathName;
}

bool
Instance::getRoot(Value& val) const
{
	val.setValue();
	if ( OK != myEngine->getProperty("root", val) ) {
		return false;
	}
	if (!val.isObject()) {
		return false;
	}
	return val.isObject();
}


bool
Instance::getSettingsValue(const String& str, Value& val) const
{
	val.setValue();
	Value root;
	if ( ! getRoot(root) ) {
		return false;
	}
	else {
		Value settings;
		root.getObject()->getProperty("settings", settings);
		if (!settings.isObject()) {
			return false;
		}
		if (settings.getObject()->getProperty(str, val) != OK) {
			return false;
		}
	}
	return true;
}


bool
Instance::_hasMediaPath(const String& name) const
{
	Value media;
	if (!getSettingsValue("media", media)) {
		return false;
	}
	if ( ! media.isObject() ) {
		return false;
	}
	Value v;
	media.getObject()->getProperty(name, v);
	return v.isObject();
}

bool
Instance::_getMediaPath(const String& name, int32_t i, String& val) const
{
	if (i < 0)
		return false;

	val = "";
	Value media;
	if (!getSettingsValue("media", media)) {
		return false;
	}
	if ( ! media.isObject() ) {
		return false;
	}

	Value v;
	media.getObject()->getProperty(name, v);
	if (!v.isObject()) {
		return false;
	}
	if (v.getObject()->getProperty("length", media) != OK) {
		return false;
	}

	if (media.getInt32() <= i) {
		return false;
	}

	if (v.getObject()->getProperty(i, media) != OK) {
		return false;
	}

	val = media.getString();
	return true;
}

void 
Instance::_resolveVarSub( /*modifies*/ String &str ) const
{
	// scan for <<var>> variable substitution
	while (1) {
		int32_t start = str.first("<<");
		if (start < 0 || !_resolveVarSubHelper(str, start))
			break;
	}
}

bool
Instance::_resolveVarSubHelper(String& str, int32_t start) const
{
	// assumes that start points at a "<<" sequence

	// find end
	int32_t end = str.first(">>");
	if (end < 0) {
		IEngine::getIEngine()->log(L_ERROR, "engine", "Malformed variable substitution\n");
		return false;
	}

	// see if there are any embedded subs
	while (1) {
		int32_t next = str.getSubString(start+2).first("<<");
		if (next >= 0 && next+start+2 < end) {
			if (!_resolveVarSubHelper(str, next+start+2))
				return false;
			end = str.first(">>");
		}
		else
			break;
	}

	// find the variable
	String envvar = str.getSubString(start+2, end-1);
	if (!Basic::isenv(envvar)) {
		IEngine::getIEngine()->log(L_ERROR, "engine", "'%s' not found for variable substitution\n", envvar.getString());
		return false;
	}

	// substitute
	String newstr;
	if (start > 0) {
		newstr = str.getSubString(0, start-1);
	}

	newstr += Basic::getenv(envvar);
	newstr += str.getSubString(end+2);
	str = newstr;
	return true;
}

ResultType
Instance::registerErrorLogHandler(ErrorLogHandler* handler)
{
	myErrorLogHandler = handler;
	return OK;
}

ResultType
Instance::unregisterErrorLogHandler(ErrorLogHandler* handler)
{
	myErrorLogHandler = NULL;
	return OK;
}

int
Instance::_emmaLoader(lua_State* L)
{
	// stack:filename
	Instance* inst = (Instance*) lua_touserdata(L, lua_upvalueindex(1));
	Args args(inst->myState);
	String filename = args.getString(-1);

	// HACK ALERT: CFM - use the __filebase global put there by EmaTranslator
	// if it exists. Otherwise we will pass "" which will cause $APP_DIR to
	// be used.
	args.pushProperty("__filebase");
	Value filebase = args[-1];
	args.pop();
	args.pushProperty("getStream");
	args.push(filename);
	args.push(filebase);
	if (args.call(2,1) != 0) {
		Value errval;
		args.get(-1, errval);
		log(L_ERROR,M_ENGINE,"loading package '%s':%s", filename.getString(), errval.getString().getString());
		return 0;
	}

	Value val;
	args.get(-1, val);

	// get the object
	if (!val.isObject()) {
		log(L_ERROR,M_ENGINE,"loading package '%s': did not return a Stream", filename.getString());
		return 0;
	}

	val.getObject()->callProperty("renderObject", val);

	if (!val.isObject()) {
		val.setValue();
	}

	// require expects a function to be returned which returns the object, dummy that here
	args.pushProperty("__requirethunk");
	args.push(val);
	args.call(1,1);
	return 1;
}

void
Instance::_addPackageLoader()
{
	// add a package loader which will do a resolveFileName()
	// and then look for .lua or .emx suffix files to load
	Args args(myState);
	Value val;

	args.pushProperty("package");
	args.pushProperty("loaders", -1);
	args.get(-1, val);
	int32_t n = val.getNum();
	args.push(this);
	args.push(_emmaLoader, 1);
	args.setProperty(n+1, -2);
	args.pop(2);

	// now add a thunk that require can call when an object is created
	// this simply returns the object and gives require something to call.
	DataStream ds;
	String s(
		"return function(obj) return function() return obj end end\n"
	);

	if (ds.openString(s)) {
		myEngine->load(&ds, val, NULL, "Instance.require.thunk");
		ds.close();
	}

	myEngine->setProperty("__requirethunk", val);
}

// The callee should log extensively what the reason for exiting the instance
// before calling this function

void
Instance::logAndExitEmmaInstanceGracefully()
{
	// display a dialog box with options to:
	//	* save a crash log file
	//	* don't show this dialog again
	//	* 
	IInstance::log(L_ERROR,M_BASE,"Unrecoverable error in Emma instance, exiting!");

	// tell Emma to shutdown ?
	//BaseApp::mySingletonThis->destroyInstance(i);

	// then throw an exception to roll to the top of this thread and exit it
}

void
Instance::setAppEnvironment(const String appName, const String& appPath)
{
	// skip it if already done
	if (Basic::isenv("$SYS_DIR")) {
		return;
	}

	// get the path to the executable
	String path;

	if (appPath.isEmpty()) {
		path = Basic::getAppPath();
	}
	else {
		path = appPath;
	}
	
	path = path.resolveFileName("");

	Basic::setenv("$SYS_DIR", path);

	// add $LIB_DIR
	if (path.getSubString(-13).tolower() == "bin\\release\\" ||
			path.getSubString(-11).tolower() == "bin\\debug\\" ||
			path.getSubString(-13).tolower() == "bin/release/" ||
			path.getSubString(-11).tolower() == "bin/debug/") {
		// tree
		path += "../../content/media/";	
	}
	else  {
		// installed
		// now we have emma possible emma protos here
		path += "media/";
	}

	// normalize path
	path = path.resolveFileName("");
	
	Basic::setenv("$LIB_DIR", path.getString());

	// set the user dir
	path = Basic::getUserPath();

	if (!path.isEmpty()) {
		path += "/";
		path += appName;
		path += "/";
		path = path.resolveFileName("");
	}

	if (path.isEmpty()) {
		path = Basic::getenv("TMP").resolveFileName("");
		if (path[path.getLength()-1] != '/') {
			path += "/";
		}
		if (path.isEmpty()) {
			path = "/tmp/";
		}
	}

	Basic::setenv("$USER_DIR", path);
	Basic::setenv("$PERSIST_DIR", path);

	// make sure the directory exists
	mkdir(path);

	// now set the path to the system fonts
	path = Basic::getSystemFontPath();
	path = path.resolveFileName("");
	Basic::setenv("$SYSFONTS_DIR", path);
}

int _setenv(lua_State* L)
{
	Basic::setenv(lua_tostring(L,1), lua_tostring(L,2));
	return 0;
}

void
Instance::setLuaEnvironment(Fusion::Args& args)
{
	// add our current extensions path to the Lua cpath
	// NOTE: we can't actually use the extensions media type
	// because it is not setup yet. So we will simply use
	// <<$SYS_DIR>> and <<$LIB_DIR>>extensions/ for now.
	{

		String suffix = Basic::getSharedLibrarySuffix();
		String path = ";";
		path += Basic::getenv("$SYS_DIR");
		path += "?";
		path += suffix;
		path += ";";
		path += Basic::getenv("$LIB_DIR");
		path += "extensions/?";
		path += suffix;

		Value val;
		args.pushProperty("package");
		args.pushProperty("cpath", -1);
		String cpath = args.getString(-1);
		args.pop();
		cpath += path;
		args.push(cpath);
		args.setProperty("cpath", -2);
		args.pop();
	}

	{
		String suffix = ".lua";
		String path = ";";
		path += Basic::getenv("$SYS_DIR");
		path += "?";
		path += suffix;
		path += ";";
		path += Basic::getenv("$LIB_DIR");
		path += "extensions/?";
		path += suffix;
		path += ";";
		path += Basic::getenv("$APP_DIR");
		path += "?";
		path += suffix;

		Value val;
		args.pushProperty("package");
		args.pushProperty("path", -1);
		String ppath = args.getString(-1);
		args.pop();
		ppath += path;
		args.push(ppath);
		args.setProperty("path", -2);
		args.pop();
	}

	// add a setenv function on os
	args.pushProperty("os");
	args.push("setenv");
	args.push(_setenv);
	args.setTable(-3);
	args.pop();
}

void
Instance::setLuaAppPath(Args& args, const String& appPath)
{
	String path = ";";
	path += appPath;
	path += "?";
	path += ".lua";

	args.pushProperty("package");
	args.pushProperty("path", -1);
	String ppath = args.getString(-1);
	args.pop();
	ppath += path;
	args.push(ppath);
	args.setProperty("path", -2);
	args.pop();
}

