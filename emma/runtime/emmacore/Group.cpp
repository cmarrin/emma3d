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

#include "emmacore.h"
#include "Group.h"
#include "Window.h"
#include "FusionEngine.h"

Fusion::ResultType
Group::initializeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Group::finalizeClass()
{
	return Fusion::OK;
}

Group::~Group()
{
	// toss the inheritance chain
	uint32_t n = getNumChildren();
	for (uint32_t i = 0; i < n; ++i) {
		RenderableNode* child = dynamic_cast<RenderableNode*>(getChild(i).getObject());
		if (child)
			child->setInheritance(NULL);
	}
}

void
Group::addChild(const Fusion::Value& val)
{
	RenderableNode::addChild(val);
	RenderableNode* child = dynamic_cast<RenderableNode*>(val.getObject());
	if (child)
		child->setInheritance(this);
}

void
Group::render(Window* window)
{
	Fusion::Matrix matrix;
	if (hasMatrix()) {
		matrix = getMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glMultMatrixf(matrix.getValue());
	}
	
	uint32_t n = getNumChildren();
	for (uint32_t i = 0; i < n; ++i) {
		RenderableNode* child = dynamic_cast<RenderableNode*>(getChild(i).getObject());
		if (child)
			child->render(window);
	}
	
	if (hasMatrix()) {
		glPopMatrix();
	}
}
