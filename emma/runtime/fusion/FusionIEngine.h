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
#include "FusionIObject.h"
#include <stdarg.h>

namespace Fusion {

	class IEngine
	{
	public :
		/// Set the passed property of the global object to the passed value.
		FUSION_EXPORT virtual ResultType		setProperty(const Id& id, const Value& val)=0;

		/// Get the passed property of the global object and place it in the passed value.
		FUSION_EXPORT virtual ResultType		getProperty(const Id& id, Value& val) const=0;

		/// Call the passed property of the global object, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. No arguments are passed.
		FUSION_EXPORT virtual ResultType		callProperty(const Id& id, Value& retval) const=0;

		/// Call the passed property of the global object, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. One argument is passed in val.
		FUSION_EXPORT virtual ResultType		callProperty(const Id& id, Value& retval, const Value& val) const=0;

		/// Call the passed property of the global object, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. The nargs parameter has the number of arguments passed.
		/// Actual arguments are on the Lua stack, which is referenced in args.
		FUSION_EXPORT virtual ResultType		callProperty(const Id& id, Value& retval, Args& args, int32_t nargs) const=0;

		/// Call the passed value, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. No arguments are passed.
		FUSION_EXPORT virtual ResultType		callValue(const Value& func, Value& retval) const=0;

		/// Call the passed value, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. One argument is passed in val.
		FUSION_EXPORT virtual ResultType		callValue(const Value& func, Value& retval, const Value& val) const=0;

		/// Call the passed value, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. The nargs parameter has the number of arguments passed.
		/// Actual arguments are on the Lua stack, which is referenced in args.
		FUSION_EXPORT virtual ResultType		callValue(const Value& func, Value& retval, Args& args, int32_t nargs) const=0;

		/// Create an object with the named prototype, sending no arguments to its constructor.
		/// The named prototype must be in the global table.
		FUSION_EXPORT virtual IObject*		createObject(const String& name) const=0;

		/// Create an object with the named prototype, sending the passed val as the argument to its constructor.
		/// The named prototype must be in the global table.
		FUSION_EXPORT virtual IObject*		createObject(const String& name, const Value& val) const=0;

		/// Create an object with the named prototype, sending the passed args to its constructor.
		/// The named prototype must be in the global table.
		FUSION_EXPORT virtual IObject*		createObject(const String& name, Args& args, int32_t nargs) const=0;

		/// Register the passed object as a prototype
		FUSION_EXPORT virtual void			registerGlobalObject(const char* name, Object* obj)=0;

		/// Evaluate the passed string as a lua program or expression. Place the return value into val and
		/// use the passed self value (which is expected to be a Lua object) as the self value for the program.
		/// If showError is true, show any compile or execution errors in the console. If so, use the passed
		/// name in the error message(s). If name starts with '=' it is output unmodified in messages. If it
		/// starts with '@' it is considered a filename and is formatted as such (with a possible ellipsis to
		/// shorten the name). Otherwise it is output in the form '[string <name>]'.
		FUSION_EXPORT virtual ResultType		eval(const char* str, Value& val, const Value& env, const Value& self, const char* name, bool showError)=0;

		/// Load the lua file contained in the passed datastream and evaluate the resulting function.
		/// Use the passed environment as the function environment and place any return value in val.
		/// If any errors occur, use the name string in the message(s). See eval for formatting of name.
		FUSION_EXPORT virtual bool			load(DataStream* ds, Value& val, const Value& env, const char* name)=0;

		/// Load the lua file contained in the passed filename and evaluate the resulting function.
		/// Use the passed environment as the function environment and place any return value in val.
		/// If any errors occur, use the name string in the message(s). See eval for formatting of name.
		FUSION_EXPORT virtual bool			load(const String& filename, Value& val, const Value& env, const char* name)=0;

		/// Set the ILogger interface to be used for logging. Returns the previous logger, if any
		FUSION_EXPORT virtual ILogger*		setLogger(ILogger* logger)=0;

		/// Get the current ILogger interface
		FUSION_EXPORT virtual ILogger*		getLogger() const=0;

		/// Log errors, warnings and info
		FUSION_EXPORT virtual void			log(LogLevelType, const char* module, const char*, ... )=0;

		/// Make this engine the engine for the current thread
		FUSION_EXPORT virtual void			setThreadOwner(bool take)=0;

		/// Add an entry to the file access control list for this engine
		FUSION_EXPORT virtual void			addACLEntry(const String& path, uint32_t perm)=0;

		/// Remove an entry from the file access control list for this engine
		FUSION_EXPORT virtual void			removeACLEntry(const String& path, uint32_t perm)=0;

		/// Clear all entries in the file access control list for this engine
		FUSION_EXPORT virtual void			clearACL()=0;

		/// return true if the passed filename has permission to perform the access requested in perm.
		/// All perm bits must be matched. If return is true, approvedPath also has the full path
		/// that was approved.
		FUSION_EXPORT virtual bool			isACLAllowed(const String filename, uint32_t perm, String& approvedPath)=0;

		/// Return the IEngine pointer for the caller's thread.
		/// This method does automatic thread-lookup to find the correct Engine object
		FUSION_EXPORT static IEngine* getIEngine();

		/// Set the IEngine pointer for the caller's thread.
		/// This method is useful if an application starts a new thread
		/// and wants to set the engine pointer for this thread
		FUSION_EXPORT static void setIEngine(IEngine*);
	};

} // end namespace

