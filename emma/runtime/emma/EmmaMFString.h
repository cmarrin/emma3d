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
#include "EmmaMFField.h"
#include "FusionValue.h"
#include "FusionVector.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFString
	//
	//  Multiple string values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFString presents zero or more string values
	#endif //CDK

	#ifdef SDK
	/// MFString presents zero or more string values
	/// @remarks Base class MFField
	/// @author Chris Marrin @date 6/29/2005
	#endif // SDK

	class MFString : public MFField {
	protected:
		virtual ~MFString()
		{
			myValue.clear();
		}
	public:
		MFString()				{ }

		DECLARE_CLASS(MFString, MFField);

		virtual bool		isMFScalar() const						{ return false; }
		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i >= (int32_t) myValue.getNum()) {
				myValue.setNum(i+1);
			}
			myValue[i] = v.getString();
			return true;
		}
		virtual bool		get1Value(int32_t i, Fusion::Value& val) const
		{
			if (i < 0 || i >= (int32_t) myValue.getNum())
				return false;
			val.setValue(myValue[i]);
			return true;
		}

	private:
		Fusion::Vector<Fusion::String> myValue;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFURL
	//
	//  Multiple url values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFString presents zero or more url values
	#endif //CDK

	#ifdef SDK
	/// MFString presents zero or more url values
	/// @remarks Base class MFString
	/// @author Chris Marrin @date 3/30/2006
	#endif // SDK

	class MFURL : public MFString {
	protected:
		virtual ~MFURL()	{ }
	public:
		MFURL()				{ }

		DECLARE_CLASS(MFURL, MFString);

		virtual bool		get1Value(int32_t i, Fusion::Value& val) const
		{
			if (i < 0 || i >= (int32_t) getNum())
				return false;

			MFString::get1Value(i, val);
			val.setValue(val.getString().resolveFileName(myFileBase));
			return true;
		}

		EMMA_EXPORT Fusion::String		getFileBase() const								{ return myFileBase; }
		EMMA_EXPORT virtual void			setFileBase(const Fusion::String& f)		{ myFileBase = f; } 

	private:
		Fusion::String myFileBase;
	};

} // end namespace Emma