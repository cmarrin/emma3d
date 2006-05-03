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
#include "EmmaMatrix.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: SFMatrix3D
//
//  Single square 3D 4x4 Matrix value
//
//////////////////////////////////////////////////////////////////////////////

namespace Emma {

	#ifdef CDK
	/// SFMatrix3D presents a 4x4 matrix of floating point values.
	/// This is commonly used to represent a 3-space vector or 3-space coordinate.
	#endif //CDK

	#ifdef SDK
	/// SFMatrix3D presents a 4x4 matrix of floating point values.
	/// This is commonly used to represent a 3-space vector or 3-space coordinate.
	/// @remarks Base class Object
	/// @author Rick Pasetto @date 10/7/2005
	#endif // SDK

	class SFMatrix3D : public Fusion::Object {
	protected:
		virtual ~SFMatrix3D()	{ }

	public:
		SFMatrix3D()	{ }
		SFMatrix3D(const Matrix& v)			{ myValue = v; }

		DECLARE_CLASS_LINKAGE(__declspec(dllexport),SFMatrix3D, Object);

		EMMA_EXPORT virtual Fusion::ResultType	initialize();
		EMMA_EXPORT virtual Fusion::ResultType	toString(Fusion::String& s) const;
		EMMA_EXPORT virtual Fusion::ResultType	getValue(Fusion::Value& s, Fusion::HintType hint=Fusion::HINT_NONE) const;
		EMMA_EXPORT virtual Fusion::ResultType	setValue(const Fusion::Value& val);
		EMMA_EXPORT virtual uint32_t	getElementSize() const					{ return 16; }

		EMMA_EXPORT void invert()							{ myValue = myValue.inverse(); }
		EMMA_EXPORT void transpose()						{ myValue = myValue.transpose(); }
		EMMA_EXPORT void makeIdentity()						{ myValue.makeIdentity(); }
		EMMA_EXPORT void setRotate(const Fusion::Rotation &rot)		{ myValue.setRotate(rot); }
		EMMA_EXPORT void setTranslate(const Fusion::Vec3f& trans)	{ myValue.setTranslate(trans); }
		EMMA_EXPORT void setScale(const Fusion::Vec3f& scale)		{ myValue.setScale(scale); }
		EMMA_EXPORT void rotate(const Fusion::Rotation &rot);
		EMMA_EXPORT void translate(const Fusion::Vec3f& trans);
		EMMA_EXPORT void scale(const Fusion::Vec3f& scale);
		EMMA_EXPORT void lookAt(const Fusion::Vec3f& eye, const Fusion::Vec3f& center, const Fusion::Vec3f& up)
			{ myValue.setValue(eye, center, up); }
		// Because Matrix is not intrinsically supported by Value, and
		// because we want to expose the following Matrix functions to
		// Lua, I need to pass Value's in/out here...
		EMMA_EXPORT Fusion::Value multRight(const Fusion::Value &val);
		EMMA_EXPORT Fusion::Value multLeft(const Fusion::Value &val);
		EMMA_EXPORT Fusion::Vec3f multVecMatrix(const Fusion::Vec3f& vec)	
			{ Fusion::Vec3f tmp; myValue.multVecMatrix(vec, tmp); return tmp; }
		EMMA_EXPORT Fusion::Vec3f multMatrixVec(const Fusion::Vec3f& vec)
			{ Fusion::Vec3f tmp; myValue.multMatrixVec(vec, tmp); return tmp; }

		EMMA_EXPORT bool setValue(const Matrix& v)		{ myValue = v; return true; }
		EMMA_EXPORT bool getValue(Matrix& v) const		{ v = myValue; return true; }

	private:
		Matrix myValue;
	};

} // end namespace Emma