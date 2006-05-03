/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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

#include "EmmaEnvironment.h"
#include "EmmaViewpoint.h"
#include "EmmaIRenderManager.h"
#include "EmmaIInstance.h"
#include "EmmaIParent.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaCamera.h"
#include "EmmaMFNode.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

Environment::Environment() 
	: myScene(NULL)
{
}

Environment::~Environment()
{
}

ResultType
Environment::initializeClass()
{
	//		field    SFString			shadingModel		""
	//		field    SFString			shadowTechnique		""
	//		field    SFDouble			particleTimeFactor	""
	//		field	SFString			detailLevel "SOLID"		// or POINTS or WIREFRAME
	//		field	SFDouble			lodBias                 // level of detail bias factor
	//		field	SFColor3f			backgroundColor black
	//		field	SFColor3f			ambientColor	0.5,0.5,0.5
	//		field	SFBoolean			headlight		true
	//		field	SFNode				camera			Camera { ... }
	//      field   MFNode				viewpoints		[]
	///		field	SFURL				worldGeometry	""

	registerField("shadingModel",	"SFString",			Value("GOURAUD") );
	registerField("shadowTechnique","SFString",			Value("SHADOWTYPE_NONE") );
	registerField("particleTimeFactor", "SFDouble",		Value(1.0) );
	registerField("detailLevel",	"SFString",			Value("SOLID") );
	registerField("lodBias",		"SFDouble",			Value(1.0) );
	registerField("backgroundColor","SFColor3f",		Value(Color3f(0,0,0)) );
	registerField("ambientColor",	"SFColor3f",		Value(Color3f(0.5,0.5,0.5)) );
	registerField("headlight",		"SFBoolean",		Value(true) );
	registerField("camera",			"SFNode"/*SFCamera*/,Value(NULL));
	registerField("viewer",			"SFNode",			Value(NULL));
	registerField("viewpoints",		"MFNode");
	registerField("worldGeometry",	"SFURL",			Value("") );

	registerFunction("setIScene", &Environment::setIScene);
	
	return OK;
}

ResultType
Environment::finalizeClass()
{
	return OK;
}

ResultType
Environment::initialize()
{
	return OK;
}

ResultType
Environment::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( NULL != myScene ) {
		return myScene->setProperty(property, value);	
	}
	return OK;
}

void
Environment::setIScene( void *s )
{
	myScene = static_cast<IScene*>(s); 
	
	if ( NULL != myScene ) {
		// tell scene of my properties
		for ( Object::PropertyIter i(this); ! i.isDone(); i.next() ) {
			if ( i.key().isString() ) {
				myScene->setProperty( i.key(), i.value() );
			}
		}
	}		
}
