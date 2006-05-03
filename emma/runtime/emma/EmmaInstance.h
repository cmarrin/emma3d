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
#pragma once

#include "Emma.h"
#include "FusionValue.h"
#include "EmmaIInstance.h"
#include "EmmaAudioManager.h"
#include "EmmaEvent.h"
#include "EmmaThread.h"
#include "EmmaEventHandler.h"
#include "EmmaLogger.h"
#include "EmmaSceneRootHelper.h"
	
namespace Emma {

#ifdef CDK
	/// A suite of global functions are defined in Emma.
	/// These functions are available from within every Lua context.
	/// <p>
	/// <b>print(arg1, arg2, ...)</b><br>
	/// Prints all of the argument values out to the Emma console.</p>
	/// <p>
	/// <b>log(level, subsystem, arg1, arg2, ...)</b><br>
	/// Prints all of the argument values out to the Emma log, tagged with the level and subsystem labels provided.
	/// <i>level</i> indicates the level of this log message, used to filter various levels from the log output;
	/// it must be one of the following strings:
	/// <ul>
	/// <li>"OFF"
	/// <li>"INFO"
	/// <li>"ERROR" Note: A level at "ERROR" or above will force the console open to display the message
	/// <li>"DEBUG"
	/// <li>"WARNING"
	/// <li>"REPORT"
	/// </ul>
	/// <i>subsystem</i> is an identifier string, used to identify which module this log message was emitted from.
	/// This identifier string is fixed to 6 character positions; longer strings will be trucated, and shorter
	/// strings will be padded out to 6 characters in length in the output.</p>
	/// <p>
	/// <b>debugBreak(case, message)</b><br>
	/// Provides a scripting interface to the Emma debugger.  <i>case</i> is an integer between 0 and 9,
	/// which establishes one of 10 possible breakpoint cases. <i>message</i> provides an identifying string
	/// printed upon occurance of this breakpoint.  NOTE: this function is not yet implemented.</p>
	/// <p>
	/// <b>parseInt(string)</b><br>
	/// Returns the numeric value of <i>string</i>, trucated to its integer value.</p>
	/// <p>
	/// <b>parseFloat(string)</b><br>
	/// Returns the numeric value of <i>string</i>, as a floating point value.</p>
	/// <p>
	/// <b>isNaN(number)</b><br>
	/// Returns <i>true</i> if <i>number</i> is not a valid numeric value, and <i>false</i> otherwise.</p>
	/// <p>
	/// <b>isFinite(number)</b><br>
	/// Returns <i>true</i> is <i>number</i> is a finite numeric value, and <i>false</i> otherwise.</p>
	/// <p>
	/// <b>load(filename)</b><br>
	/// Loads the file named by the string <i>filename</i>.
	/// </p>
	/// <p>
	/// <b>createWindow(title, width, height, icon)</b><br>
	/// Creates a new child window of the Emma display. <i>title</i> is a string titling the new window,
	/// <i>width</i>, <height</i> are integers describing the desired size of the window in screen space,
	/// and <icon> is a bitmap providing an icon in the window title bar.
	/// </p>
	/// <p>
	/// <b>run( )</b><br>
	/// Runs the loaded Emma scene, to establish an interactive Emma session with the user.
	/// Returns "OPEN", "RELOAD", or "QUIT", depending upon how the user exits this Emma session.
	/// </p>
	/// <p>
	/// <b>getCurrentTime( )</b><br>
	/// Returns the current time.
	/// </p>
	/// <p>
	/// <b>registerEventHandler(name, handler, param)</b><br>
	/// Registers a new event handler.  <i>name</i> is a string naming the event to be handled, <i>handler</i> is a function
	/// to be called when this event fires, and <i>param</i> is an optional parameter to be passed in to that function call.
	/// </p>
	/// <p>
	/// <b>unregisterEventHandler(eventHandler)</b><br>
	/// Unregisters a previously registered event handler.
	/// </p>
	/// <p>
	/// <b>registerStreamHandler(extension, mimetype, object)</b><br>
	/// Registers a new stream handler.  <extension> is a string describing the filename extension to be associated
	/// with this stream handler, <i>mimetype</i> is a string describing the mimetype to be associated with this
	/// stream handler, and <i>object</i> is a prototype of the lua Object which will be instantiated to handle this stream.
	/// This object should be capable of handling the protocol supported by Stream.
	/// </p>
	/// <p>
	/// <b>unregisterStreamHandler(extension, mimetype)</b><br>
	/// Unregisters a stream handler previously registered to handle the given <i>extension</i> and <i>mimetype</i>.
	/// </p>
	/// <p>
	/// <b>extCall(functionName, params ... )</b><br>
	/// Calls the external function <i>functionName</i> with an arbitrary number of associated string <i>params</i>.
	/// This will call the Javascript function <i>functionName</i> found on the page containing this Emma plugin instance.
	/// </p>
	class Globals
#else
	class Instance : public IInstance, public EventHandler
#endif
	{
	public :
		Instance(lua_State* L);
		virtual ~Instance();

		// These methods implement IInstance
		virtual Fusion::ResultType	setWindow(IWindow*);
		virtual Fusion::ResultType	processEvent(const Event& event);
		virtual Fusion::ResultType	processEvent(const SDL_Event& event)
		{ return processEvent(Event(&event, getCurrentTime())); }
		virtual Fusion::ResultType	registerStreamHandler(const Fusion::String&, const Fusion::String&, Fusion::IObject*);
		virtual Fusion::ResultType	unregisterStreamHandler(const Fusion::String& ext, const Fusion::String& mimetype);
		virtual Fusion::ResultType  registerProtocolHandler(const Fusion::String& protocol, Fusion::IDataStreamHandlerFactory* h);
		virtual Fusion::ResultType  unregisterProtocolHandler(const Fusion::String& protocol);
		virtual Fusion::ResultType	registerErrorLogHandler(ErrorLogHandler* handler);
		virtual Fusion::ResultType	unregisterErrorLogHandler(ErrorLogHandler* handler);
		virtual Fusion::ResultType	setRenderManager(Fusion::IObject*);
		virtual Fusion::ResultType	setRenderManager2D(Fusion::IObject*);
		virtual Fusion::ResultType	registerEventHandler(uint32_t mask, EventHandler* handler,  Fusion::Value* param=NULL);
		virtual Fusion::ResultType	registerInternalEventHandler(uint32_t mask, EventHandler* handler);
		virtual int32_t				registerEventHandler(const Fusion::Value& self, const Fusion::String& name, 
														 const Fusion::Value& handler, const Fusion::Value& param);
		virtual Fusion::ResultType	unregisterEventHandler(uint32_t mask, EventHandler* handler,  Fusion::Value* param=NULL);
		virtual Fusion::ResultType	unregisterInternalEventHandler(uint32_t mask, EventHandler* handler);
		virtual void				unregisterEventHandler(int32_t i);
		virtual Fusion::ResultType	registerExternalCallHandler(ExternalCallHandler* handler);
		virtual Fusion::ResultType	unregisterExternalCallHandler(ExternalCallHandler* handler);
		virtual bool				isFilterMode() const	{ return myFilterMode; }
		virtual void				saveScreenshotToFile(Fusion::String name);
		virtual IMutex*				createMutex()	{ return new Mutex(); }
		virtual IGate*				createGate()	{ return new Gate(); }
		virtual void				logAndExitEmmaInstanceGracefully();

		// override from EventHandler
		virtual bool				handleEvent(const Event& event);

		virtual IRenderManager*		getRenderManager()		{ return myRenderManager; }
		virtual IRenderManager2D*	getRenderManager2D()	{ return myRenderManager2D; }

		virtual IWindow*	getIWindow()	{ return myIWindow; }

		virtual double		getCurrentTime() const	{ return myAudioManager->getCurrentTime(); }

		void				toggleFrameRateDisplay()
		{
			if (myFrameRateDisplayType == NONE)
				myFrameRateDisplayType = FRAME_RATE;
			//else if (myFrameRateDisplayType == FRAME_RATE)
			//	myFrameRateDisplayType = ALL;
			else
				myFrameRateDisplayType = NONE;
		}

		virtual const Fusion::String&	getRootFileName() const { return myRootFileName; }
		virtual const Fusion::String&	getRootFileBase() const { return myRootFileBase; }

		Logger*		getLogger() { return &myLogger; }

		virtual void			setThreadOwner(bool take)
		{
			if (mygTLSKey == TLS_NOKEY) {
				mygTLSKey = Fusion::tlsAlloc();
			}
			Fusion::tlsSetValue(mygTLSKey, take ? ((void*) this) : NULL);
		}

		static Instance*			getInstance()
		{
			if (mygTLSKey == TLS_NOKEY) {
				return NULL;
			}
			return static_cast<Instance*>(Fusion::tlsGetValue(mygTLSKey));
		}
		static void					setInstance(Instance*i)
		{
			if (mygTLSKey == TLS_NOKEY) {
				assert(false);
				return;
			}
			Fusion::tlsSetValue(mygTLSKey, i);
		}

		static IInstance*			getIInstance()		
		{ 
			return getInstance(); 
		}

		static void					setIInstance(IInstance*i)		
		{ 
			return setInstance( dynamic_cast<Instance*>(i)); 
		}

		virtual void				requestTerminate();

		virtual void				addEventsProcessed(Fusion::IObject* obj);
		virtual void				addInitialize(Fusion::IObject* obj);
		virtual Fusion::ResultType	addDeferredEvent(Fusion::IObject* self, const Fusion::Id& id, const Fusion::Value& val);
		virtual Fusion::ResultType	addDeferredEvent(Fusion::IObject* self, const Fusion::Id& id, const Fusion::Vector<Fusion::Value>& vals);
		virtual Fusion::ResultType	addDeferredEvent(const char* str);

		virtual Fusion::String		resolveFileName(const Fusion::String& fileName, const Fusion::String& fileBase, int32_t i=0) const;
		virtual bool					getRoot(Fusion::Value& val) const;
		virtual bool					getSettingsValue(const Fusion::String& str, Fusion::Value& val) const;
		void							setRootFileName(const Fusion::String& filename);
		virtual Fusion::ResultType		run();

		ErrorLogHandler*				getErrorLogHandler() { return myErrorLogHandler; }
		bool							isTerminationRequested() { return myTerminationRequested;}

		virtual	Fusion::IEngine*		getIEngine()	{ return myEngine; }

		void							handleExternalCall(const Fusion::String& func, 
														   const Fusion::Vector<const char*>& vals);

		static void	setAppEnvironment(const Fusion::String appName, const Fusion::String& appPath);
		static void	setLuaEnvironment(Fusion::Args& args);
		static void	setLuaAppPath(Fusion::Args& args, const Fusion::String& appPath);

	private :
		void						_printScene();

		enum FrameRateDisplayType { NONE, FRAME_RATE, ALL };

		FrameRateDisplayType		myFrameRateDisplayType;

		Fusion::ResultType			_setWindow();
		void						_setRoot(Fusion::IObject* n);
		void						_loadRootFile();
		void						_setConsoleLogSettingsFromRootSettings();
		bool						_handleSystemEvents();
		Fusion::ResultType			_callEventHandlers(const Event& event);
		Fusion::ResultType			_enterEventLoop();
		Fusion::ResultType			_initialize();
		Fusion::ResultType			_finalize();
		void						_createEngine();
		bool						_hasMediaPath(const Fusion::String& name) const;
		bool						_getMediaPath(const Fusion::String& name, int32_t i, Fusion::String& val) const;
		void						_resolveVarSub(Fusion::String& str) const;
		bool						_resolveVarSubHelper(Fusion::String& str, int32_t start) const;
		void						_addPackageLoader();
		static int					_emmaLoader(lua_State* L);

		AudioManager*		myAudioManager;
		Logger				myLogger;
		IRenderManager*		myRenderManager;
		IRenderManager2D*	myRenderManager2D;
		IWindow*			myIWindow;
		IScene*				myScene;
		SceneRootHelper	    mySceneRootHelper;
		Fusion::IEngine*	myEngine;

		// If true, we are running in filter mode. In this
		// case we suppress the console and don't load any extensions
		bool				myFilterMode;

		ThreadQueue<Event>						myEventQueue;
		Fusion::Vector<EventHandler*>			myEventHandlers[32];
		Fusion::Vector<EventHandler*>			myInternalEventHandlers[32];
		Fusion::Vector<EventHandler*>			myHookHandlers[LASTHOOK];
		Fusion::Vector<ExternalCallHandler*>	myExternalCallHandlers;

		static Mutex		myMutex;

		Fusion::String			myRootFileName;
		Fusion::String			myRootFileBase;

		Mutex				myMouseMutex;
		Event				myLastMouseEvent;
		bool				myIsLastMouseValid;

		Fusion::Value		myEventsProcessedList;
		uint32_t			myNumEventsProcessedList;
		Fusion::Value		myInitializeList;
		uint32_t			myNumInitializeList;

		// This is either the state used to create the instance, or the
		// state of the Lua interpreter the instance spawns
		lua_State*			myState;

		Fusion::Object*		myRoot;

		Gate				myStartGate;

		static Fusion::tlskey_t		mygTLSKey;

		//TODO support more than one later
		ErrorLogHandler*		myErrorLogHandler;

		bool					myTerminationRequested;
	};

} // end namespace
