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
#include "Text.h"
#include "Window.h"
#include "PlatformImage.h"
#include "Platform.h"
#include "FusionEngine.h"
#include "FusionArray.h"

Fusion::ResultType
Text::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Text::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Text::initialize(int32_t nargs)
{
	Object::initialize(nargs);
	
	return Fusion::OK;
}

Text::Text() :	myCurves(getRenderer2D()->getFontManager().path_adaptor()), myContour(myCurves), 
				myImage(NULL), myIsStringDirty(true), myIsFontDirty(true), myFontIndex(-1)
{
	myImage = PlatformImage::create(0,0,PlatformImage::PF_BGRA32);
}

Text::~Text()
{
	if (myImage)
		delete myImage;
}

int
Text::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("fontFamily", -2))
			myIsFontDirty = true;
		else if (args.isEqual("fontSize", -2))
			myIsFontDirty = true;
		else if (args.isEqual("color", -2)) {
			args[-1].getValue(myColor);
			myIsStringDirty = true;
		}
	}

	return RenderableNode::setIndex(l);
}

void
Text::addChild(const Fusion::Value& val)
{
	if (val.isString()) {
		TSpan* ts = dynamic_cast<TSpan*>(TSpan::create(0));
		ts->setString(val.getString());
		addSpan(ts);
	}
	else if (val.isObject() && TSpan::getClassObject()->isPrototypeOf(val.getObject()))
		addSpan(dynamic_cast<TSpan*>(val.getObject()));
	else
		RenderableNode::addChild(val);
		
	myIsStringDirty = true;
}

void
Text::render(Window* window)
{
	if (myIsFontDirty || myIsStringDirty || isTransformDirty()) {
		// we need to rerender the text
		if (myIsFontDirty) {
			Fusion::String fontname = getProperty("fontFamily").getString();
			if (fontname.isEmpty())
				fontname = "Times Roman";
		
			Fusion::String fontstyle = getProperty("fontStyle").getString();
			if (fontstyle.isEmpty())
				fontstyle = "Regular";
		
			myFontSize = (float) getProperty("fontSize").getNumber();
			if (myFontSize < 1)
				myFontSize = 12;

			getRenderer2D()->findFont(fontname, fontstyle, myFontFileName, myFontIndex);			
			myIsFontDirty = false;
		}
		
		getRenderer2D()->loadFont(myFontFileName, myFontIndex, myFontSize);
		
		Fusion::Matrix matrix;
		if (hasMatrix())
			matrix = getMatrix();
		
		getRenderer2D()->renderText(window, getSpans(), myColor, matrix, myCurves, myImage, myOrigin);
		myIsStringDirty = false;
	}
	
	if (myImage == NULL)
		return;
		
	myImage->setTexture(window, 0);
	
	float width = (float) myImage->getWidth() - 1;
	float height = (float) myImage->getHeight() - 1;
	
	// setup for a pixel perfect viewing matrix
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	glOrtho(0, window->getRenderBuffer2D()->getWidth()-1, 0, window->getRenderBuffer2D()->getHeight()-1, -1, 1);
	glMatrixMode(GL_MODELVIEW);
	
	glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	
	glBegin(GL_QUADS);
	glTexCoord2f(0,0);
	glVertex3f(myOrigin[0], myOrigin[1], 0);
	glTexCoord2f(myImage->getMaxTexCoordS(),0);
	glVertex3f(myOrigin[0]+width, myOrigin[1], 0); 
	glTexCoord2f(myImage->getMaxTexCoordS(),myImage->getMaxTexCoordT());
	glVertex3f(myOrigin[0]+width, myOrigin[1]+height, 0); 
	glTexCoord2f(0,myImage->getMaxTexCoordT());
	glVertex3f(myOrigin[0], myOrigin[1]+height, 0); 
	glEnd();
	
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);

	myImage->unsetTexture(window, 0);

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}

void
Text::addSpan(TSpan* span)
{
	Fusion::Value spans = getSpans();
	if (!spans.isObject()) {
		spans = Fusion::Array::create(0);
		setProperty("__spans", spans);
	}
	
	spans.callProperty("append", spans, span);
}

Fusion::Value
Text::getSpans()
{
	return getProperty("__spans");
}


