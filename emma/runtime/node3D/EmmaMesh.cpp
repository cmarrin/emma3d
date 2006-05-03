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

#include "EmmaNode3D.h"
#include "EmmaMesh.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaTransformNode.h"
#include "EmmaMeshInterpolator.h"

using namespace Emma;
using namespace Fusion;

ResultType
Mesh::initializeClass()
{
	///		field	MFFloat		vertex				[]
	///		field	MFInt32		index				[]
	///		field   SFString	meshType			"TRIANGLE_INDEXED"
	///		field   MFString	vertexDefinition	["FLOAT3", "POSITION"]
	///		field   SFString    vertexType			"DYNAMIC_WRITE_ONLY_DISCARDABLE"
	///		field   SFString    indexType			"STATIC_WRITE_ONLY"
	/// 	field	SFBoolean	castShadows			true

	registerField("vertex",			"MFFloat");
	registerField("index",			"MFInt32");
	registerField("meshType",		"SFString", Value("TRIANGLE_INDEXED") );
	registerField("vertexDefinition", "MFString");
	registerField("vertexType",		"SFString", Value("DYNAMIC_WRITE_ONLY_DISCARDABLE") );
	registerField("indexType",		"SFString", Value("STATIC_WRITE_ONLY") );
	registerField("castShadows",	"SFBoolean", Value(true) );
	registerField("timer", "SFNode");
	registerField("interpolators", "MFNode");

	registerFunction("start", &Mesh::start);
	registerFunction("update", &Mesh::update);
	registerFunction("stop", &Mesh::stop);
	registerFunction("getDuration", &Mesh::getDuration);
	return OK;
}

ResultType
Mesh::finalizeClass()
{
	return OK;
}

ResultType
Mesh::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "Mesh::initialize");

	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, EMMA_MESH_ASSET);

	return (NULL!=myRenderable) ? OK : FAILED;
}

ResultType
Mesh::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	if (strcmp("timer", property) == 0) {
		// we are adding or removing the timer, first remove the old one
		Value val;
		getProperty(property, val);
		if (val.isObject()) {
			val.getObject()->callProperty("removeClient", val, Value(this));
		}

		// now add to the new one
		IObject* timer = value.getObject();
		if (timer != NULL) {
			timer->callProperty("addClient", val, Value(this));
		}
	}

	if ( NULL!= myRenderable )
	{
		myRenderable->beginFieldFiring(property, value);
	}
	return OK;
}

void
Mesh::start(IObject* timer)
{
	// called when timer starts running
}

void
Mesh::update(IObject* timer)
{
	// called before each frame is rendered while the timer is running
	if (timer) {
		Value frac, mt;
		timer->getProperty("fraction", frac);
		timer->getProperty("mediaTime", mt);

		// tell active interpolators to update their positions

		Value val;
		getProperty("interpolators", val);
		assert(val.getType()==Value::T_OBJECT);
		MFNode* nodes = dynamic_cast<MFNode*>(val.getObject());
		uint32_t num = nodes->getNum();
		for ( uint32_t i=0;i<num;i++)
		{
			nodes->get1Value(i, val);
			MeshInterpolator* temp = dynamic_cast<MeshInterpolator*>(val.getObject());

			// if enabled
			//temp->update(this,frac.getNumber(),mt.getNumber());
		}
	}
}

void
Mesh::stop(IObject* timer)
{
	// called when the timer has stopped
}

double
Mesh::getDuration()
{
	return 1.0;
}
