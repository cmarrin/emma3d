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

namespace Fusion {

	class IObject
	{
	public :
		/// Initialize this class
		virtual ResultType		initializeClass()=0;

		/// Finalize this class before it is destroyed.
		virtual ResultType		finalizeClass()=0;

		/// Initialize this instance
		virtual ResultType		initialize()=0;

		/// Finalize this instance before it is destroyed
		virtual ResultType		finalize()=0;

		/// Set a property of this object to the passed value. Id can be a string or numeric property.
		virtual ResultType		setProperty(const Id&, const Value&)=0;

		/// Get a property of this object and place it in the passed value. Id can be a string or numeric property.
		virtual ResultType		getProperty(const Id& id, Value& val) const=0;

		/// Get the value of this object. If this object cannot be converted to a primitive, return
		/// the object as the value. If HintType is given attempt to convert this object to the 
		/// passed primitive type. If this is not possible, ignore HintType.
		virtual ResultType		getValue(Value& s, HintType=HINT_NONE) const=0;

		/// Set the value of this object to the passed value, if possible.
		virtual ResultType		setValue(const Value& val) = 0;

		/// Call the passed property of this object, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. No arguments are passed.
		virtual ResultType		callProperty(const Id& id, Value& retval) const=0;

		/// Call the passed property of this object, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. One argument is passed in val.
		virtual ResultType		callProperty(const Id& id, Value& retval, const Value& val) const=0;

		/// Call the passed property of this object, which is assumed to be a function or callable object.
		/// Any returned value is placed in retval. The nargs parameter has the number of arguments passed.
		/// Actual arguments are on the Lua stack, which is referenced in args.
		virtual ResultType		callProperty(const Id& id, Value& retval, Args& args, int32_t nargs) const=0;

		/// Convert this object to a primitive value
		virtual Value			valueOf() const=0;

		/// Convert this object to a string.
		virtual ResultType		toString(String& s) const=0;

		/// Convert this object to a string.
		virtual double			getNumber() const=0;

		/// Return true if this object represents a primitive boolean value
		virtual bool			isBoolean() const=0;

		/// Return true if this object represents a primitive numeric value
		virtual bool			isNumber() const=0;

		/// Return true if this object represents a primitive string value
		virtual bool			isString() const=0;

		/// Return a string representing the name of this object. The meaning of this name is object dependent.
		virtual String		getName() const=0;

		/// Add a reference to this object to prevent it from being removed by the garbage collector
		virtual void			unref()=0;

		/// Remove a reference from an object, when this object has no more refs, it is subject to GC
		virtual void			ref()=0;

		/// Register an interface for this object
		virtual void			registerInterface(const String& name, const Value& iface, const String& imp)=0;

		/// Return the object that implements the passed interface
		virtual IObject*		queryInterface(const String& name)=0;
	};

} // end namespace

