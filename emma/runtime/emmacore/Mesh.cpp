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

#define GL_GLEXT_PROTOTYPES

#include "emmacore.h"
#include "Mesh.h"
#include "Window.h"
#include "FusionEngine.h"
#include "FusionFloatArray.h"
#include "FusionInt32Array.h"

Fusion::ResultType
Mesh::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
Mesh::finalizeClass()
{
	return Fusion::OK;
}

Fusion::ResultType
Mesh::initialize(int32_t nargs)
{
	myMode = GL_TRIANGLES;
	RenderableNode::initialize(nargs);
	
	return Fusion::OK;
}

Mesh::Mesh()
: myStride(0)
, myHaveVertex(false)
, myHaveNormal(false)
, myHaveColor(false)
, myNumTexCoords(0)
, myMode(GL_TRIANGLES)
, myVertex(NULL)
, myIndex(NULL)
, myIndexSize(0)
{
}

Mesh::~Mesh()
{
}

void
Mesh::addChild(const Fusion::Value& val)
{
	if (StateNode::getClassObject()->isPrototypeOf(val.getObject()))
		myChildren.append(dynamic_cast<StateNode*>(val.getObject()));
	RenderableNode::addChild(val);
}

int
Mesh::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		if (args.isEqual("vertex", -2)) {
			Fusion::Value v = args[-1];
			if (v.getFloatV() == NULL) {
				// create a FloatArray and copy the values into it
				Fusion::Value array = Fusion::FloatArray::create();
				array.copyArray(v);
				
				// replace the passed value with this one
				args.pop();
				args.push(array);
				v = array;
			}
			
			myVertex = (char*) v.getFloatV();
		}
		else if (args.isEqual("index", -2)) {
			Fusion::Value v = args[-1];
			if (v.getInt32V() == NULL) {
				// create an Int32Array and copy the values into it
				Fusion::Value array = Fusion::Int32Array::create();
				array.copyArray(v);
				
				// replace the passed value with this one
				args.pop();
				args.push(array);
				v = array;
			}
			
			myIndex = v.getInt32V();
			myIndexSize = v.getNum();
		}
		else if (args.isEqual("type", -2)) {
			Fusion::String s = args[-1].getString();
			if (s == "POINTS")
				myMode = GL_POINTS;
			else if (s == "LINE_STRIP")
				myMode = GL_LINE_STRIP;
			else if (s == "LINE_LOOP")
				myMode = GL_LINE_LOOP;
			else if (s == "LINES")
				myMode = GL_LINES;
			else if (s == "TRIANGLE_STRIP")
				myMode = GL_TRIANGLE_STRIP;
			else if (s == "TRIANGLE_FAN")
				myMode = GL_TRIANGLE_FAN;
			else if (s == "TRIANGLES")
				myMode = GL_TRIANGLES;
			else {
				getEngine()->log(Fusion::L_ERROR,"emcore ", "Mesh type '%s' not recognized", s.getString());
				myMode = GL_TRIANGLES;
			}
		}
		else if (args.isEqual("format", -2)) {
			Fusion::Value v = args[-1];
			// Get the value as an array of strings
			Fusion::Value array = Fusion::Value::createTable();
			array.copyArray(v);

			// Now build the vertex entry table
			myVertexEntries.setNum(0);
			myHaveVertex = false; myHaveNormal = false; myHaveColor = false;
			myNumTexCoords = 0;
			myStride = 0;
			GLint offset = 0;
			
			printf("*** Mesh array num=%d\n", array.getNum());
			for (uint32_t i = 1; i <= array.getNum(); ++i) {
				GLint size;
				VertexEntry entry;
				printf("**** Mesh array entry %d = '%s'\n", i, array.getProperty(i).getString().getString());
				if (array.getProperty(i).getString() == "V2F")	{ entry.type = VT_V2F;  size = 2; }
				else if (array.getProperty(i).getString() == "V3F")		{ entry.type = VT_V3F;  size = 3; }
				else if (array.getProperty(i).getString() == "V4F")		{ entry.type = VT_V4F;  size = 4; }
				else if (array.getProperty(i).getString() == "N3F")		{ entry.type = VT_N3F;  size = 3; }
				else if (array.getProperty(i).getString() == "T2F")		{ entry.type = VT_T2F;  size = 2; }
				else if (array.getProperty(i).getString() == "T4F")		{ entry.type = VT_T4F;  size = 4; }
				else if (array.getProperty(i).getString() == "C3F")		{ entry.type = VT_C3F;  size = 3; }
				else if (array.getProperty(i).getString() == "C4F")		{ entry.type = VT_C4F;  size = 4; }
				else if (array.getProperty(i).getString() == "C4UB")	{ entry.type = VT_C4UB; size = 4; }
				else {
					getEngine()->log(Fusion::L_ERROR,"emcore ", "Mesh format entry '%s' not recognized", array.getProperty(i).getString().getString());
					continue;
				}
				
				// check to make sure we are legal
				if (entry.type == VT_V2F || entry.type == VT_V3F || entry.type == VT_V4F) {
					if (myHaveVertex) {
						getEngine()->log(Fusion::L_ERROR,"emcore ", "Only one Vertex entry allowed for Mesh format");
						continue;
					}
					else
						myHaveVertex = true;
				}
					
				if (entry.type == VT_N3F) {
					if (myHaveNormal) {
						getEngine()->log(Fusion::L_ERROR,"emcore ", "Only one Normal entry allowed for Mesh format");
						continue;
					}
					else
						myHaveNormal = true;
				}
					
				if (entry.type == VT_C3F || entry.type == VT_C4F || entry.type == VT_C4UB) {
					if (myHaveColor) {
						getEngine()->log(Fusion::L_ERROR,"emcore ", "Only one Color entry allowed for Mesh format");
						continue;
					}
					else
						myHaveColor = true;
				}
					
				if (entry.type == VT_T2F || entry.type == VT_T4F) {
					if (myNumTexCoords >= 4) {
						getEngine()->log(Fusion::L_ERROR,"emcore ", "Only 4 TexCoord entries allowed for Mesh format");
						continue;
					}
					else
						myNumTexCoords++;
				}
					
				entry.size = size;
				entry.offset = offset;
				offset += size * ((entry.type == VT_C4UB) ? 1 : sizeof(float));
				myVertexEntries.append(entry);
			}
			
			myStride = offset;
			
			if (myVertexEntries.getNum() == 0) {
				// the list was empty, handle as just v3f
				myHaveVertex = true;
				VertexEntry entry;
				entry.type = VT_V3F;
				entry.size = 3;
				entry.offset = 0;
				myVertexEntries.append(entry);
			}
			else if (!myHaveVertex)
				getEngine()->log(Fusion::L_ERROR,"emcore ", "Must have Vertex entry in Mesh format");
		}
	}

	
	return RenderableNode::setIndex(l);
}

