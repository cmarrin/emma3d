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

#include "EmmaExamineNavigator.h"
#include "EmmaExploreNavigator.h"
#include "EmmaIInstance.h"
#include "EmmaNavigatorNode.h"
#include "EmmaViewers.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

extern "C" {
	EMMADIRECT_EXPORT IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Viewers::newClassObject();
	}
}

ResultType
Viewers::initializeClass()
{
	getEngine()->registerGlobalObject("NavigatorNode", NavigatorNode::newClassObject());
	setProperty("ExamineNavigator", ExamineNavigator::newClassObject());
	setProperty("ExploreNavigator", ExploreNavigator::newClassObject());
	return OK;
}

ResultType
Viewers::finalizeClass()
{
	return OK;
}

