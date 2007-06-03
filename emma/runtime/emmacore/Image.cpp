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
#include "Image.h"
#include "PlatformImage.h"
#include "Window.h"

Fusion::ResultType
Image::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Image::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Image::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	// create a media asset, using the 'src' property. Media is loaded using the 
	// getStreamHandler() function, which returns an object representing the media
	// asset. For assets like images, this object controls a cached version of the
	// image, which can be rendered into a Window or Layer.
	
	return Fusion::OK;
}

Image::~Image()
{
}

int
Image::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);

	if (args.isString(-2)) {
		Fusion::String prop = args[-2].getString();
		
		if (args.isEqual("src", -2) || args.isEqual("xlink:href", -2)) {
			// create the image
			if (myImage)
				delete myImage;
			
			Fusion::Value parent = getParent();
			Fusion::String path = args.getString(-1);
			
			if (parent.isObject()) {
				Fusion::String fb = getFileBase();
				path = path.resolveFileName(fb);
			}
			myImage = PlatformImage::create(path);
		}
	}

	return RenderableNode::setIndex(l);
}

void
Image::render(Window* window)
{
	if (myImage == NULL)
		return;
	
	Fusion::Matrix matrix;
	if (hasMatrix()) {
		matrix = getMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glMultMatrixf(matrix.getValue());
	}
	
	myImage->setTexture(window, 0);
	glBegin(GL_QUADS);
	glTexCoord2f(0,myImage->getMaxTexCoordT());
	glVertex3f(-1.0, -1.0, 0);
	glTexCoord2f(myImage->getMaxTexCoordS(),myImage->getMaxTexCoordT());
	glVertex3f(1.0, -1.0, 0); 
	glTexCoord2f(myImage->getMaxTexCoordS(),0);
	glVertex3f(1.0, 1.0, 0); 
	glTexCoord2f(0,0);
	glVertex3f(-1.0, 1.0, 0); 
	glEnd();
	myImage->unsetTexture(window, 0);

	if (hasMatrix()) {
		glPopMatrix();
	}
}

void
Image::pushRenderState(Window* window)
{
	if (myImage) {
		myImage->setTexture(window, window->getCurTexUnit());
		window->incCurTexUnit();
	}
}

void
Image::popRenderState(Window* window)
{
	if (myImage) {
		window->decCurTexUnit();
		myImage->unsetTexture(window, window->getCurTexUnit());
	}
}

