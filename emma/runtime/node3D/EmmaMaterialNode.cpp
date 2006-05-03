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

#include "EmmaMaterialNode.h"
#include "EmmaIGeometry.h"
#include "EmmaIMaterial.h"

using namespace Emma;
using namespace Fusion;

ResultType MaterialNode::initializeClass()	
{ 
	registerFunction("get_material", &IMaterial::get_material);
	registerFunction("set_material", &IMaterial::set_material);
	registerFunction("addGeometry", &IMaterial::addGeometry);
	registerFunction("removeGeometry", &IMaterial::removeGeometry);

	registerInterface("IMaterial", IMATERIAL, "");
	return OK; 
}

ResultType MaterialNode::finalizeClass()		
{ 
	return OK; 
}

void
MaterialNode::addGeometry(Fusion::IObject* obj)
{
	if (obj == NULL) {
		return;
	}

	// add the node to the __geometry list
	Args args(getEngine());

	Value list;
	getProperty("__geometry", list);
	if (list.isNil()) {
		// create it
		args.createTable();
		list = args[-1];
		args.pop();
		setProperty("__geometry", list);
	}

	// add it with a lightuserdata of the pointer as the key
	args.push(list);
	args.push((void*) obj);
	args.push(obj);
	args.setTable(-3);
	args.pop();
}

void
MaterialNode::removeGeometry(Fusion::IObject* obj)
{
	Args args(getEngine());

	Value list;
	getProperty("__geometry", list);
	if (list.isNil()) {
		return;
	}

	args.push(list);
	args.push((void*) obj);
	args.push();
	args.setTable(-3);
	args.pop();
}

void
MaterialNode::_updateGeometry()
{
	// send this material to all its client
	// geometry so they can update
	Value list;
	getProperty("__geometry", list);
	if (!list.isNil()) {
		for (PropertyIter i(list); !i.isDone(); i.next() ) {
			IGeometry* geom = dynamic_cast<IGeometry*>(i.value().getObject());
			if (geom != NULL) {
				geom->set_material(this);
			}
		}
	}
}



