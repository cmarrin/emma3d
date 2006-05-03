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

#include "EmmaNodeCore.h"
#include "EmmaShape.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaIChild.h"

using namespace Emma;
using namespace Fusion;

ResultType
Shape::initializeClass()
{
//	field SFGeometryNode		geometry			NULL
//	field SFMaterialNode		material			NULL

	registerField("geometry", "SFNode");
	registerField("material", "SFNode");
	return OK;
}

ResultType
Shape::finalizeClass()
{
	return OK;
}

ResultType
Shape::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if (strcmp(property, "geometry") == 0 || strcmp(property, "material") == 0) {
		Value val;
		IGeometry* geom = NULL;
		IMaterial* mat = NULL;

		if (strcmp(property, "geometry") == 0) {
			// reparent the geom
			getProperty(property, val);
			IChild* g = val.isObject() ? dynamic_cast<IChild*>(val.getObject()->queryInterface("IChild")) : NULL;
			if (g != NULL) {
				g->setParent(NULL);
			}

			g = value.isObject() ? dynamic_cast<IChild*>(value.getObject()->queryInterface("IChild")) : NULL;
			if (g != NULL) {
				g->setParent(this);
			}

			if (value.isObject()) {
				geom = dynamic_cast<IGeometry*>(value.getObject()->queryInterface("IGeometry"));
			}
			getProperty("material", val);
			if (val.isObject()) {
				mat = dynamic_cast<IMaterial*>(val.getObject()->queryInterface("IMaterial"));
			}
		}
		else {
			if (value.isObject()) {
				mat = dynamic_cast<IMaterial*>(value.getObject()->queryInterface("IMaterial"));
			}
			getProperty("geometry", val);
			if (val.isObject()) {
				geom = dynamic_cast<IGeometry*>(val.getObject()->queryInterface("IGeometry"));
			}
		}

		// set the material on the geometry
		if (geom != NULL && mat != NULL) {
			geom->set_material(dynamic_cast<Object*>(mat));
		}
	}
	if ( NULL!= myRenderableGroup )
	{
		myRenderableGroup->beginFieldFiring(property, value);
	}
	// call this to set 'transformChanged' flag
	TransformNode::beginFieldFiring(property, value);
	return OK;
}

ResultType
Shape::initialize()
{
	//IInstance::log(L_DEBUG,M_NODECORE, "%s::initialize (%hx)", getName().getString(), this);

	return OK;
}

void 
Shape::parentTransformChanged(Fusion::IObject* parent)
{
	// pass this onto the geometry field of this node
	Value val;
	getProperty("geometry", val);

	if (val.getType()==Value::T_OBJECT)
	{
		Node* nodeGeo = dynamic_cast<Node*>(val.getObject());
		if ( nodeGeo )
		{
			nodeGeo->parentTransformChanged(this);
		}
	}
}

Fusion::IObject*
Shape::getChild(int32_t i)
{
	if (i < 0) {
		return NULL;
	}

	int32_t n = TransformNode::getNumChildren();

	if (i < n) {
		return TransformNode::getChild(i);
	}

	if (i >= n + 1) {
		return NULL;
	}

	Value val;
	val.getProperty("geometry", val);
	return val.getObject();
}

