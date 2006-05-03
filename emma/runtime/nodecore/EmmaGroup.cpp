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

#include "EmmaIInstance.h"
#include "EmmaNodeCore.h"
#include "EmmaGroup.h"
#include "EmmaMFNode.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaIChild.h"

using namespace Emma;
using namespace Fusion;

ResultType
Group::initializeClass()
{
//    field MFNode				children			[ ]

	registerField("children", "MFNode");
	return OK;
}

ResultType
Group::finalizeClass()
{
	return OK;
}

ResultType
Group::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("children", property) == 0) {
		// toss the parent for the old kids
		Value kids;
		getProperty("children", kids);
		for (uint32_t i = 0; i < kids.getNum(); ++i) {
			Value kid;
			kids.getProperty(i, kid);
			IChild* child = kid.isObject() ? dynamic_cast<IChild*>(kid.getObject()->queryInterface("IChild")) : NULL;

			if (child != NULL) {
				child->setParent(NULL);
			}
		}

		// now set the parent for all the new kids
		for (uint32_t i = 0; i < value.getNum(); ++i) {
			Value kid;
			value.getProperty(i, kid);
			IChild* child = kid.isObject() ? dynamic_cast<IChild*>(kid.getObject()->queryInterface("IChild")) : NULL;

			if (child != NULL) {
				child->setParent(this);
			}
		}
	}
	else if (strcmp("visible", property) == 0 || strcmp("pickable", property) == 0) {
		// propagate to the children
		Value children;

		getProperty("children", children);
		uint32_t n = children.getNum();
		for (uint32_t i = 0; i < n; ++i) {
			Value obj;
			children.getProperty(i, obj);
			if (obj.isObject()) {
				obj.setProperty(property, value);
			}
		}
	}

	// call this to set 'transformChanged' flag
	TransformNode::beginFieldFiring(property, value);
	return OK;
}

ResultType
Group::initialize()
{
	IInstance::log(L_DEBUG,M_NODECORE, "%s::initialize (%hx)", getName().getString(), this);
	return OK;
}

int32_t
Group::getNumChildren() const
{
	Value val;
	getProperty("children", val);
	return TransformNode::getNumChildren() + (uint32_t) val.getNum();
}

Fusion::IObject*
Group::getChild(int32_t i)
{
	if (i < 0) {
		return NULL;
	}

	int32_t n = TransformNode::getNumChildren();

	if (i < n) {
		return TransformNode::getChild(i);
	}

	Value val;
	getProperty("children", val);
	if (i >= n + (int32_t) val.getNum()) {
		return NULL;
	}

	val.getProperty(i-n, val);
	return val.getObject();
}

