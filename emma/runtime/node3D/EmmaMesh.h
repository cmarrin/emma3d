/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
Also see acknowledgements in ***

This library is free software; you can redistribute it and/or modify it
under the terms of the GNU Lesser General Public License (LGPL) as 
published by the Free Software Foundation; either version 2.1 of the 
License, or (at your option) any later version.

This library is distributed in the hope that it will be useful, but 
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY 
or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public 
License for more details.

You should have received a copy of the GNU Lesser General Public License 
along with this library; if not, write to the Free Software Foundation, 
Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA or go to
http://www.gnu.org/copyleft/lesser.txt
-------------------------------------------------------------------------*/
#pragma once

#include "Emma.h"
#include "EmmaGeometryNode.h"

namespace Emma {
	// XXX Save this writeup here until Murat blesses the new description as accurate -- Rob
	// 	field	MFString	vertexDefinition []
	//								// For example 
	//									[ "VEC3F", "POSITION","COLOR","DIFFUSE", "VEC2F", "TEXTURE_COORDINATES" ]
	//
	// 								/// Vertex element semantics, used to identify the meaning of vertex buffer contents
	// 								/// Position, 3 reals per vertex
	// 								POSITION = 1,
	// 								/// Blending weights
	// 								BLEND_WEIGHTS = 2,
	// 								/// Blending indices
	// 								BLEND_INDICES = 3,
	// 								/// Normal, 3 reals per vertex
	// 								NORMAL = 4,
	// 								/// Diffuse colours
	//									DIFFUSE = 5,
	//									/// Specular colours
	//									SPECULAR = 6,
	//									/// Texture coordinates
	//									TEXTURE_COORDINATES = 7,
	// 								/// Binormal (Y axis if normal is Z)
	// 								BINORMAL = 8,
	// 								/// Tangent (X axis if normal is Z)
	// 								TANGENT = 9
	// 
	// 								/// Vertex element type, used to identify the base types of the vertex contents
	// 								FLOAT,
	// 								VEC2F,
	// 								VEC3F,
	// 								VEC4F,
	//									COLOR,  // IMPORTANT : 32-bit value, format ARGB.
	//
	// 	field   SFString    vertexType "DYNAMIC_WRITE_ONLY_DISCARDABLE"  // NOT_IMPLEMENTED YET !
	//									// see indexesType for explanation
	// 	field   SFString    indexType "STATIC_WRITE_ONLY" // NOT_IMPLEMENTED YET !
	//									/** Static buffer which the application rarely modifies once created. Modifying 
	//									the contents of this buffer will involve a performance hit.
	//									*/
	//									STATIC = 1,
	//									/** Indicates the application would like to modify this buffer with the CPU
	//									fairly often. 
	//									Buffers created with this flag will typically end up in AGP memory rather 
	//									than video memory.
	//									*/
	//									DYNAMIC = 2,
	//									/** Indicates the application will never read the contents of the buffer back, 
	//									it will only ever write data. Locking a buffer with this flag will ALWAYS 
	//									return a pointer to new, blank memory rather than the memory associated 
	//									with the contents of the buffer; this avoids DMA stalls because you can 
	//									write to a new memory area while the previous one is being used. 
	//									*/
	//									WRITE_ONLY = 4,
	//									/** Indicates that the application will be refilling the contents
	//									of the buffer regularly (not just updating, but generating the
	//									contents from scratch), and therefore does not mind if the contents 
	//									of the buffer are lost somehow and need to be recreated. This
	//									allows and additional level of optimisation on the buffer.
	//									This option only really makes sense when combined with 
	//									DYNAMIC_WRITE_ONLY.
	//									*/
	//									DISCARDABLE = 8,
	//									/// Combination of STATIC and WRITE_ONLY
	//									STATIC_WRITE_ONLY = 5, 
	//									/** Combination of DYNAMIC and WRITE_ONLY. If you use 
	//									this, strongly consider using DYNAMIC_WRITE_ONLY_DISCARDABLE
	//									instead if you update the entire contents of the buffer very 
	//									regularly. 
	//									*/
	//									DYNAMIC_WRITE_ONLY = 6,
	//									/// Combination of DYNAMIC, WRITE_ONLY and DISCARDABLE
	//									DYNAMIC_WRITE_ONLY_DISCARDABLE = 14

