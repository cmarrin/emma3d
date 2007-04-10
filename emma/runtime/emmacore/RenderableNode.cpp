/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
-------------------------------------------------------------------------*/

#include "RenderableNode.h"
#include "FusionEngine.h"
#include "Renderer2D.h"

class RenderableNode::Transform {
public:
	Transform() : myScale(1,1,1), myNeedsUpdate(false) { }
	
	Fusion::Vec3f&		modifyTranslation()				{ myNeedsUpdate = true; return myTranslation; }
	Fusion::Vec3f&		modifyScale()					{ myNeedsUpdate = true; return myScale; }
	Fusion::Vec3f&		modifyCenter()					{ myNeedsUpdate = true; return myCenter; }
	Fusion::Rotation&	modifyRotation()				{ myNeedsUpdate = true; return myRotation; }
	Fusion::Rotation&	modifyScaleOrientation()		{ myNeedsUpdate = true; return myScaleOrientation; }
	
	const Fusion::Vec3f&	getTranslation() const		{ return myTranslation; }
	const Fusion::Vec3f&	getScale() const			{ return myScale; }
	const Fusion::Vec3f&	getCenter() const			{ return myCenter; }
	const Fusion::Rotation&	getRotation() const			{ return myRotation; }
	const Fusion::Rotation&	getScaleOrientation() const	{ return myScaleOrientation; }

	Fusion::Matrix&		getMatrix()
	{
		if (myNeedsUpdate) {
			myMatrix.setValue(myTranslation, myRotation, myScale, myScaleOrientation, myCenter);
			myNeedsUpdate = false;
		}
		return myMatrix;
	}
	
	bool	isDirty()	{ return myNeedsUpdate; }
	
private:
	Fusion::Vec3f		myTranslation, myScale, myCenter;
	Fusion::Rotation	myRotation, myScaleOrientation;
	Fusion::Matrix		myMatrix;
	bool				myNeedsUpdate;
};
	


Fusion::ResultType
RenderableNode::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
RenderableNode::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
RenderableNode::initialize(int32_t nargs)
{
	Object::initialize(nargs);	
	return Fusion::OK;
}

RenderableNode::~RenderableNode()
{
}

bool
RenderableNode::inheritProperty(const Fusion::String& prop, Fusion::Value& val)
{
	val = getProperty(prop);
	if (!val.isUndefined())
		return true;
	
	if (myParent)
		return myParent->inheritProperty(prop, val);
		
	return false;
}

int
RenderableNode::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("translation", -2)) {
			if (!args[-1].getValue(getTransform()->modifyTranslation())) {
				getEngine()->log(Fusion::L_ERROR, "emcore", "invalid translation value '%s'", args[-1].getString().getString());
				getTransform()->modifyTranslation().setValue(0,0,0);
			}
		}
		if (args.isEqual("rotation", -2)) {
			if (!args[-1].getValue(getTransform()->modifyRotation())) {
				getEngine()->log(Fusion::L_ERROR, "emcore", "invalid rotation value '%s'", args[-1].getString().getString());
				getTransform()->modifyRotation().setValue(Fusion::Vec3f(0,0,1),0);
			}
		}
		if (args.isEqual("scale", -2)) {
			if (!args[-1].getValue(getTransform()->modifyScale())) {
				getEngine()->log(Fusion::L_ERROR, "emcore", "invalid scale value '%s'", args[-1].getString().getString());
				getTransform()->modifyScale().setValue(1,1,1);
			}
			// this protects against setting a vec2f value into scale
			if (getTransform()->getScale()[2] == 0)
				getTransform()->modifyScale()[2] = 1;
		}
		if (args.isEqual("scaleOrientation", -2)) {
			if (!args[-1].getValue(getTransform()->modifyScaleOrientation())) {
				getEngine()->log(Fusion::L_ERROR, "emcore", "invalid scaleOrientation value '%s'", args[-1].getString().getString());
				getTransform()->modifyScaleOrientation().setValue(Fusion::Vec3f(0,0,1),0);
			}
		}
		if (args.isEqual("center", -2)) {
			if (!args[-1].getValue(getTransform()->modifyCenter())) {
				getEngine()->log(Fusion::L_ERROR, "emcore", "invalid center value '%s'", args[-1].getString().getString());
				getTransform()->modifyCenter().setValue(0,0,0);
			}
		}
	}

	return Object::setIndex(l);
}

RenderableNode::Transform*
RenderableNode::getTransform()
{
	if (myTransform == NULL)
		myTransform = new Transform();
	return myTransform;
}

const Fusion::Matrix&
RenderableNode::getMatrix()
{
	static Fusion::Matrix identityMatrix;
	return myTransform ? myTransform->getMatrix() : identityMatrix;
}

bool
RenderableNode::isTransformDirty()
{
	return myTransform ? myTransform->isDirty() : false;
}

Renderer2D*
RenderableNode::getRenderer2D()
{
	Renderer2D* renderer = dynamic_cast<Renderer2D*>(getEngine()->getGlobal().getProperty("__renderer2D").getObject());
	if (renderer == NULL) {
		renderer = Renderer2D::create(0);
		getEngine()->getGlobal().setProperty("__renderer2D", renderer);
	}
	
	return renderer;
}

Fusion::Value
RenderableNode::getPropertyOrStyle(Fusion::Value& val, const Fusion::Id& id)
{
	// get the passed id from the value's properties or from its style
	Fusion::String style = val.getProperty("style").getString();
	Fusion::Vector<Fusion::String>	a;
	style.split(";", a);
	for (uint32_t i = 0; i < a.getNum(); ++i) {
		Fusion::Vector<Fusion::String>	aa;
		a[i].split(":", aa);
		if (aa.getNum() != 2)
			continue;
		if (aa[0] == id)
			return Fusion::Value(aa[1]);
	}
	
	// not found in style, just return the prop
	return val.getProperty(id);
}



