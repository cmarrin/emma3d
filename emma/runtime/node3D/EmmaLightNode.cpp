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
#include "EmmaLightNode.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaTransformNode.h"

using namespace Emma;
using namespace Fusion;

ResultType
LightNode::initializeClass()
{
	//  field        SFColor3f    color				white
	//  field        SFColor3f    specularColor     white

	registerField("color",			"SFColor3f", Value( Color3f(1,1,1) ) );
	registerField("specularColor",	"SFColor3f", Value( Color3f(1,1,1) ) );
	registerField("on",				"SFBoolean", Value(true) );
	return OK;
}

ResultType
LightNode::finalizeClass()
{
	return OK;
}

void
LightNode::setParent(IParent* parent)
{
	assert(myRenderable != NULL);
	if (myRenderable == NULL){
		return;
	}

	if (parent != NULL) {
		// Notify new parent RenderableGroup that I am created !!
		if ( NULL!= parent ){
			IRenderableGroup* g = parent->get_IRenderableGroup();
			assert(NULL!=g);
			if (g != NULL){
				g->attach(myRenderable);
			}
		}
	}
	else {
		// detach
		if (myRenderable->getParent() != NULL) {
			myRenderable->getParent()->detach(myRenderable);
		}
	}
}