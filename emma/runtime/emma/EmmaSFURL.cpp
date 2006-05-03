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

#include "EmmaSFURL.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"
#include "FusionBasic.h"
#include "EmmaNode.h"

using namespace Emma;
using namespace Fusion;

ResultType
SFURL::initializeClass()
{
	registerFunction("getFileBase", &SFURL::getFileBase);
	registerFunction("resolve", &SFURL::resolve);
	return OK;
}

ResultType
SFURL::finalizeClass()
{
	return OK;
}

ResultType
SFURL::initialize()
{
	Args args(getEngine());

	// stack: self,filename,filebase
	Value val;
	if (args.getNum() >= 3) {
		const char* s = args.getString(-1);
		if (s != NULL) {
			myFileBase = String(s);
		}
		else {
			myFileBase = "";
		}

		// get rid of filebase arg so SFString can initialize the rest
		args.pop();
	}
	else {
		myFileBase = "";
	}

	if (args.getNum() < 2)
		return OK;

	args.get(-1,val);
	return setValue(val);
}

ResultType
SFURL::setValue(const Value& val)
{
	return setValue(val.getString()) ? OK : FAILED;
}

ResultType
SFURL::getValue(Value& s, HintType hint) const
{
	s.setValue(myValue);
	return OK;
}

bool
SFURL::setValue(const String& v)
{
	// resolve the name and then store it
	myFileName = v;
	String f = v.isEmpty() ? "" : IInstance::getIInstance()->resolveFileName(v, _getFileBase(), 0);
	myValue = f;
	return true;
}

String
SFURL::getFileBase() const
{
	String filename;
	getValue(filename);
	int32_t last = filename.last('/');
	return (last >= 0) ? filename.getSubString(0, last) : "";
}

String
SFURL::resolve(int32_t i)
{
	if (i < 0) {
		i = 0;
	}
	return myFileName.isEmpty() ? "" : IInstance::getIInstance()->resolveFileName(myFileName, _getFileBase(), i);
}

String
SFURL::_getFileBase()
{
	if (!myFileBase.isEmpty()) {
		return myFileBase;
	}

	// TODO-FB: CFM - we need to redo the whole filebase mechanism
	/*
	if (getOwner() != NULL) {
		IObject* top = getOwner()->getTop();
		if (top != NULL) {
			Value filebase;
			top->getProperty("__filebase", filebase);
			return filebase.getString();
		}
	}
	*/

	return Basic::getenv("$APP_DIR");
}