	#ifdef CDK
	/// Mesh presents 3D geometry as a pool of vertices, with each mesh face described by an ordered list vertex indexes.
	/// The range of Mesh descriptions is very flexible, and optimized for maximum graphics hardware performance.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Mesh {
	/// 	field	MFFloat		vertex		[]
	/// 	field	MFInt32		index		[]
	/// 	field	SFString	meshType	"TRIANGLE_INDEXED"
	/// 	field	MFString	vertexDefinition []
	/// 	field   SFString    vertexType	"DYNAMIC_WRITE_ONLY_DISCARDABLE"	// not implemented yet
	/// 	field   SFString    indexType	"STATIC_WRITE_ONLY" 				// not implemented yet
	/// 	field	SFBoolean			castShadows		true
	/// 	field	SFTimerNode			timer			NULL
	/// 	field	MFMeshInterpolator	interpolators	[ ]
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
	/// @param meshType specifies the format for the index data, interpreted to generate the mesh geometry.
	/// Possible mesh format values include:
	/// <table border="0">
	/// <tr VALIGN=TOP><td>"POINT_LIST"</td><td>A list of points, 1 vertex per point</td></tr>
	/// <tr VALIGN=TOP><td>"LINE_LIST"</td><td>A list of lines, 2 vertices per line</td></tr>
	/// <tr VALIGN=TOP><td>"LINE_STRIP"</td><td>A strip of connected lines, 1 vertex per line plus 1 start vertex
	///	If you specify an index buffer in this mode, the indices are used to specify line segments.
	///	For example, if you change a "TRIANGLE_INDEXED" type mesh to "LINE_STRIP", you would see the mesh as wireframe.
	///	If an index is not specified, the output looks like a polyline.</td></tr>
	/// <tr VALIGN=TOP><td>"TRIANGLE_STRIP"</td><td>A strip of triangles, 3 vertices for the first triangle,
	/// 	and 1 per triangle after that</td></tr>
	/// <tr VALIGN=TOP><td>"TRIANGLE_FAN"</td><td>A fan of triangles, 3 vertices for the first triangle,
	/// 	and 1 per triangle after that</td></tr>
	/// <tr VALIGN=TOP><td>"TRIANGLE_INDEXED"</td><td>A list of triangles, 3 vertices per triangle.
	/// 	An index buffer specifies the indices of each triangle, every 3 coordIndices adds an independent face</td></tr>
	/// </table>
	/// Default value: "TRIANGLE_INDEXED"
	/// @param vertexDefinition specifies the data format for each vertex entry in the vertex field.
	/// The format specification is provided as a list of tuples, one tuple specifying each element of the vertex entry.
	/// Each tuple consists of a vertex element type plus a vertex element semantic.
	/// The vertex element semantic is used to identify the meaning of each element in the vertex entry.
	/// Possible vertex element semantics include:
	/// <table border="0">
	/// <tr VALIGN=TOP><td>"POSITION"</td><td>Position of this vertex; type must be "VEC3F"</td></tr>
	/// <tr VALIGN=TOP><td>"BLEND_WEIGHTS"</td><td>Blend weights for this vertex</td></tr>
	/// <tr VALIGN=TOP><td>"BLEND_INDICES"</td><td>Blend indexes for this vertex</td></tr>
	/// <tr VALIGN=TOP><td>"NORMAL"</td><td>Position at this vertex; type must be "VEC3F"</td></tr>
	/// <tr VALIGN=TOP><td>"DIFFUSE"</td><td>Diffuse color at this vertex; type must be "COLOR"</td></tr>
	/// <tr VALIGN=TOP><td>"SPECULAR"</td><td>Specular color at this vertex; type must be "COLOR"</td></tr>
	/// <tr VALIGN=TOP><td>"TEXTURE_COORDINATES"</td><td>Texture coordinate at this vertex; type must be "VEC2F"</td></tr>
	/// <tr VALIGN=TOP><td>"BINORMAL"</td><td>Binormal at this vertex (Y axis if normal is Z)</td></tr>
	/// <tr VALIGN=TOP><td>"TANGENT"</td><td>Tangent (X axis if normal is Z)</td></tr>
	/// </table>
	/// The vertex element type is used to identify the number and type of data for each element in the vertex entry.
	/// Possible vertex element types include:
	/// <table border="0">
	/// <tr VALIGN=TOP><td>"FLOAT"</td><td>A single floating point value</td></tr>
	/// <tr VALIGN=TOP><td>"VEC2F"</td><td>Two floating point values</td></tr>
	/// <tr VALIGN=TOP><td>"VEC3F"</td><td>Three floating point values</td></tr>
	/// <tr VALIGN=TOP><td>"VEC4F"</td><td>Four floating point values</td></tr>
	/// <tr VALIGN=TOP><td>"COLOR"</td><td>A single 32-bit value, encoding ARGB color components</td></tr>
	/// </table>
	/// So, for example,
	/// <table border="0">
	/// <tr><td>vertexDefinition["VEC3F","POSITION","COLOR","DIFFUSE","VEC2F","TEXTURE_COORDINATES"]</td></tr>
	/// </table>
	/// specifies a per-vertex entry which includes 3 floats for position, a 32-bit color value for diffuse color, and 2 floats for texture.
	/// Default value: [ ]
	/// @param vertexType specifies a buffer management policy for the vertex field.  Used to support advanced optimizations of
	/// hardware graphics utilization.  See indexType, below, for an enumeration of possible buffer management policy values.
	/// Default value: "DYNAMIC_WRITE_ONLY_DISCARDABLE"
	/// @param indexType specifies a buffer management policy for the index field.  Used to support
	/// advanced optimizations of hardware graphics utilization.
	/// Possible buffer management policy values include:
	/// <table border="0">
	/// <tr VALIGN=TOP><td>"STATIC"</td><td>Static buffer
	/// 	which the application rarely modifies once created.
	/// 	Modifying the contents of this buffer will involve a performance hit.</td></tr>
	/// <tr VALIGN=TOP><td>"DYNAMIC"</td><td>Indicates the application would like
	/// 	to modify this buffer with the CPU fairly often. 
	/// 	Buffers created with this flag will typically end up in AGP memory rather 
	/// 	than video memory.</td></tr>
	/// <tr VALIGN=TOP><td>"WRITE_ONLY"</td><td>Indicates the application
	/// 	will never read the contents of the buffer back, it will only ever write data.
	/// 	Locking a buffer with this flag will ALWAYS return a pointer to new, blank memory
	/// 	rather than the memory associated with the contents of the buffer;
	/// 	this avoids DMA stalls because you can write to a new memory area
	/// 	while the previous one is being used.</td></tr>
	/// <tr VALIGN=TOP><td>"DISCARDABLE"</td><td>Indicates that the application
	/// 	will be refilling the contents of the buffer regularly
	/// 	(not just updating, but generating the contents from scratch),
	/// 	and therefore does not mind if the contents of the buffer are lost somehow
	/// 	and need to be recreated. This allows and additional level of optimisation on the buffer.
	/// 	This option only really makes sense when combined with DYNAMIC_WRITE_ONLY.</td></tr>
	/// <tr VALIGN=TOP><td>"STATIC_WRITE_ONLY"</td><td>Combination of
	/// 	STATIC and WRITE_ONLY.</td></tr>
	/// <tr VALIGN=TOP><td>"DYNAMIC_WRITE_ONLY"</td><td>Combination of
	/// 	DYNAMIC and WRITE_ONLY. If you use this, strongly consider using
	/// 	DYNAMIC_WRITE_ONLY_DISCARDABLE instead if you update the
	/// 	entire contents of the buffer very regularly.</td></tr>
	/// <tr VALIGN=TOP><td>"DYNAMIC_WRITE_ONLY_DISCARDABLE"</td><td>Combination of
	/// 	DYNAMIC, WRITE_ONLY and DISCARDABLE.</td></tr>
	/// </table>	
	/// Default value: "STATIC_WRITE_ONLY"
	/// @param castShadows specifies whether this mesh will cast a shadow when shadow
	/// processing is enabled.
	/// Default value: true
	/// @param timer supplies a Timer node to activate and control mesh interpolation.
	/// Default value: NULL
	/// @param interpolators specifies a set of vertex poses, used to animate the vertex data within this Mesh.
	/// See MeshInterpolator. Default value: [ ]
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Mesh presents 3D mesh geometry.
	/// Mesh description is very flexible, see vertexType field description:
	/// Any internal mesh animations are driven from an attached Timer.
	/// @remarks Base class GeometryNode
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class Mesh : public GeometryNode {
	protected:
		NODE3D_EXPORT virtual ~Mesh() { }

	public:
		NODE3D_EXPORT Mesh() { }

		DECLARE_CLASS_LINKAGE(NODE3D_EXPORT, Mesh, GeometryNode);
		
		NODE3D_EXPORT virtual Fusion::ResultType	initialize();

		NODE3D_EXPORT virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		// mesh overrides this from geometry node and returns true
		NODE3D_EXPORT virtual				bool	useResourceGroupMaterialName() { return true; }

		// EMMA3D_EXPORT related
		NODE3D_EXPORT void		start(IObject* timer);
		NODE3D_EXPORT void		update(IObject* timer);
		NODE3D_EXPORT void		stop(IObject* timer);
		NODE3D_EXPORT double	getDuration();
	};
}
