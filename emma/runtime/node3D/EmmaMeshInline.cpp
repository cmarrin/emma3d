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
#include "EmmaMeshInline.h"
#include "EmmaMeshAnimation.h"
#include "EmmaMeshBone.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaTransformNode.h"

using namespace Emma;
using namespace Fusion;

ResultType
MeshInline::initializeClass()
{
	//			field    SFURL					url					""
	//			field    MFMeshAnimation		currentAnimations	[ ]
	//			field    MFMeshBone				bones				[ ]
	//			field    SFTimerNode			timer				NULL
	//			field	 SFBoolean				castShadows			true
	///			field	 MFString				assetURLs			[ ]
	///			field	 SFBoolean				normalizeNormals	false
	//			eventOut SFEnumeration			loadStatus
	//			eventOut SFTime					loadTime
	//			eventOut MFMeshAnimationInfo	animations
	registerField("url",					"SFURL",		Value("") );
	registerField("currentAnimations",		"MFNode");
	registerField("bones",					"MFNode");
	registerField("timer",					"SFNode");
	registerField("castShadows",			"SFBoolean",	Value(true) );
	registerField("assetURLs",				"MFString");
	registerField("normalizeNormals",		"SFBoolean",	Value(false) );

	registerField("loadStatus",				"SFString");
	registerField("loadTime",				"SFDouble");
	registerField("animations",				"MFNode");

	registerFunction("start", &MeshInline::start);
	registerFunction("update", &MeshInline::update);
	registerFunction("stop", &MeshInline::stop);
	registerFunction("getDuration", &MeshInline::getDuration);
	return OK;
}

ResultType
MeshInline::finalizeClass()
{
	return OK;
}

ResultType
MeshInline::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "MeshInline::initialize");

	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, OGRE_MESHINLINE_ASSET);

	// call our children to initialize themselves properly from our loaded assets
	_initializeChildren();

	return (NULL!=myRenderable) ? OK : FAILED;
}

void MeshInline::_initializeChildren()
{
	// initialize mesh animations
	Value val;
	getProperty("currentAnimations", val);
	MFNode* nodes = dynamic_cast<MFNode*>(val.getObject());

	if ( nodes )
	{
		uint32_t num = nodes->getNum();
		for ( uint32_t i=0;i<num;i++)
		{
			nodes->get1Value(i, val);
			MeshAnimation* temp = dynamic_cast<MeshAnimation*>(val.getObject());

			if ( temp )
			{
				IRenderable* childR = temp->postProcess(myRenderable);
				assert(childR);
			}
		}
	}
	// initialize mesh bones
	getProperty("bones", val);
	nodes = dynamic_cast<MFNode*>(val.getObject());

	if ( nodes )
	{
		uint32_t num = nodes->getNum();
		for ( uint32_t i=0;i<num;i++)
		{
			nodes->get1Value(i, val);
			MeshBone* temp = dynamic_cast<MeshBone*>(val.getObject());

			if ( temp )
			{
				IRenderable* childR = temp->postProcess(myRenderable);
				assert(childR);
			}
		}
	}
}

ResultType
MeshInline::beginFieldFiring(const char* property, const Fusion::Value& value)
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
MeshInline::start(IObject* timer)
{
	// called when timer starts running
}

void
MeshInline::update(IObject* timer)
{
	// called before each frame is rendered while the timer is running
	if (timer) {
		Value frac, mt;
		timer->getProperty("fraction", frac);
		timer->getProperty("mediaTime", mt);

		//IInstance::log(LINFO,NODE3D, L"MeshInline::update fired : fraction=%f, mediaTime=%f", frac.getNumber(), mt.getNumber());
		// tell active animation states to update their positions
		Value val;
		getProperty("currentAnimations", val);
		assert(val.getType()==Value::T_OBJECT);
		MFNode* nodes = dynamic_cast<MFNode*>(val.getObject());
		uint32_t num = nodes->getNum();
		for ( uint32_t i=0;i<num;i++)
		{
			nodes->get1Value(i, val);
			MeshAnimation* temp = dynamic_cast<MeshAnimation*>(val.getObject());
			if (temp != NULL) {
				temp->setProperty("position",frac.getNumber());
			}
		}
	}
}

void
MeshInline::stop(IObject* timer)
{
	// called when the timer has stopped
}

double
MeshInline::getDuration()
{
	//assert(myMaxAnimationLength>0);
	// this should return the actual duration of the animation (current? total?)
	return 1.0; //myMaxAnimationLength;
}
