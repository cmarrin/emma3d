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

#include "EmmaSFMatrix3D.h"
#include "FusionValue.h"

using namespace Emma;
using namespace Fusion;

ResultType
SFMatrix3D::finalizeClass()
{
	return OK;
}

ResultType
SFMatrix3D::toString(String& s) const
{
	s += "[ ";
	s += myValue[0][0]; s += " "; s += myValue[0][1]; s += " "; s += myValue[0][2]; s += " "; s += myValue[0][3]; s += ", ";
	s += myValue[1][0]; s += " "; s += myValue[1][1]; s += " "; s += myValue[1][2]; s += " "; s += myValue[1][3]; s += ", ";
	s += myValue[2][0]; s += " "; s += myValue[2][1]; s += " "; s += myValue[2][2]; s += " "; s += myValue[2][3]; s += ", ";
	s += myValue[3][0]; s += " "; s += myValue[3][1]; s += " "; s += myValue[3][2]; s += " "; s += myValue[3][3]; s += " ";
	s += " ]";
    
	return OK;
}

ResultType
SFMatrix3D::initializeClass()
{
	registerFunction("invert", &SFMatrix3D::invert);
	registerFunction("transpose", &SFMatrix3D::transpose);
	registerFunction("makeIdentity", &SFMatrix3D::makeIdentity);
	registerFunction("setRotate", &SFMatrix3D::setRotate);
	registerFunction("setTranslate", &SFMatrix3D::setTranslate);
	registerFunction("setScale", &SFMatrix3D::setScale);
	registerFunction("rotate", &SFMatrix3D::rotate);
	registerFunction("translate", &SFMatrix3D::translate);
	registerFunction("scale", &SFMatrix3D::scale);
	registerFunction("lookAt", &SFMatrix3D::lookAt);
	registerFunction("multRight", &SFMatrix3D::multRight);
	registerFunction("multLeft", &SFMatrix3D::multLeft);
	registerFunction("multVecMatrix", &SFMatrix3D::multVecMatrix);
	registerFunction("multMatrixVec", &SFMatrix3D::multMatrixVec);
	return OK;
}

ResultType
SFMatrix3D::initialize()
{
	Args args(getEngine());
	if (args.getNum() < 17)
		return OK;

	float tmpMat[16];
	for ( int i=0; i<16; i++ ) {
		tmpMat[i] = (float) args.getNumber(i + 2);
	}
	return setValue(tmpMat) ? OK : FAILED;
}

ResultType
SFMatrix3D::getValue(Fusion::Value& val, Fusion::HintType hint) const
{
	// only handle STRING hint
	if (hint == HINT_STRING) {
		String s;
		toString(s);
		val.setValue(s);
		return OK;
	}

	// just wrap self
	val.setValue(static_cast<IObject*>(const_cast<SFMatrix3D*>(this)));
	return OK;
}

ResultType	
SFMatrix3D::setValue(const Fusion::Value& val)
{
	IObject *obj = val.getObject();
	if ( NULL == obj ) return FAILED;
	if ( NULL == dynamic_cast<SFMatrix3D*>(obj) ) return FAILED;
	myValue = dynamic_cast<SFMatrix3D*>(obj)->myValue;
	return OK;
}


void 
SFMatrix3D::rotate(const Fusion::Rotation &rot)
{
	SFMatrix3D *m = new SFMatrix3D();
	m->setRotate(rot);
	setValue(multRight(m));
}

void 
SFMatrix3D::translate(const Fusion::Vec3f& trans)
{
	SFMatrix3D *m = new SFMatrix3D();
	m->setTranslate(trans);
	setValue(multRight(m));
}

void 
SFMatrix3D::scale(const Fusion::Vec3f& scale)
{
	SFMatrix3D *m = new SFMatrix3D();
	m->setScale(scale);
	setValue(multRight(m));
}

Value
SFMatrix3D::multLeft( const Value &mat )
{
	SFMatrix3D *m = NULL;
	if ( NULL != ( m = dynamic_cast<SFMatrix3D*>(mat.getObject()) ) ) {
		myValue.multLeft(m->myValue);
		return Value(this);
	}
	else {
		return Value();
	}
}

Value
SFMatrix3D::multRight( const Value &mat )
{
	Value v = mat.getObject();
	SFMatrix3D *m = NULL;
	if ( NULL != ( m = dynamic_cast<SFMatrix3D*>(mat.getObject()) ) ) {
		myValue.multRight(m->myValue);
		return Value(this);
	}
	else {
		return Value();
	}
}
