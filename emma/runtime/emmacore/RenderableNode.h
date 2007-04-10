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
#pragma once

#include "FusionObject.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: RenderableNode
//
//  Node that can be rendered
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// RenderableNode is a...
#endif //CDK

#ifdef SDK
/// RenderableNode is a...
/// @remarks Base class <i>Object</i>
/// @author Chris Marrin @date 1/1/2006
#endif // SDK

class Window;
class Renderer2D;

class RenderableNode : public Fusion::Object
{
protected:
	RenderableNode() : myTransform(NULL), myParent(NULL)		{ }
	virtual ~RenderableNode();

public:
	DECLARE_CLASS(RenderableNode, Object);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	virtual int setIndex(lua_State* l);

	virtual void render(Window* window) { }
	
	virtual bool	isTransformDirty();
	void			setInheritance(RenderableNode* parent)		{ myParent = parent; }
	
	bool			inheritProperty(const Fusion::String& prop, Fusion::Value& val);
	
	static Fusion::Value	getPropertyOrStyle(Fusion::Value& val, const Fusion::Id& id);
	
protected:
	const Fusion::Matrix&	getMatrix();
	bool					hasMatrix() const	{ return myTransform != NULL; }
	
	
	Renderer2D*				getRenderer2D();
	
private:
	class Transform;

	Transform*	getTransform();
	
	Transform*		myTransform;
	RenderableNode*	myParent;
};
