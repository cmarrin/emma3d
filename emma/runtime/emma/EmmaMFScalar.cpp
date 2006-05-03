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

#include "EmmaMFScalar.h"

using namespace Emma;
using namespace Fusion;

ResultType
MFBoolean::initializeClass()
{
	return OK;
}

ResultType
MFBoolean::finalizeClass()
{
	return OK;
}

ResultType
MFInt32::initializeClass()
{
	return OK;
}

ResultType
MFInt32::finalizeClass()
{
	return OK;
}

ResultType
MFInt32::getValue(Value& val, HintType hint) const
{
	if (hint == HINT_VEC2F && myValue.getNum() >= 2) {
		Vec2f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_VEC3F && myValue.getNum() >= 3) {
		Vec3f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_VEC4F && myValue.getNum() >= 4) {
		Vec4f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_ROTATION && myValue.getNum() >= 4) {
		Rotation v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_COLOR3F && myValue.getNum() >= 3) {
		Color3f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_COLOR4F && myValue.getNum() >= 4) {
		Color4f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	return MFField::getValue(val, hint);
	return OK;
}

ResultType
MFFloat::initializeClass()
{
	return OK;
}

ResultType
MFFloat::finalizeClass()
{
	return OK;
}

ResultType
MFFloat::getValue(Value& val, HintType hint) const
{
	if (hint == HINT_VEC2F && myValue.getNum() >= 2) {
		Vec2f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_VEC3F && myValue.getNum() >= 3) {
		Vec3f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_VEC4F && myValue.getNum() >= 4) {
		Vec4f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_ROTATION && myValue.getNum() >= 4) {
		Rotation v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_COLOR3F && myValue.getNum() >= 3) {
		Color3f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_COLOR4F && myValue.getNum() >= 3) {
		Color4f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		if ( myValue.getNum() >= 4 )
		{
			v[3] = (float) myValue[3];
		}
		else
		{
			// be very tolerant of the incoming value, just add add a transparency value if there are 3 floats
			v[3] = 1.0f;
		}
		val.setValue(Value(v));
		return OK;
	}

	return MFField::getValue(val, hint);
	return OK;
}

ResultType
MFDouble::initializeClass()
{
	return OK;
}

ResultType
MFDouble::finalizeClass()
{
	return OK;
}

ResultType
MFDouble::getValue(Value& val, HintType hint) const
{
	if (hint == HINT_VEC2F && myValue.getNum() >= 2) {
		Vec2f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_VEC3F && myValue.getNum() >= 3) {
		Vec3f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_VEC4F && myValue.getNum() >= 4) {
		Vec4f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_ROTATION && myValue.getNum() >= 4) {
		Rotation v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_COLOR3F && myValue.getNum() >= 3) {
		Color3f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		val.setValue(Value(v));
		return OK;
	}

	if (hint == HINT_COLOR4F && myValue.getNum() >= 4) {
		Color4f v;
		v[0] = (float) myValue[0];
		v[1] = (float) myValue[1];
		v[2] = (float) myValue[2];
		v[3] = (float) myValue[3];
		val.setValue(Value(v));
		return OK;
	}

	return MFField::getValue(val, hint);
	return OK;
}

