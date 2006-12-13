/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)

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
#pragma once

#include "Fusion.h"
#include "FusionIEngine.h"
#include "FusionValue.h"
#include "FusionArgs.h"

struct lua_State;

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Engine
	//
	//  Engine class. This gets instantiated to start the runtime.
	//	Then you can load() a .lua file and run it
	//
	//////////////////////////////////////////////////////////////////////////////

	class Engine : public IEngine
	{
		friend class Args;

	private:
		virtual ~Engine();

	public:
		Engine(lua_State*);

		// IEngine methods
		virtual IObject*		createObject(const String& name) const
		{ Args args(myState); return createObject(name, args, 0); }

		virtual IObject*		createObject(const String& name, const Value& val) const
		{
			Args args(myState);
			args.push(val);
			return createObject(name, args, 1);
		}
		
		virtual IObject*		createObject(const String& name, const Value& val1, const Value& val2) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); 
			return createObject(name, args, 2); 
		}
		
		virtual IObject*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3); 
			return createObject(name, args, 3); 
		}
		
		virtual IObject*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4);
			return createObject(name, args, 4); 
		}
		
		virtual IObject*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4, const Value& val5) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4); args.push(val5);
			return createObject(name, args, 5); 
		}
		
		virtual IObject*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4, const Value& val5, const Value& val6) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4); args.push(val5); args.push(val6);
			return createObject(name, args, 6); 
		}
		
		virtual IObject*		createObject(const String& name, const Value& val1, const Value& val2, const Value& val3, 
											 const Value& val4, const Value& val5, const Value& val6, const Value& val7) const
		{
			Args args(myState); 
			args.push(val1); args.push(val2); args.push(val3);  args.push(val4); args.push(val5); args.push(val6); args.push(val7);
			return createObject(name, args, 7); 
		}
		
		virtual IObject*		createObject(const String& name, Args& args, int32_t nargs) const;

		// set, get or call a property of the global state
		virtual ResultType		setProperty(const Id& id, const Value& val);
		virtual ResultType		getProperty(const Id& id, Value& val) const;
		virtual ResultType		callProperty(const Id& id, Value& retval) const;
		virtual ResultType		callProperty(const Id& id, Value& retval, const Value& val) const;
		virtual ResultType		callProperty(const Id& id, Value& retval, Args& args, int32_t nargs) const;
		virtual ResultType		callValue(const Value& func, Value& retval) const;
		virtual ResultType		callValue(const Value& func, Value& retval, const Value& val) const;
		virtual ResultType		callValue(const Value& func, Value& retval, Args& args, int32_t nargs) const;

		virtual ResultType		eval(const char* str, Value& val, const Value& env, const Value& self, const char* name, bool showError);
		virtual bool			load(DataStream* ds, Value& val, const Value& env, const char* name);
		virtual bool			load(const String& filename, Value& val, const Value& env, const char* name);

		virtual void			addACLEntry(const String& path, uint32_t perm);
		virtual void			removeACLEntry(const String& path, uint32_t perm);
		virtual void			clearACL();
		virtual bool			isACLAllowed(const String filename, uint32_t perm, String& approvedPath);


		static ResultType		doCall(const Id& id, Args& args, int32_t nargs, Value& retval);

		void					registerGlobalObject(const char* name, Object* obj);


		virtual ILogger*		setLogger(ILogger* logger)
		{
			ILogger* oldlogger = myLogger;
			myLogger = logger;
			return oldlogger;
		}

		virtual ILogger*		getLogger() const		{ return myLogger; }

		virtual void			log(LogLevelType, const char* module, const char*, ... );

		virtual void			setThreadOwner(bool take)
		{
			if (mygTLSKey == TLS_NOKEY) {
				mygTLSKey = tlsAlloc();
			}
			tlsSetValue(mygTLSKey, take ? ((void*) this) : NULL);
		}

		static IEngine*			getIEngine()
		{
			if (mygTLSKey == TLS_NOKEY) {
				return NULL;
			}
			return static_cast<IEngine*>(tlsGetValue(mygTLSKey));
		}
		static void				setIEngine(IEngine*e)
		{
			assert(e);
			if (mygTLSKey == TLS_NOKEY) {
				return;
			}
			tlsSetValue(mygTLSKey,e);
		}

#ifndef CDK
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

		struct ACLEntry {
			String	path;
			uint32_t	perm;
		};

		Vector<ACLEntry>		myACL;
	};

} // end namespace
