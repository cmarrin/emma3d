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
#include "EmmaTransformNode.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaBox3f.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

ResultType
TransformNode::initializeClass()
{
	//			field SFVec3f				translation			0 0 0
	//			field SFRotation			rotation			0 1 0 0
	//			field SFVec3f				center				0 0 0
	//			field SFVec3f				scale				1 1 1
	//			field SFRotation			scaleOrientation	0 1 0 0
	///			field SFBoolean				visible				true
	///			field SFBoolean				trackMouse			false
	///			field SFDouble				clickTime
	///			field SFString				pickEvent		    //ENTERED, OVERMOVED, OVERBUTTONDOWN, OVERBUTTONDOWNMOVED,  OVERBUTTONUP, EXITED

	registerField("translation",		"SFVec3f",		Value(Vec3f(0,0,0)));
	registerField("rotation",			"SFRotation",	Value(Rotation(Vec3f(0,0,0),0)));
	registerField("center",				"SFVec3f",		Value(Vec3f(0,0,0)));
	registerField("scale",				"SFVec3f",		Value(Vec3f(1,1,1)));
	registerField("scaleOrientation",	"SFRotation",	Value(Rotation(Vec3f(0,0,0),0)));
	registerField("visible",			"SFBoolean",	Value(true));
	registerField("pickable",			"SFBoolean",	Value(false));
	registerField("pickTransparent",	"SFBoolean",	Value(true));
	registerField("clickTime",			"SFDouble");
	registerField("pickEvent",			"SFString",		Value(String("NONE")) );

	registerField("__content",			"MFNode");

	registerFunction("localToWorld", &TransformNode::_localToWorld);
	registerFunction("worldToLocal", &TransformNode::_worldToLocal);

	registerFunction("get_IRenderableGroup", &IParent::get_IRenderableGroup);
	registerFunction("get_translation", &ITransform::get_translation);
	registerFunction("set_translation", &ITransform::set_translation);
	registerFunction("setContent", &IParent::setContent);
	registerFunction("getNumChildren", &IParent::getNumChildren);
	registerFunction("getChild", &IParent::getChild);

	registerInterface("IParent", IPARENT, "");
	registerInterface("ITransform", ITRANSFORM, "");

	return OK;
}

ResultType
TransformNode::finalizeClass()
{
	return OK;
}

// if this node doesn't have a parent, it will hang from the root
// all transform nodes initially hang from the root
// if they have a parent, they get re-parented
// this is like this because of the order of initialization
// each entity calls 'attach' and at that instant
// the transform node has to have a renderablegroup(ogre scenenode) already created
// and ready
ResultType
TransformNode::preInitialize()
{
	IInstance::log(L_DEBUG,M_NODECORE, "%s::preInitialize (%hx)", getName().getString(), this);

	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	assert(NULL!=IInstance::getIInstance()->getRenderManager()->getRootRenderableGroup());

	// call the render manager to create a corresponding renderable group
	myRenderableGroup = IInstance::getIInstance()->getRenderManager()->getRootRenderableGroup()->createRenderableGroup(IInstance::getIInstance(), this);

	return (NULL!=myRenderableGroup) ? OK : FAILED;
}

// If this node has a parent, then re-parent this renderable group under that parent renderable group
void
TransformNode::setParent(IParent* parent)
{
	assert(myRenderableGroup);
	if (parent != NULL) {
		// create a new renderable group as a child of the parent renderable group
		if (NULL!= parent){

			IRenderableGroup* g = parent->get_IRenderableGroup();

			if (g != NULL){
				myRenderableGroup->reparentRenderableGroup(g);
				_callParentTransformChangedOnChildren();
			}
		}
	}
	else {
		// remove this from the parent
		if (myRenderableGroup->getParent() != NULL){
			myRenderableGroup->removeRenderableGroup(myRenderableGroup->getParent());
			_callParentTransformChangedOnChildren();
		}
	}
}

