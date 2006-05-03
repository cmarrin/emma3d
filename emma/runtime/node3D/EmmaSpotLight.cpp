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
#include "EmmaSpotLight.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"

using namespace Emma;
using namespace Fusion;

ResultType
SpotLight::initializeClass()
{
	//  field        SFVec3f        direction   0, 0, -1
	//  field        SFFloat        beamWidth	0.261799395		// halfAngle, inside of spotlight cone (== Ogre InnerAngle)
	//  field        SFFloat        cutOffAngle	0.34906584		// halfAngle, outside of  spotlight cone (== Ogre OuterAngle)
	//  field        SFFloat        fallOff     1.0        // Ogre's spotlight cone falloff factor,  1.0 == linear falloff                                                            // less 

	registerField("direction",		"SFVec3f", Value(Vec3f(0,0,-1)) );
	registerField("beamWidth",		"SFFloat", 0.261799395 );
	registerField("cutOffAngle",	"SFFloat", 0.34906584 );
	registerField("fallOff",		"SFFloat", 1 );
	return OK;
}

ResultType
SpotLight::finalizeClass()
{
	return OK;
}

ResultType
SpotLight::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "SpotLight::initialize");
	
	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, OGRE_SPOTLIGHT_ASSET);

	return (NULL!=myRenderable) ? OK : FAILED;
}

ResultType
SpotLight::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( NULL!= myRenderable )
	{
		myRenderable->beginFieldFiring(property, value);
	}
	return OK;
}