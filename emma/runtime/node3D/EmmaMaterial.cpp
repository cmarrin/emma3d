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
#include "EmmaMaterial.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaTransformNode.h"
#include "EmmaTexture.h"

using namespace Emma;
using namespace Fusion;

ResultType
Material::initializeClass()
{
	///		field SFColor4f		ambient 0.2 0.2 0.2 1.0
    ///		field SFColor4f		diffuse 0.8 0.8 0.8 1.0
    ///		field SFColor4f		specular 0.0 0.0 0.0 0.0
    ///		field SFColor4f		emissive 0.0 .0 0.0 0.0
    ///		field SFFloat		shininess 0.2
    ///		field MFTexture		texture [ ]            // ordered list of Texture nodes, to support multitexturing
	registerField("ambient",	"SFColor4f",	Value( Color4f(0.2f,0.2f,0.2f,1.0f)) );
	registerField("diffuse",	"SFColor4f",	Value( Color4f(0.8f,0.8f,0.8f,1.0f)) );
	registerField("specular",	"SFColor4f",	Value( Color4f(0.0f,0.0f,0.0f,0.0f)) );
	registerField("emissive",	"SFColor4f",	Value( Color4f(0.0f,0.0f,0.0f,0.0f)) );
	registerField("shininess",	"SFFloat",		0.2f);
	registerField("texture",	"MFNode");
	registerField("sceneBlend", "SFString",		Value("NONE") ); //Value("ALPHA_BLEND") );
	registerField("depthCheck", "SFBoolean",	true );
	registerField("depthWrite", "SFBoolean",	true );
	return OK;
}

ResultType
Material::finalizeClass()
{
	return OK;
}

ResultType
Material::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "Material::initialize");
	
	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	// call the render manager to create a corresponding renderable
	// this renderable holds the material reference
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, EMMA_MATERIAL_ASSET);

	return (NULL!=myRenderable) ? OK : FAILED;
}

ResultType
Material::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	// if texture fires, call that node with 'setParent(this)'
	if ( !strcmp(property, "texture") )
	{
		Texture* s = dynamic_cast<Texture*>(value.getObject());
		// This should be a Node or NULL
		if ( s )
		{
			s->setParent(this);
		}
	}

	if ( NULL!= myRenderable )
	{
		myRenderable->beginFieldFiring(property, value);
	}
	return OK;
}