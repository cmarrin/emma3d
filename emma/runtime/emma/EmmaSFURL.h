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
#include "FusionString.h"

namespace Emma {

//////////////////////////////////////////////////////////////////////////////
//
//  Class: SFURL
//
//  Single URL type
//
//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// SFURL presents a Universal Resource Locator (e.g. filename) as a character string.
	#endif //CDK

	#ifdef SDK
	/// SFURL presents a Universal Resource Locator (e.g. filename) as a character string.
	/// @remarks Base class SFString
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK

	class SFURL : public Fusion::Object {
	protected:
		EMMA_EXPORT virtual ~SFURL()	{ }

	public:
		EMMA_EXPORT SFURL()	{ }
		EMMA_EXPORT SFURL(const Fusion::String& v, const Fusion::String& fileBase)
		{
			myFileBase = fileBase;
			setValue(v);
		}

		DECLARE_CLASS_LINKAGE(EMMA_EXPORT, SFURL, Object);

		EMMA_EXPORT virtual Fusion::ResultType	initialize();

		EMMA_EXPORT virtual Fusion::ResultType	toString(Fusion::String& s) const	{ s = myValue; return Fusion::OK; }
		EMMA_EXPORT virtual Fusion::ResultType	setValue(const Fusion::Value& val);
		EMMA_EXPORT virtual Fusion::ResultType	getValue(Fusion::Value& s, Fusion::HintType=Fusion::HINT_NONE) const;

		EMMA_EXPORT virtual bool setValue(const Fusion::String& v);
		EMMA_EXPORT virtual bool getValue(Fusion::String& v) const		{ v = myValue; return true; }

		EMMA_EXPORT Fusion::String		getFileBase() const;
		EMMA_EXPORT virtual void			setFileBase(const Fusion::String& f)		{ myFileBase = f; } 

		EMMA_EXPORT Fusion::String	resolve(int32_t i);

		EMMA_EXPORT virtual bool			isString() const					{ return true; }
		EMMA_EXPORT virtual bool			isNumber() const					{ return false; }
		EMMA_EXPORT virtual double			getNumber() const
		{
			Fusion::Value val;
			getValue(val, Fusion::HINT_NUMBER);
			return val.getNumber();
		}

	private:
		Fusion::String		_getFileBase();

		Fusion::String myFileBase;
		Fusion::String myFileName;
		Fusion::String myValue;
	};
} // end namespace Emma