void
Mesh::render(Window* window)
{
	printf("**** render: myIndexSize=%d\n", myIndexSize);
	
	if (!myHaveVertex || myVertex == NULL || myIndex == NULL || myIndexSize == 0)
		return;
	
	// setup the matrix
	Fusion::Matrix matrix;
	if (hasMatrix()) {
		matrix = getMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glMultMatrixf(matrix.getValue());
	}
	
	// set up the material
	uint32_t i;
	
	for (i = 0; i < myChildren.getNum(); ++i)
		myChildren[i]->pushRenderState(window);
		
	uint32_t ntex = window->getCurTexUnit();
	
	// send the arrays
	GLenum texUnit = GL_TEXTURE0_ARB;
	int32_t iFirstTexUnit = -1;
	
	for (i = 0; i < myVertexEntries.getNum(); ++i) {
		uint32_t size = myVertexEntries[i].size;
		void* p = (void*) (myVertex + myVertexEntries[i].offset);
		
		switch(myVertexEntries[i].type) {
			case VT_V2F:
			case VT_V3F:
			case VT_V4F:
				glEnableClientState(GL_VERTEX_ARRAY);
				glVertexPointer(size, GL_FLOAT, myStride, p);
				break;
			case VT_N3F:
				glEnableClientState(GL_NORMAL_ARRAY);
				glNormalPointer(GL_FLOAT, myStride, p);
				break;
			case VT_T2F:
			case VT_T4F:
				iFirstTexUnit = (int32_t) i;
				window->setClientActiveTexture(texUnit);
				texUnit++;
				glEnableClientState(GL_TEXTURE_COORD_ARRAY);
				glTexCoordPointer(size, GL_FLOAT, myStride, p);
				break;
			case VT_C3F:
			case VT_C4F:
				glEnableClientState(GL_COLOR_ARRAY);
				glColorPointer(size, GL_FLOAT, myStride, p);
				break;
			case VT_C4UB:
				glEnableClientState(GL_COLOR_ARRAY);
				glColorPointer(size, GL_UNSIGNED_BYTE, myStride, p);
				break;
		}
	}
	
	// if we have fewer tex coords specified than textures being applied
	// generate the rest of the textures. For now always just use the first
	// set of tex coords
	if (myNumTexCoords < (int) ntex) {
		if (iFirstTexUnit >= 0) {
			uint32_t size = myVertexEntries[iFirstTexUnit].size;
			void* p = (void*) (myVertex + myVertexEntries[iFirstTexUnit].offset);
	
			for (i = myNumTexCoords; i < ntex; ++i) {
				window->setClientActiveTexture(GL_TEXTURE0_ARB+i);
				glEnableClientState(GL_TEXTURE_COORD_ARRAY);
				glTexCoordPointer(size, GL_FLOAT, myStride, p);
			}
		}
		else {
			// we have no texture coords to draw on, use generated texture
			// TODO: CFM - need to generate and cache tex coords, then send them
			/*
			for (i = 0; i < ntex; ++i) {
				window->setClientActiveTexture(GL_TEXTURE0_ARB+i);
				glEnableClientState(GL_TEXTURE_COORD_ARRAY);
				glTexCoordPointer(size, GL_FLOAT, myStride, p);
			}
			*/
		}
	}
	
	// draw the elements
	glDrawElements(myMode, myIndexSize, GL_UNSIGNED_INT, myIndex);
	
	// tear down the arrays
	glDisableClientState(GL_VERTEX_ARRAY);
	if (myHaveNormal)
		glDisableClientState(GL_NORMAL_ARRAY);
	if (myHaveColor)
		glDisableClientState(GL_COLOR_ARRAY);
	
	for (int i = 0, texUnit = GL_TEXTURE0_ARB; i < (int) ntex; ++i, ++texUnit) {
		window->setActiveTexture(texUnit);
		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
	}
	
	// tear down the material
	for (i = myChildren.getNum(); i > 0; --i)
		myChildren[i-1]->popRenderState(window);

	// pop the matrix
	if (hasMatrix()) {
		glPopMatrix();
	}
}
