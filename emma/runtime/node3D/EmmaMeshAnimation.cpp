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

#include "EmmaNode3D.h"
#include "EmmaMeshAnimation.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"

using namespace Emma;
using namespace Fusion;

ResultType
MeshAnimation::initializeClass()
{
	//			field    SFBoolean			enabled				true
	//			field    SFFloat			weight				1.0
	//			field	 SFDouble			position			0.0
	//			field    SFDouble			length				-1.0
	//			field	 SFBoolean			loop				true
	//			eventOut SFString			name
	registerField("enabled",	"SFBoolean",	true );
	registerField("weight",		"SFFloat",		1.0 );
	registerField("position",	"SFDouble",		0.0 );
	registerField("length",		"SFDouble",		0.0 );
	registerField("loop",		"SFBoolean",	true );
	registerField("name",		"SFString",		"" );
	return OK;
}

ResultType
MeshAnimation::finalizeClass()
{
	return OK;
}

ResultType	
MeshAnimation::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "MeshAnimation::initialize");
	return OK;
}

ResultType
MeshAnimation::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( myRenderable ) { 
		// tell the renderable to "addTime" to the animation
		myRenderable->beginFieldFiring(property, value);
	}
	return OK;
}

IRenderable*
MeshAnimation::postProcess(IRenderable* r)
{
	// grab a pointer to the animationstate structure inside this mesh
	// initialize the state of this from the mesh

	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, OGRE_MESHANIMATION_ASSET, r);

	return myRenderable;
}