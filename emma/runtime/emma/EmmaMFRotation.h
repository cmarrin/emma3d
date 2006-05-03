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
#include "FusionRotation.h"
#include "FusionValue.h"
#include "FusionVector.h"
#include "FusionEngine.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFRotation
	//
	//  Multiple Rotation values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFRotation presents zero or more Rotation values
	#endif //CDK

	#ifdef SDK
	/// MFRotation presents zero or more Rotation values
	/// @remarks Base class MFField
	/// @author Chris Marrin @date 7/14/2005
	#endif // SDK

	class MFRotation : public MFField {
	public:
		MFRotation()				{ }
		virtual ~MFRotation()
		{
			myValue.clear();
		}

		DECLARE_CLASS(MFRotation, MFField);

		virtual float*		getFloatV()								{ return &(myValue[0][0]); }

		virtual uint32_t	getElementSize() const					{ return 4; }
		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i >= (int32_t) myValue.getNum()) {
				myValue.setNum(i+1);
			}

			Fusion::Rotation vec;
			if (!v.getValue(vec))
				return false;

			myValue[i] = vec;
			return true;
		}
		virtual bool		get1Value(int32_t i, Fusion::Value& val) const;

		virtual bool		get1Value(int32_t i, Fusion::Rotation& vec) const
		{
			if (i < 0 || i >= (int32_t) myValue.getNum())
				return false;

			vec = myValue[i];
			return true;
		}

	private:
		Fusion::Vector<Fusion::Rotation> myValue;
	};

} // end namespace Emma