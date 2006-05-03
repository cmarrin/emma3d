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
#include "EmmaMFField.h"
#include "FusionVector.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFBoolean
	//
	//  Multiple boolean values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFBoolean presents zero or more values which may be either TRUE or FALSE
	#endif //CDK

	#ifdef SDK
	/// MFBoolean presents zero or more values which may be either TRUE or FALSE
	/// @remarks Base class MFField
	/// @author Murat Aktihanoglu @date 6/23/2005
	#endif // SDK

	class MFBoolean : public MFField {
	protected:
		virtual ~MFBoolean()
		{
			myValue.clear();
		}

	public:
		MFBoolean()				{ }

		DECLARE_CLASS(MFBoolean, MFField);

		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i/32 >= (int32_t) myValue.getNum()) {
				myValue.setNum(i/32+1);
			}
			if (v.getBoolean()) {
				myValue[i/32] |= 1<<(i%32);
			}
			else {
				myValue[i/32] &= ~(1<<(i%32));
			}
			return true;
		}
		virtual bool		get1Value(int32_t i, Fusion::Value& val) const
		{
			if (i < 0 || i/32 >= (int32_t) myValue.getNum())
				return false;
			val.setValue((myValue[i/32] & (1<<(i%32))) != 0);
			return true;
		}

	private:
		Fusion::Vector<uint32_t> myValue;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFInt32
	//
	//  Multiple int32 values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFInt32 presents zero or more integers which can hold up to a 32-bit value.
	#endif //CDK

	#ifdef SDK
	/// MFInt32 presents zero or more integers which can hold up to a 32-bit value.
	/// @remarks Base class MFField
	/// @author Murat Aktihanoglu @date 6/23/2005
	#endif // SDK

	class MFInt32 : public MFField {
	protected:
		virtual ~MFInt32()
		{
			myValue.clear();
		}

	public:
		MFInt32()				{ }

		DECLARE_CLASS(MFInt32, MFField);

		virtual Fusion::ResultType		getValue(Fusion::Value& val, Fusion::HintType hint=Fusion::HINT_NONE) const;

		virtual int32_t*			getInt32V()						{ return &(myValue[0]); }

		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i >= (int32_t) myValue.getNum()) {
				myValue.setNum(i+1);
			}
			myValue[i] = v.getInt32();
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
		Fusion::Vector<int32_t> myValue;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFFloat
	//
	//  Multiple float values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFFloat presents zero or more single-precision floating-point numbers.
	#endif //CDK

	#ifdef SDK
	/// MFFloat presents zero or more single-precision floating-point numbers.
	/// @remarks Base class MFField
	/// @author Murat Aktihanoglu @date 6/23/2005
	#endif // SDK

	class MFFloat : public MFField {
	protected:
		virtual ~MFFloat()
		{
			myValue.clear();
		}

	public:
		MFFloat()	{ }

		DECLARE_CLASS(MFFloat, MFField);

		virtual Fusion::ResultType		getValue(Fusion::Value& val, Fusion::HintType hint=Fusion::HINT_NONE) const;

		virtual float*			getFloatV()						{ return &(myValue[0]); }

		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i >= (int32_t) myValue.getNum()) {
				myValue.setNum(i+1);
			}
			myValue[i] = (float) v.getNumber();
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
		Fusion::Vector<float> myValue;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFDouble
	//
	//  Multiple double values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFDouble presents zero or more double-precision floating-point numbers.
	#endif //CDK

	#ifdef SDK
	/// MFDouble presents zero or more double-precision floating-point numbers.
	/// @remarks Base class MFField
	/// @author Murat Aktihanoglu @date 6/23/2005
	#endif // SDK

	class MFDouble : public MFField {
	protected:
		virtual ~MFDouble()
		{
			myValue.clear();
		}

	public:
		MFDouble()	{ }

		DECLARE_CLASS(MFDouble, MFField);

		virtual Fusion::ResultType		getValue(Fusion::Value& val, Fusion::HintType hint=Fusion::HINT_NONE) const;

		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i >= (int32_t) myValue.getNum()) {
				myValue.setNum(i+1);
			}
			myValue[i] = v.getNumber();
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
		Fusion::Vector<double> myValue;
	};

} // end namespace Emma