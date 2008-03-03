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
#pragma once

#include "Fusion.h"
#include "FusionObject.h"
#include "FusionValue.h"
#include "FusionArgs.h"

struct lua_State;

namespace Fusion {

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Engine
//
//  Main engine class. This is what gets instantiated when you 
//	'require "fusion"'
//
//////////////////////////////////////////////////////////////////////////////
	
	#ifdef CDK
	/// Engine is the main engine class.
	#endif //CDK

	#ifdef SDK
	/// Engine is the main engine class.
	/// @remarks Base class <i>none</i>
	/// @author Chris Marrin @date 12/20/2006
	#endif // SDK

	class Engine : public Fusion::Object
	{
		friend class Args;
		friend class Value;

protected:
		FUSION_EXPORT Engine();
		FUSION_EXPORT virtual ~Engine();

public:
		DECLARE_CLASS(Engine, Object);
		
		static Engine* createEngine(lua_State* L=NULL);
	
		FUSION_EXPORT Value getGlobal();

		// IEngine methods
		virtual Object*		createObject(const String& name) const
		{ Args args(myState); return createObject(name, args, 0); }

		virtual Object*		createObject(const String& name, const Value& val) const
		{
			Args args(myState);
			args.push(val);
			return createObject(name, args, 1);
		}
		
		virtual Object*		createObject(const String& name, const Value& val1, const Value& val2) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); 
			return createObject(name, args, 2); 
		}
		
		virtual Object*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3); 
			return createObject(name, args, 3); 
		}
		
		virtual Object*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4);
			return createObject(name, args, 4); 
		}
		
		virtual Object*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4, const Value& val5) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4); args.push(val5);
			return createObject(name, args, 5); 
		}
		
		virtual Object*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4, const Value& val5, const Value& val6) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4); args.push(val5); args.push(val6);
			return createObject(name, args, 6); 
		}
		
		virtual Object*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4, const Value& val5, const Value& val6, const Value& val7) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4); args.push(val5); args.push(val6); args.push(val7);
			return createObject(name, args, 7); 
		}
		
		virtual Object*		createObject(const String& name, Args& args, int32_t nargs) const;

		virtual ResultType		eval(const char* str, Value& val, const Value& env, const Value& self, const char* name, bool showError);
		virtual bool			load(DataStream* ds, Value& val, const Value& env, const char* name);
		virtual bool			load(const String& filename, Value& val, const Value& env, const char* name);

		virtual void			addACLEntry(const String& path, uint32_t perm);
		virtual void			removeACLEntry(const String& path, uint32_t perm);
		virtual void			clearACL();
		virtual bool			isACLAllowed(const String filename, uint32_t perm, String& approvedPath);


		static ResultType		doCall(const Id& id, Args& args, int32_t nargs, Value& retval);
		
		void					setShouldQuit()			{ myShouldQuit = true; }
		bool					shouldQuit() const		{ return myShouldQuit; }

		virtual ILogger*		setLogger(ILogger* logger)
		{
			ILogger* oldlogger = myLogger;
			myLogger = logger;
			return oldlogger;
		}

		virtual ILogger*		getLogger() const		{ return myLogger; }

		virtual void			log(LogLevelType, const char* module, const char*, ... );

		FUSION_EXPORT static lua_State*		getStaticState();
		FUSION_EXPORT static void				setStaticState(lua_State* L);

		static Engine*			getEngine()
		{
			lua_State* L = getStaticState();
			assert(L);
			if (L == NULL)
				return NULL;
			Args args(L);
			args.pushProperty("__engine");
			Engine* engine = dynamic_cast<Engine*>(args[-1].getObject());
			args.pop();
			return engine;
		}
#ifndef CDK
		/// Global load function
		static int load(lua_State *L);

		/// Global print function
		static int print(lua_State *L);

		/// Global log function
		static int log(lua_State *L);

		/// Global debugBreak function
		static int debugBreak(lua_State *L);

		/// Global parseInt function
		static int parseInt(lua_State *L);

		/// Global parseFloat function
		static int parseFloat(lua_State *L);

		/// Global isNaN function
		static int isNaN(lua_State *L);

		/// Global isFinite function
		static int isFinite(lua_State *L);

		/// Global resolveFileName function
		static int resolveFileName(lua_State *L);
#endif

		// override the pairs and ipairs Lua functions so we can handle
		// Fusion objects
		static int pairs(lua_State *L);
		static int ipairs(lua_State *L);

		void	ref()
		{
			assert(myRefCount >= 0);
			myRefCount++;
		}

		void	unref()
		{
			assert(myRefCount > 0);
			if (--myRefCount <= 0)
				delete this;
		}
		
		String		getFileBase() const				{ return myFileBase; }
		void		setFileBase(const String& s)
		{
			myFileBase = s;
			if (myFileBase.getSubString(-2) != "/")
				myFileBase += "/";
		}

	protected:
		lua_State*				getState()		{ return myState; }

	private:
		/* the Lua interpreter */
		lua_State*				myState;
		ILogger*				myLogger;
		static tlskey_t			mygTLSKey;
		int32_t					myRefCount;
		String					myFileBase;
		bool					myShouldQuit;

		struct ACLEntry {
			String	path;
			uint32_t	perm;
		};

		Vector<ACLEntry>		myACL;
	};

} // end namespace
