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

#include "OpenGL/glu.h"
#include "luafusion/FusionBasic.h"
#include "luafusion/FusionEngine.h"
#include "Window.h"
#include "RenderableNode.h"
#include "PlatformImage.h"
#include "emmacore.h"

using namespace Fusion;

ResultType
Window::initializeClass()
{
	registerStaticFunction("run", &Window::run);
	return OK;
}

Fusion::ResultType
Window::finalizeClass()
{
	return Fusion::OK;
}

ResultType
Window::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	String title = getProperty("title").getString();
	double width = getProperty("width").getNumber();
	double height = getProperty("height").getNumber();
	String icon = getProperty("icon");

	if (width <= 0 || IS_NAN(width)) {
		width = 1024;
	}

	if (height <= 0 || IS_NAN(height)) {
		height = 768;
	}
	
	if (title.isEmpty())
		title = "Fusion";

	String bmp = icon.resolveFileName(getEngine()->getFileBase());
	
	// create the window
	myWindow = PlatformWindow::create(this, PlatformWindow::VWNormal, -1,-1,width, height);
	myWindow->setTitle(title);
	
	// create an agg render buffer
	myRenderBuffer2D = PlatformImage::create(width, height, PlatformImage::PF_BGRA32);
	
	// install the run loop
	Object* parent = getParent(),getObject();
	if (parent) {
		parent->setProperty("__window", this);
		parent->setProperty("run", getProperty("run"));
	}
		
	return OK;
}

Window::~Window()
{
	if (myWindow != NULL)
		delete myWindow;
}

int
Window::run(Args& args)
{
	// stack:root
	String retval = "QUIT";
	
	Object* root = args[1].getObject();
	if (root != NULL) {
		Window* win = dynamic_cast<Window*>(root->getProperty("__window").getObject());
		if (win != NULL && win->myWindow != NULL)
			retval = win->myWindow->run();
	}
	
	args.push(retval);
	return 1;
}

void
Window::renderTimerFired()
{
	
	double ts = Fusion::Basic::getTime();
	emmacore::callTimers(ts);
	
	myWindow->preRender();
	
	// setup the camera
	uint32_t w = myWindow->getWidth();
	uint32_t h = myWindow->getHeight();
	
	// Prevent a divide by zero
	if(h == 0)
		h = 1;
	GLfloat fAspect = (GLfloat) w / (GLfloat) h;

	// Set Viewport to window dimensions
	glViewport (0, 0, (GLsizei) w, (GLsizei) h);
	glMatrixMode (GL_PROJECTION);

	// Reset coordinate system
	glLoadIdentity ();

	// Setup perspective for viewing
	gluPerspective (45.0, fAspect, 0.1, 15);
	glTranslatef(0,0,-10);
	float m[16];
	glGetFloatv(GL_PROJECTION_MATRIX, m);
	myCameraMatrix.setValue(m);
	
	glMatrixMode(GL_MODELVIEW);
	
	uint32_t n = getNumChildren();
	for (uint32_t i = 0; i < n; ++i) {
		RenderableNode* node = dynamic_cast<RenderableNode*>(getChild(i).getObject());
		if (node)
			node->render(this);
	}
	
	myWindow->postRender();
}



