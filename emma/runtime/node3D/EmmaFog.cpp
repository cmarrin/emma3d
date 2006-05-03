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

#include "EmmaFog.h"
#include "EmmaIRenderManager.h"
#include "EmmaIInstance.h"

using namespace Emma;
using namespace Fusion;

ResultType
Fog::initializeClass()
{
	//			field	SFString		fogMode	"FOG_NONE"
	//											FOG_NONE 	No fog.
	//											FOG_EXP 	Fog density increases exponentially from the camera (fog = 1/e^(distance * density)).
	//											FOG_EXP2 	Fog density increases at the square of FOG_EXP, i.e. even quicker (fog = 1/e^(distance * density)^2).
	//											FOG_LINEAR 	Fog density increases linearly between the start and end distances.
	//
	//			field	SFColor			fogColor
	//			field	SFFloat			expDensity	0.001
	//			field	SFFloat			linearStart	0.0
	//			field	SFFloat			linearEnd	1.0

	registerField("fogMode", "SFString", Value("FOG_NONE") );
	registerField("fogColor", "SFColor3f", Value(Color3f(1,1,1)) );
	registerField("expDensity", "SFFloat", 0.001);
	registerField("linearStart", "SFFloat", 0);
	registerField("linearEnd", "SFFloat", 1);
	return OK;
}

ResultType
Fog::finalizeClass()
{
	return OK;
}

ResultType	Fog::initialize()
{
	return OK;
}

ResultType
Fog::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	IInstance::getIInstance()->getRenderManager()->setProperty(property, value);
	return OK;
}