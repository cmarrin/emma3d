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
#include "FusionObject.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFField
	//
	//  base class for field objects that contain multiple values such as 
	//	MFFloat, MFInt32, etc.
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFField is the base class for field objects that contain multiple values such as MFFloat, MFInt32, etc.
	#endif //CDK

	#ifdef SDK
	/// MFField is the base class for field objects that contain multiple values such as MFFloat, MFInt32, etc.
	/// @remarks Base class Object
	/// @author Murat Aktihanoglu @date 6/23/2005
	#endif // SDK

	class MFField : public Fusion::Object {
	protected:
		virtual ~MFField()	{ }

	public:
		MFField()			{ }

		DECLARE_CLASS(MFField, Object);

		// methods from Object
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	toString(Fusion::String& s) const;
		virtual Fusion::ResultType	getValue(Fusion::Value& s, Fusion::HintType=Fusion::HINT_NONE) const;
		virtual Fusion::ResultType	setValue(const Fusion::Value& val);

		// methods to be overridden by subclasses
		virtual uint32_t		getNum() const							{ assert(0); return 0; }
		virtual void			setNum(uint32_t n)						{ assert(0); }
		virtual bool			set1Value(int32_t i, const Fusion::Value& v)	{ assert(0); return false; }
		virtual bool			get1Value(int32_t i, Fusion::Value& val) const	{ assert(0); return false; }

		virtual bool			isMFScalar() const						{ return true; }

		virtual int				getIndex(lua_State* l);
		virtual int				setIndex(lua_State* l);

		static bool				getDeref(Fusion::Args& args, int32_t i, Fusion::String& string, int32_t& index, bool& isValid);

	protected:
	};

} // end namespace