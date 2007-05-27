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

#include "RenderableNode.h"
#include "StateNode.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Mesh
//
//  3D mesh
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// Mesh is a 3D mesh object.
#endif //CDK

#ifdef SDK
/// Mesh is a 3D mesh object.
/// @remarks Base class <i>RenderableNode</i>
/// @author Chris Marrin @date 5/16/2007
#endif // SDK

class Mesh : public RenderableNode
{
protected:
	Mesh();
	virtual ~Mesh();

public:
	enum VertexType { VT_V2F, VT_V3F, VT_V4F, VT_N3F, VT_T2F, VT_T4F, VT_C3F, VT_C4F, VT_C4UB };
	
	DECLARE_CLASS(Mesh, RenderableNode);
	
	virtual Fusion::ResultType	initialize(int32_t nargs);
	
	virtual void	addChild(const Fusion::Value& val);
	virtual int		setIndex(lua_State* l);
	
	virtual void	render(Window* window);
	
protected:

private:
	typedef struct {
		VertexType	type;
		uint32_t	offset;
		GLint		size;
	} VertexEntry;
	
	Fusion::Vector<VertexEntry>		myVertexEntries;
	GLsizei							myStride;
	
	bool		myHaveVertex, myHaveNormal, myHaveColor;
	int			myNumTexCoords;
	GLenum		myMode;
	char*		myVertex;
	void*		myIndex;
	uint32_t	myIndexSize;
	
	Fusion::Vector<StateNode*>		myChildren;
};
