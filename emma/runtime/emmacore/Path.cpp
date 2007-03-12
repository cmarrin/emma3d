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
#include "Path.h"
#include "Window.h"
#include "PlatformImage.h"
#include "Platform.h"
#include "FusionEngine.h"

Fusion::ResultType
Path::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Path::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Path::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	return Fusion::OK;
}

Path::Path() :	myImage(NULL), myIsDirty(true)
{
	myImage = PlatformImage::create(0,0,PlatformImage::PF_BGRA32);
}

Path::~Path()
{
	if (myImage)
		delete myImage;
}

int
Path::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("stroke-miterlimit", -2)) {
			myIsDirty = true;
		}
		else if (args.isEqual("stroke-linejoin", -2)) {
			myIsDirty = true;
		}
		else if (args.isEqual("stroke-width", -2)) {
			myIsDirty = true;
		}
		else if (args.isEqual("stroke-linecap", -2)) {
			myIsDirty = true;
		}
		else if (args.isEqual("stroke", -2)) {
			myIsDirty = true;
		}
		else if (args.isEqual("fill", -2)) {
			myIsDirty = true;
		}
		else if (args.isEqual("d", -2)) {
			myIsDirty = true;
		}
	}

	return RenderableNode::setIndex(l);
}

void
Path::render(Window* window)
{
	if (myIsDirty || isTransformDirty()) {
		// we need to rerender
		//getRenderer2D()->loadFont(myFontFileName, myFontIndex, myFontSize);
		
		Fusion::Matrix matrix;
		if (hasMatrix())
			matrix = getMatrix();
		
		//getRenderer2D()->renderPath(window, myPath, matrix, myImage, myOrigin);
		myIsDirty = false;
	}
	
	if (myImage == NULL)
		return;
		
	myImage->setTexture();
	
	float width = (float) myImage->getWidth() - 1;
	float height = (float) myImage->getHeight() - 1;
	
	// setup for a pixel perfect viewing matrix
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(0, window->getRenderBuffer2D()->getWidth()-1, 0, window->getRenderBuffer2D()->getHeight()-1, -1, 1);
	glMatrixMode(GL_MODELVIEW);
	
	glBlendFunc(GL_SRC_ALPHA,GL_ONE);
	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	
	glBegin(GL_QUADS);
	glTexCoord2f(0,0);
	glVertex3f(myOrigin[0], myOrigin[1], 0);
	glTexCoord2f(width,0);
	glVertex3f(myOrigin[0]+width, myOrigin[1], 0); 
	glTexCoord2f(width,height);
	glVertex3f(myOrigin[0]+width, myOrigin[1]+height, 0); 
	glTexCoord2f(0,height);
	glVertex3f(myOrigin[0], myOrigin[1]+height, 0); 
	glEnd();
	
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}
