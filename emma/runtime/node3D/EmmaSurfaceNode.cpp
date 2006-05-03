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
#include "EmmaSurfaceNode.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaTransformNode.h"

using namespace Emma;
using namespace Fusion;

ResultType
SurfaceNode::initializeClass()
{
    ///		field SFInt32 width 0
    ///		field SFInt32 height 0
    ///		field SFInt32 maxWidth 1024
    ///		field SFInt32 maxHeight 1024
    ///		field SFBoolean mipmap false
	registerField("width",			"SFInt32", 0);
	registerField("height",			"SFInt32", 0);
	//registerField("maxWidth",		"SFInt32", 1024);
	//registerField("maxHeight",		"SFInt32", 1024);
	return OK;
}

ResultType
SurfaceNode::finalizeClass()
{
	return OK;
}

ResultType
SurfaceNode::initialize()
{
	return OK;
}

void SurfaceNode::setParent(Node* p)
{
	myParent = p;
}

// Whenever an ImageSurface or a SceneSurface fires
// Tell the parent something changed down here

ResultType
SurfaceNode::endFieldFiring(const char* property, const Fusion::Value& value)
{
	// parent of this is 'Texture' and parent of it is 'Material'
	if (myParent != NULL)
	{
		myParent->childFieldFired(this, property, value);
	}
	return OK;
}