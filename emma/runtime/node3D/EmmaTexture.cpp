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
#include "EmmaTexture.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaTransformNode.h"
#include "EmmaMaterialNode.h"
#include "EmmaSurfaceNode.h"

using namespace Emma;
using namespace Fusion;

ResultType
Texture::initializeClass()
{
    ///  field SFSurfaceNode surface NULL
    ///  field SFBoolean     repeatS          true
    ///  field SFBoolean     repeatT          true
    ///  field SFString      pixelFilter      "LINEAR"
    ///  field SFString      mipmapFilter     "LINEAR"
    ///  field SFFloat       mipmapLODBias    0.0
	/// 
    ///  field SFString      colorFunction    "MODULATE"
    ///  field MFString      colorSource      [ "INPUT", "TEXTURE" ]
    ///  field MFString      colorOperand     [ "COLOR", "COLOR" ]
    ///  field SFString      alphaFunction    "MODULATE"
    ///  field MFString      alphaSource      [ "INPUT", "TEXTURE" ]
    ///  field MFString      alphaOperand     [ "ALPHA", "ALPHA" ]
	///  field SFBoolean	 decal			  false
	///
    ///  field SFTextureTransform textureTransform NULL
	registerField("surface", "SFNode");
	registerField("repeatS", "SFBoolean", Value(true) );
	registerField("repeatT", "SFBoolean", Value(true) );
	registerField("pixelFilter", "SFString", Value("LINEAR") );
	registerField("mipmapFilter", "SFString", Value("LINEAR") );
	registerField("mipmapLODBias", "SFFloat", 0 );

	registerField("colorFunction", "SFString", Value("MODULATE") );
	registerField("colorSource", "MFString");
	registerField("colorOperand", "MFString");
	registerField("alphaFunction", "SFString", Value("MODULATE") );
	registerField("alphaSource", "MFString");
	registerField("alphaOperand", "MFString");
	registerField("decal", "SFBoolean", Value(false) );

	registerField("textureTransform", "MFNode");
	return OK;
}

ResultType
Texture::finalizeClass()
{
	return OK;
}

ResultType
Texture::endFieldFiring(const char* property, const Fusion::Value& value)
{
	// if surface fires, call that node with 'setParent(this)'
	if ( !strcmp(property, "surface") )
	{
		SurfaceNode* s = dynamic_cast<SurfaceNode*>(value.getObject());
		// This should be a Node
		assert(NULL!=s);
		if ( s )
		{
			s->setParent(this);
		}
	}

	// parent of this is 'Material'
	// CFM - We need to remember our Material parent (with setParent() call???)
	if (myParent != NULL)
	{
		MaterialNode* tempMat = dynamic_cast<MaterialNode*>(myParent);
		if ( tempMat->getIRenderable() )
		{
			tempMat->getIRenderable()->cleanup();
			tempMat->getIRenderable()->processAssets(NULL);
		}
	}

	return OK;
}

void Texture::setParent(Node* p)
{
	// remember the parent material to use when something changes in this node
	myParent = p;
}


ResultType
Texture::childFieldFired(Node* node, const char* property, const Fusion::Value& value)
{
	endFieldFiring(property, value);
	return OK;
}

