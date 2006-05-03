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
#include "EmmaXmaTranslator.h"



extern "C" {
	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Emma::XmaTranslator::newClassObject();
	}
}

using namespace Emma;
using namespace Fusion;

XmaTranslator::XmaTranslator()
{
}

XmaTranslator::~XmaTranslator()
{
}

ResultType
XmaTranslator::initializeClass()
{
	// Tell this instance we will handle 'mesh' streams.
	return IInstance::getIInstance()->registerStreamHandler("xma", "text/x-emma-xma", this);
}

ResultType
XmaTranslator::finalizeClass()
{
	return IInstance::getIInstance()->unregisterStreamHandler("xma", "text/x-emma-xma");
}


ResultType
XmaTranslator::initialize()
{
	return OK;
}

ResultType
XmaTranslator::finalize()
{
	return OK;
}
