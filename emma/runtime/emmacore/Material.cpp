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
#include "Material.h"
#include "FusionEngine.h"

// defaults 
GLfloat _gDefaultAmbientColor[] = {0.2f, 0.2f, 0.2f, 1.0f};
GLfloat _gDefaultDiffuseColor[] = {0.8f, 0.8f, 0.8f, 1.0f};

Fusion::ResultType
Material::initializeClass()
{
	//registerFunction("handleEvent", &Timer::handleEvent);
	return Fusion::OK;
}

Fusion::ResultType
Material::finalizeClass()
{
	return Fusion::OK;
}

Material::Material() : myAmbientColor(_gDefaultAmbientColor), myDiffuseColor(_gDefaultDiffuseColor)
{
}

int
Material::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("ambient", -2)) {
			args[-1].getValue(myAmbientColor);
			return 0;
		}
		if (args.isEqual("diffuse", -2)) {
			args[-1].getValue(myDiffuseColor);
			return 0;
		}
	}

	return Fusion::Object::setIndex(l);
}

int
Material::getIndex(lua_State* l)
{
	// Stack: self,key
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("ambient", -1)) {
			args.push(myAmbientColor);
			return 1;
		}
		if (args.isEqual("diffuse", -2)) {
			args.push(myDiffuseColor);
			return 1;
		}
	}

	return Fusion::Object::getIndex(l);
}

void
Material::pushRenderState(Window* window)
{
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, (GLfloat*) &(myAmbientColor[0]));
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, (GLfloat*) &(myDiffuseColor[0]));
}

void
Material::popRenderState(Window* window)
{
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, _gDefaultAmbientColor);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, _gDefaultDiffuseColor);
}