void
TransformNode::setContent(const Fusion::Value& content)
{
	// toss the parent for the old kids
	Value kids;
	getProperty("__content", kids);
	for (uint32_t i = 0; i < kids.getNum(); ++i) {
		Value kid;
		kids.getProperty(i, kid);
		IChild* child = kid.isObject() ? dynamic_cast<IChild*>(kid.getObject()->queryInterface("IChild")) : NULL;

		if (child != NULL) {
			child->setParent(NULL);
		}
	}

	// now set the parent for all the new kids
	setProperty("__content", content);
	getProperty("__content", kids);

	for (uint32_t i = 0; i < kids.getNum(); ++i) {
		Value kid;
		kids.getProperty(i, kid);
		IChild* child = kid.isObject() ? dynamic_cast<IChild*>(kid.getObject()->queryInterface("IChild")) : NULL;

		if (child != NULL) {
			child->setParent(this);
		}
	}
}

ResultType
TransformNode::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	Value val;
	if ( strcmp(property, "translation") == 0 && ( OK == getProperty("translation",val) ) )
	{
		// check if the value has really changed
		Vec3f vec(0,0,0);
		val.getValue(vec);
		Vec3f vecNew(0,0,0);
		value.getValue(vecNew);
		if ( fabs( (float)(vecNew[0]-vec[0])) > 0.001 || fabs((float)(vecNew[1]-vec[1])) > 0.001 || fabs( (float)(vecNew[2]-vec[2]) ) > 0.001 ) 
		{
			// tell our children that their parent transform have changed
			mybTransformChanged = true;
		}
	}
	else if ( strcmp(property, "rotation") == 0 && ( OK == getProperty("rotation",val) ) )
	{
		// check if the value has really changed
		Rotation rot;
		val.getValue(rot);
		Rotation rotNew;
		value.getValue(rotNew);
		if ( !rot.equals(rotNew,0.01f) )
		if ( fabs( (float)(rotNew[0]-rot[0])) > 0.001 || fabs((float)(rotNew[1]-rot[1])) > 0.001 || fabs( (float)(rotNew[2]-rot[2]) ) > 0.001 || fabs( (float)(rotNew[3]-rot[3]) ) > 0.001 ) 
		{
			// tell our children that their parent transform have changed
			mybTransformChanged = true;
		}
	}
 	else if ( strcmp(property, "scale") == 0 && ( OK == getProperty("scale",val) ) )
	{
		// check if the value has really changed
		Vec3f vec(0,0,0);
		val.getValue(vec);
		Vec3f vecNew(0,0,0);
		value.getValue(vecNew);
		if ( fabs( (float)(vecNew[0]-vec[0])) > 0.001 || fabs((float)(vecNew[1]-vec[1])) > 0.001 || fabs( (float)(vecNew[2]-vec[2]) ) > 0.001 ) 
		{
			// tell our children that their parent transform have changed
			mybTransformChanged = true;
		}
	}

	if ( NULL!= myRenderableGroup )
	{
		myRenderableGroup->beginFieldFiring(property, value);
	}

	return OK;
}

ResultType
TransformNode::endFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( mybTransformChanged )
	{
		_callParentTransformChangedOnChildren();
	}
	mybTransformChanged = false;
	return OK;
}

void 
TransformNode::parentTransformChanged(Fusion::IObject* parent)
{
	// pass this onto the children of this node
    _callParentTransformChangedOnChildren();
}

static IRenderableGroup *
_findSceneRoot(IRenderableGroup *g) 
{
	if (NULL == g || g->isRoot() ) {
		return g;
	}
	else {
		IRenderableGroup *parent = g->getParent();
		if ( NULL == parent ) {
			return g;
		} else {
			// recurse
			return _findSceneRoot(parent);
		}
	}
}

IObject* 
TransformNode::getSceneRoot()
{
	IRenderableGroup *g = _findSceneRoot(myRenderableGroup);
	return g->getObject();
}

bool
TransformNode::localToWorld(const Vec3f& localPos, Vec3f& worldPos)
{
	return myRenderableGroup->localToWorld(localPos, worldPos);
}

bool
TransformNode::worldToLocal(const Vec3f& worldPos, Vec3f& localPos)
{
	return myRenderableGroup->worldToLocal(worldPos, localPos);
}

int32_t
TransformNode::getNumChildren() const
{
	Value val;
	getProperty("__content", val);
	return (int32_t) val.getNum();
}

Fusion::IObject*
TransformNode::getChild(int32_t i)
{
	Value val;
	getProperty("__content", val);
	if (i < 0 || i >= (int32_t) val.getNum()) {
		return NULL;
	}

	val.getProperty(i, val);
	return val.getObject();
}


