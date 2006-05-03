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
#include "FusionVec3f.h"
#include "FusionVector.h"
#include "FusionEngine.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFVec3f
	//
	//  Multiple Vec3f values
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFVec3f presents zero or more vec3f values
	#endif //CDK

	#ifdef SDK
	/// MFVec3f presents zero or more vec3f values
	/// @remarks Base class MFField
	/// @author Chris Marrin @date 7/14/2005
	#endif // SDK

	class MFVec3f : public MFField {
	public:
		MFVec3f()				{ }
		virtual ~MFVec3f()
		{
			myValue.clear();
		}

		DECLARE_CLASS(MFVec3f, MFField);

		virtual float*		getFloatV()								{ return &(myValue[0][0]); }

		virtual uint32_t	getElementSize() const					{ return 3; }
		virtual uint32_t	getNum() const							{ return myValue.getNum(); }
		virtual void		setNum(uint32_t n)						{ myValue.setNum(n); }
		virtual bool		set1Value(int32_t i, const Fusion::Value& v)
		{
			if (i < 0)
				return false;

			if (i >= (int32_t) myValue.getNum()) {
				myValue.setNum(i+1);
			}

			Fusion::Vec3f vec;
			if (!v.getValue(vec))
				return false;

			myValue[i] = vec;
			return true;
		}
		virtual bool		get1Value(int32_t i, Fusion::Value& val) const;

		virtual bool		get1Value(int32_t i, Fusion::Vec3f& vec) const
		{
			if (i < 0 || i >= (int32_t) myValue.getNum())
				return false;

			vec = myValue[i];
			return true;
		}

	private:
		Fusion::Vector<Fusion::Vec3f> myValue;
	};

} // end namespace Emma