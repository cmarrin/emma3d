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
#include "EmmaMeshBone.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"

using namespace Emma;
using namespace Fusion;

ResultType
MeshBone::initializeClass()
{
	/// 	field	SFVec3f		position	0,0,0
	/// 	field	SFRotation	rotation	0,1,0, 0
	/// 	field	SFString	name		""
	registerField("position",	"SFVec3f",		Value(Vec3f(-1.0,-1.0,-1.0)));
	registerField("rotation",	"SFRotation",	Value(Rotation(Vec3f(-1,-1,-1),-1)));
	registerField("name",		"SFString",		"" );
	return OK;
}

ResultType
MeshBone::finalizeClass()
{
	return OK;
}

ResultType	
MeshBone::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "MeshBone::initialize");
	return OK;
}

ResultType
MeshBone::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( myRenderable ) { 
		// tell the renderable to "addTime" to the Bone
		myRenderable->beginFieldFiring(property, value);
	}
	return OK;
}

IRenderable*
MeshBone::postProcess(IRenderable* r)
{
	// grab a pointer to the Bone structure inside this mesh
	// initialize the state of this from the mesh

	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, OGRE_MESHBONE_ASSET, r);

	return myRenderable;
}