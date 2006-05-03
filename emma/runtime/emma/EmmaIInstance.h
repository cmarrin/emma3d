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
#include "FusionVector.h"
#include "SDL_events.h"

namespace Emma {

	class ExternalCallHandler {
	public:
		virtual bool		handleExternalCall(const char* func, const Fusion::Vector<const char*>& args) = 0;
	};

	/// This interface is the main interface for using an Emma instance.
	class IInstance 
	{
	public :
		/// Sets the IWindow object for the rendering window that Emma should render into
		/// @param w 
		///		The container application should create an object that implements
		///		the IWindow interface to return handle, width and height information
		EMMA_EXPORT virtual Fusion::ResultType setWindow(IWindow* w)=0;

		/// Registers a handler for given event type(s)
		EMMA_EXPORT virtual Fusion::ResultType	registerEventHandler(uint32_t mask, EventHandler* handler, Fusion::Value* param=NULL)=0;
		
		/// Registers a handler for given event type(s) that can be overridden by the content handlers
		EMMA_EXPORT virtual Fusion::ResultType	registerInternalEventHandler(uint32_t mask, EventHandler* handler)=0;

		/// Unregisters the previously set handler for given event type(s)
		EMMA_EXPORT virtual Fusion::ResultType	unregisterEventHandler(uint32_t mask, EventHandler* handler, Fusion::Value* param=NULL)=0;

		/// Unregisters the previously set handler for given event type(s)
		EMMA_EXPORT virtual Fusion::ResultType	unregisterInternalEventHandler(uint32_t mask, EventHandler* handler)=0;

		/// Registers a handler for a given stream type
		EMMA_EXPORT virtual Fusion::ResultType registerStreamHandler(const Fusion::String&, const Fusion::String&, Fusion::IObject*)=0;
		
		/// Unregisters the previously set handler for a given stream type
		EMMA_EXPORT virtual Fusion::ResultType unregisterStreamHandler(const Fusion::String& ext, const Fusion::String& mimetype)=0;

		/// Registers a protocol handler for this instance
		///  For example, the mozilla plugin can register itself as the handler for the 'http' protocol
		///  so Emma uses Mozilla for downloading http assets
		EMMA_EXPORT virtual Fusion::ResultType registerProtocolHandler(const Fusion::String& protocol, Fusion::IDataStreamHandlerFactory* h)=0;

		/// Unregisters the previously set protocol handler for a given protocol type
		EMMA_EXPORT virtual Fusion::ResultType unregisterProtocolHandler(const Fusion::String& protocol)=0;

		/// Registers a handler for errors
		EMMA_EXPORT virtual Fusion::ResultType	registerErrorLogHandler(ErrorLogHandler* handler)=0;
	
		/// Unregisters the previously set error handler
		EMMA_EXPORT virtual Fusion::ResultType	unregisterErrorLogHandler(ErrorLogHandler* handler)=0;

		/// Registers a handler for external calls (using the global call() function)
		EMMA_EXPORT virtual Fusion::ResultType	registerExternalCallHandler(ExternalCallHandler* handler)=0;
	
		/// Unregisters the previously set external call handler
		EMMA_EXPORT virtual Fusion::ResultType	unregisterExternalCallHandler(ExternalCallHandler* handler)=0;

		///     Sends an event into the instance
		EMMA_EXPORT virtual Fusion::ResultType	processEvent(const Event& event)=0;
		EMMA_EXPORT virtual Fusion::ResultType	processEvent(const SDL_Event& event)=0;

		/// Add an event to the queue which will be processed later to set the passed property of the passed
		/// object to the passed value
		EMMA_EXPORT virtual Fusion::ResultType	addDeferredEvent(Fusion::IObject* self, const Fusion::Id& id, const Fusion::Value& val)=0;
		EMMA_EXPORT virtual Fusion::ResultType	addDeferredEvent(Fusion::IObject* self, const Fusion::Id& id, const Fusion::Vector<Fusion::Value>& vals)=0;
		EMMA_EXPORT virtual Fusion::ResultType	addDeferredEvent(const char* str)=0;

		/// loads the root file, if needed, and runs the render loop
		EMMA_EXPORT virtual Fusion::ResultType	run()=0;

