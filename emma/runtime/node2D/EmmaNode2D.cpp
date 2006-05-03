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

#include "EmmaNode2D.h"
#include "EmmaText2D.h"
#include "EmmaSvgInline.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

extern "C" {
	EMMADIRECT_EXPORT IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Node2D::newClassObject();
	}
}

ResultType
Node2D::initializeClass()
{
	// first load the aggrendermanager
	getEngine()->registerGlobalObject("Text2D",		Text2D::newClassObject());
	getEngine()->registerGlobalObject("SvgInline",	SvgInline::newClassObject());
	return OK;
}

ResultType
Node2D::finalizeClass()
{
	return OK;
}

