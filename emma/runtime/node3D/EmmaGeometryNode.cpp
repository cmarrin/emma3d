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

#include "EmmaGeometryNode.h"
#include "EmmaIParent.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaIMaterial.h"

using namespace Emma;
using namespace Fusion;

ResultType GeometryNode::initializeClass()	
{ 
	///		field	MFString	customParameters	[ ]
	registerField("customParameters", "MFString");

	registerFunction("set_material", &IGeometry::set_material);
	registerFunction("setContent", &IGeometry::setContent);

	registerInterface("IGeometry", IGEOMETRY, "");

	return OK; 
}

ResultType GeometryNode::finalizeClass()		
{ 
	return OK; 
}

void 
GeometryNode::setParent(IParent* parent)
{
	if (myRenderable == NULL) {
		return;
	}

	if (parent == NULL) {
		// detach
		if (myRenderable->getParent() != NULL) {
			myRenderable->getParent()->detach(myRenderable);
		}
		return;
	}

	// Notify new parent RenderableGroup that I am created or removed !!
	if ( NULL!= parent ){
		IRenderableGroup* g = parent->get_IRenderableGroup();
		assert(NULL!=g);
		if (g != NULL){
			g->attach(myRenderable);
		}
	}

	// make sure the material is updated
	Value val;
	getProperty("__material", val);
	set_material(val.getObject());
}

bool
GeometryNode::localToWorld(const Fusion::Vec3f& localPos, Fusion::Vec3f& worldPos)
{
	IRenderableGroup* parent = myRenderable ? myRenderable->getParent() : NULL;
	return parent ? parent->localToWorld(localPos, worldPos) : false;
}

bool
GeometryNode::worldToLocal(const Fusion::Vec3f& worldPos, Fusion::Vec3f& localPos)
{
	IRenderableGroup* parent = myRenderable ? myRenderable->getParent() : NULL;
	return parent ? parent->worldToLocal(worldPos, localPos) : false;
}

void
GeometryNode::setContent(const Fusion::Value& content)
{
	Value val;
	content.getProperty(0, val);
	set_material(val.getObject());
}

void
GeometryNode::set_material(IObject* obj)
{ 
	IMaterial* mat = obj ? 
		dynamic_cast<IMaterial*>(obj->queryInterface("IMaterial")) : NULL;

	// establish the interface between the geometry and material.
	// first get rid of the old relationship
	Value val;

	getProperty("__material", val);
	IMaterial* oldmat = val.isObject() ? 
		dynamic_cast<IMaterial*>(val.getObject()->queryInterface("IMaterial")) : NULL;
	if (oldmat != NULL) {
		if (oldmat != mat) {
			// this is a different material altogether
			oldmat->removeGeometry(this);
			if (mat != NULL) {
				mat->addGeometry(this);
			}
			setProperty("__material", obj);
		}
	}
	else if (mat != NULL) {
		mat->addGeometry(this);
		setProperty("__material", obj);
	}

	// now set the name
	if (myRenderable != NULL) {
		myRenderable->setToResourceGroupMaterialName(); 

		if ( NULL!=mat )
		{
			String matName = mat->get_material().getString();
			if (!matName.isEmpty()) {
				myRenderable->setMaterialName(matName);
			}
		}
		else
		{
			// check if this is a manual emma mesh,
			if ( useResourceGroupMaterialName() )
			{
				// if it is, set the material to
				myRenderable->setToResourceGroupMaterialName(); 
			}
		}
	}
}
