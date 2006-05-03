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
#include "EmmaMaterialInline.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaTransformNode.h"

using namespace Emma;
using namespace Fusion;

ResultType
MaterialInline::initializeClass()
{
	//			field    MFString				url			""
	//			field	 SFString				name		""
	registerField("assetURLs", "MFString");
	registerField("name", "SFString", Value("") );
	return OK;
}

ResultType
MaterialInline::finalizeClass()
{
	return OK;
}

ResultType
MaterialInline::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "MaterialInline::initialize");
	
	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, OGRE_MATERIALINLINE_ASSET);

	return (NULL!=myRenderable) ? OK : FAILED;
}

ResultType
MaterialInline::endFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( NULL!= myRenderable )
	{
		myRenderable->beginFieldFiring(property, value);
	}

	// we do this after sending the material update to the 
	// renderable so the material name gets set in the 
	// renderable and is available when we do a getMaterialName
	if (strcmp(property, "name") == 0) {
		_updateGeometry();
	}

	return OK;
}