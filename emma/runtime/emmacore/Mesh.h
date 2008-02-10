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
/// Mesh presents 3D geometry as a pool of vertices, with each mesh face described by an ordered list vertex indexes.
/// The range of Mesh descriptions is very flexible, and optimized for maximum graphics hardware performance.
/// <p>
/// <b>Authoring Interface:</b>
/// @code
/// Mesh {
/// 	field	MFFloat		vertex		[]
/// 	field	MFInt32		index		[]
/// 	field	SFString	type	    "TRIANGLES"
/// 	field	MFString	format      []
/// }
/// @endcode
///
/// @param vertex specifies a list of vertex data, where each vertex entry consists of the number and type
/// of data declared in the vertexDefinition field. Note that each Mesh node can contain a maximum of 65536
///	indexable vertices.
/// Default value: [ ]
/// @param index specifies a list of faces, where each face entry consists of a list of ordered vertex indices,
/// formatted as declared in the meshType field.  Faces are skinned with a counter-clockwise ordering of indices.
/// Note that each Mesh node can contain a maximum of 65536	indexable vertices.
/// Default value: [ ]
/// @param type specifies the type of the vertex data, interpreted to generate the mesh geometry.
/// Possible mesh format values include:
/// <table border="0">
/// <tr VALIGN=TOP><td>"TRIANGLES"</td><td>A list of triangles, 3 vertices per triangle.
/// 	An index buffer specifies the indices of each triangle, every 3 coordIndices adds an independent face</td></tr>
/// <tr VALIGN=TOP><td>"TRIANGLE_STRIP"</td><td>A strip of triangles, 3 vertices for the first triangle,
/// 	and 1 per triangle after that</td></tr>
/// <tr VALIGN=TOP><td>"TRIANGLE_FAN"</td><td>A fan of triangles, 3 vertices for the first triangle,
/// 	and 1 per triangle after that</td></tr>
/// <tr VALIGN=TOP><td>"QUADS"</td><td>A list of quads, 4 vertices per quad.
/// 	An index buffer specifies the indices of each triangle, every 3 coordIndices adds an independent face</td></tr>
/// <tr VALIGN=TOP><td>"QUAD_STRIP"</td><td>A strip of quads, 4 vertices for the first quad,
/// 	and 2 per quad after that</td></tr>
/// <tr VALIGN=TOP><td>"POLYGON"</td><td>A single polygon, each vertex after the first forming a new edge, and
/// the last point connected to the first. Currently the polygon must be convex or results are undefined.</td></tr>
/// <tr VALIGN=TOP><td>"POINTS"</td><td>A list of points, 1 vertex per point</td></tr>
/// <tr VALIGN=TOP><td>"LINES"</td><td>A list of lines, 2 vertices per line</td></tr>
/// <tr VALIGN=TOP><td>"LINE_STRIP"</td><td>A strip of connected lines, 1 vertex per line plus 1 start vertex
///	For example, if you change a "TRIANGLE_INDEXED" type mesh to "LINE_STRIP", you would see the mesh as wireframe.
///	If an index is not specified, the output looks like a polyline.</td></tr>
/// <tr VALIGN=TOP><td>"LINE_LOOP"</td><td>A strip of connected lines, 1 vertex per line plus 1 start vertex.
/// This behaves like LINE_STRIP, except that the last point is connected to the first point.
/// </table>
/// Default value: "TRIANGLES"
/// @param format specifies the data format for each vertex entry in the vertex field.
/// The format specification is provided as a list of keywords, each specifying one element of the vertex entry.
/// Entries are separated by one or more space. Valid keywords are:
/// <table border="0">
/// <tr VALIGN=TOP><td>"V2F"</td><td>Vertex value consisting of 2 floats (x,y).</td></tr>
/// <tr VALIGN=TOP><td>"V3F"</td><td>Vertex value consisting of 3 floats (x,y,z).</td></tr>
/// <tr VALIGN=TOP><td>"V4F"</td><td>Vertex value consisting of 4 floats (x,y,z,w).</td></tr>
/// <tr VALIGN=TOP><td>"N3F"</td><td>Normal value consisting of 3 floats (nx,ny,nz).</td></tr>
/// <tr VALIGN=TOP><td>"T2F"</td><td>Texture value consisting of 2 floats (s,t).</td></tr>
/// <tr VALIGN=TOP><td>"T4F"</td><td>Texture value consisting of 4 floats (s,t,r,q).</td></tr>
/// <tr VALIGN=TOP><td>"C3F"</td><td>Color value consisting of 3 floats (r,g,b).</td></tr>
/// <tr VALIGN=TOP><td>"C3F"</td><td>Color value consisting of 3 floats (r,g,b,a).</td></tr>
/// <tr VALIGN=TOP><td>"C4UB"</td><td>Color value consisting of 4 bytes (r,g,b,a). 
/// Since the vertex array consists of floats, color values in this format must be encoded
/// into a float. In the markup, TBD.</td></tr>
/// </table>
/// </table>
/// So, for example,
/// <table border="0">
/// <tr><td>vertexDefinition["VEC3F","POSITION","COLOR","DIFFUSE","VEC2F","TEXTURE_COORDINATES"]</td></tr>
/// </table>
/// specifies a per-vertex entry which includes 3 floats for position, a 32-bit color value for diffuse color, and 2 floats for texture.
/// Default value: [ ]
/// <p>
/// <b>Functionality:</b>
/// <p>
/// XXX To be written
/// </p>
#endif //CDK

#ifdef SDK
/// Mesh presents 3D mesh geometry.
/// Mesh description is very flexible, see vertexType field description:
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
