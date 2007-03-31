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

#include "FusionBasic.h"
#include "FusionEngine.h"
#include "Window.h"
#include "RenderableNode.h"
#include "PlatformImage.h"
#include "emmacore.h"

using namespace Fusion;

ResultType
Window::initializeClass()
{
	registerStaticFunction("run", &Window::run);
	registerFunction("close", &Window::close);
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
	int32_t width = getProperty("width").getInt32();
	int32_t height = getProperty("height").getInt32();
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
	Value windows = getEngine()->getGlobal().getProperty("__windows");
	if (windows.isTable()) {
		uint32_t n = windows.getNum();
		windows.setProperty(n+1, this);
	}
		
	return OK;
}

Window::~Window()
{
	close();
}

int
Window::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("backgroundColor", -2)) {
			if (!args[-1].getValue(myBackgroundColor))
				myBackgroundColor = Fusion::Color4f(0,0,0,1);
		}
	}

	return Object::setIndex(l);
}

int
Window::run(Args& args)
{
	// stack:window
	int32_t retval = -1;
	
	Window* win = dynamic_cast<Window*>(args[-1].getObject());
	if (win != NULL && win->myWindow != NULL)
		retval = win->myWindow->run();
	
	args.push(retval);
	return 1;
}

void
Window::close()
{
	if (myWindow) {
		delete myWindow;
		myWindow = NULL;
	}
	if (myRenderBuffer2D) {
		delete myRenderBuffer2D;
		myRenderBuffer2D = NULL;
	}
}

void
Window::renderTimerFired()
{
	if (myReturnCode != 0)
		return;
		
	double ts = Fusion::Basic::getTime();
	emmacore::getEmmaCore()->callTimers(ts);
	
	// exit rendering if we get a non-zero return
	myReturnCode = emmacore::getEmmaCore()->processEvents(ts);
	if (myReturnCode != 0)
		return;
	
	myWindow->preRender();
	
	// set default colors 
	GLfloat mat_ambient[] = {0.2f, 0.2f, 0.2f, 1.0f};
	GLfloat mat_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
	GLfloat mat_specular[] = {0.0f, 0.0f, 0.0f, 1.0f};
	GLfloat mat_shininess[] = {0.2f};

	glMaterialfv (GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv (GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv (GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv (GL_FRONT, GL_SHININESS, mat_shininess);
	glColor3f(1, 1, 1);         /* Drawing color */
	
	// set up a dummy light for now
	GLfloat position[4] = {0.0f,0.0f,10.0f,0.0f};
	GLfloat ambient[4]  = {0.2f,0.2f,0.2f,1.0f};
	GLfloat diffuse[4]  = {0.9f,0.9f,0.9f,1.0f};
	GLfloat specular[4] = {1.0f,1.0f,1.0f,1.0f};
	
	glLightfv(GL_LIGHT0,GL_POSITION,position);
	glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
	glLightfv(GL_LIGHT0,GL_SPECULAR,specular);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	
	// clear to the background color
	glClearColor(myBackgroundColor[0], myBackgroundColor[1], myBackgroundColor[2], myBackgroundColor[3]);
	glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	// setup the model-view matrix
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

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