		/// Logs a message for this instance
		///	This method does automatic thread-lookup to find the correct Instance object
		EMMA_EXPORT static void log(Fusion::LogLevelType, const char* module, const char*, ... );

		/// Return the IInstance pointer for the caller's thread
		///	This method does automatic thread-lookup to find the correct Instance object
		EMMA_EXPORT static IInstance* getIInstance();

		///	This method sets the IInstance pointer for this thread
		/// This can be used by applications that start a thread on their own
		/// and then need to access the instance pointer on that thread
		EMMA_EXPORT static void setIInstance(IInstance*);

		/// Return the IEngine pointer for this instance
		EMMA_EXPORT virtual Fusion::IEngine* getIEngine()=0;

		/// A module that implements the IRenderManager interface can become the renderer for Emma
		///	by setting itself as the rendermanager using this method.
		EMMA_EXPORT virtual Fusion::ResultType setRenderManager(Fusion::IObject*)=0;

		/// A module that implements the IRenderManager2D interface can become the 2Drenderer for Emma
		///	by setting itself as the rendermanager using this method.

		EMMA_EXPORT virtual Fusion::ResultType setRenderManager2D(Fusion::IObject*)=0;
		
		/// Returns the IRenderManager pointer to the currently registered node handler module
		EMMA_EXPORT virtual IRenderManager*	getRenderManager()=0;

		/// Returns the IRenderManager2D pointer to the currently registered 2D render module
		EMMA_EXPORT virtual IRenderManager2D*	getRenderManager2D()=0;

		/// Returns the IWindow pointer for width, height, etc.
		EMMA_EXPORT virtual IWindow*	getIWindow()=0;

		/// Returns the current Emma system time, synchronized to the audio clock
		EMMA_EXPORT virtual double		getCurrentTime() const=0;

		/// Returns the current asset's full file path and name
		EMMA_EXPORT virtual const Fusion::String&	getRootFileName() const=0;

		/// Returns the current asset's full file path ( without the name )
		EMMA_EXPORT virtual const Fusion::String&	getRootFileBase() const=0;

		/// Return true is we are in filter mode (e.g., '-c' specified on command line)
		EMMA_EXPORT virtual bool			isFilterMode() const=0;

		/// saves a screenshot of the current scene to a file
		EMMA_EXPORT virtual void			saveScreenshotToFile(Fusion::String name)=0;

		/// terminates the instance. When complete a TERM_COMPLETE event is sent to
		///	the main thread.
		EMMA_EXPORT virtual void			requestTerminate()=0;

		/// Add the passed object to the list of objects whose eventsProcessed() methods will
		/// get called at the end of the next event processing cycle.
		EMMA_EXPORT virtual void			addEventsProcessed(Fusion::IObject* obj)=0;

		/// Add the passed object to the list of objects whose initialize() methods will
		/// get called at the start of the next event processing cycle.
		EMMA_EXPORT virtual void			addInitialize(Fusion::IObject* obj)=0;

		/// Resolve the passed filename string using the passed filebase. The result is the resolved string.
		/// The passed i gives the index of the path to use, if there are multiple paths. If there is no
		/// path with the passed index, the empty string is returned. See <b>Filename Resolution</b> for 
		/// more details.
		EMMA_EXPORT virtual Fusion::String		resolveFileName(const Fusion::String& fileName, const Fusion::String& fileBase, int32_t i=0) const=0;

		/// Return the "real" root of the object hierarchy
		EMMA_EXPORT virtual bool					getRoot(Fusion::Value& val) const=0;

		/// Return the global settings value with the passed string.
		EMMA_EXPORT virtual bool					getSettingsValue(const Fusion::String& str, Fusion::Value& val) const=0;

		/// create a Mutex
		EMMA_EXPORT virtual IMutex*		createMutex()=0;
		
		/// create a Gate
		EMMA_EXPORT virtual IGate*		createGate()=0;

		/// write a crash log file and exit this instance gracefully
		/// only to be called in a non-recoverable error situation
		/// to exit emma gracefully without crashing and burning
		EMMA_EXPORT virtual void		logAndExitEmmaInstanceGracefully()=0;
	};

} // end namespace
