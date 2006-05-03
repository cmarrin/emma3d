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
#pragma once

#include "Emma.h"
#include "FusionValue.h"
#include "FusionObject.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: SFValue
//
//  Field that holds a value of any type
//
//////////////////////////////////////////////////////////////////////////////

namespace Emma {

	#ifdef CDK
	/// SFValue is a field that holds a single value of any type.
	#endif //CDK

	#ifdef SDK
	/// SFValue is a field that holds a single value of any type.
	/// @remarks Base class Object
	/// @author Chris Marrin @date 8/5/2005
	#endif // SDK

	class SFValue : public Fusion::Object {
	protected:
		virtual ~SFValue()	{ }

	public:
		SFValue()	{ }

		DECLARE_CLASS(SFValue, Object);

		virtual Fusion::ResultType	initialize();
		virtual bool				isBoolean() const					{ return valueOf().isBoolean(); }
		virtual bool				isNumber() const
		{
			Fusion::Value val = valueOf();
			return val.isDouble() || val.isInt32() || val.isInt64();
		}
		virtual bool				isString() const					{ return valueOf().isString(); }
		virtual double				getDouble() const					{ return valueOf().getDouble(); }
		virtual Fusion::ResultType	toString(Fusion::UTF8String& s) const;
		virtual Fusion::ResultType	getValue(Fusion::Value& s, Fusion::HintType=Fusion::HINT_NONE) const;
		virtual Fusion::ResultType	setValue(const Fusion::Value& val);
		virtual Fusion::Value		valueOf() const;
		virtual bool eq(const Fusion::Value& val) const
		{ return val.getObject() == valueOf().getObject(); }

		virtual int		getIndex(lua_State* l);
		virtual int		setIndex(lua_State* l);

	private:
	};

} // end namespace Emma