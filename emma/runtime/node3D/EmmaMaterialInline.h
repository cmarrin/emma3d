/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005 Manyone Foundation http://www.manyone.net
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
#include "EmmaMaterialNode.h"

namespace Emma {
	
	#ifdef CDK
	/// MaterialInline presents a material loaded from a material file.
	/// Material description file formats currently supported include:
	/// <ul>
	/// <li> Ogre .material file
	/// </ul>
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// MaterialInline {
	///		field	 SFString	name		""
	/// 	field	 MFString	assetURLs	[]
	/// }
	/// @endcode
	///
	/// @param name provides the Material name from the specified .material file.
	/// A .material file may contain many material definitions, this field specifies which material
	/// @param assetURLs specifies the material filenames to be loaded and used in the scene.
	/// Default value: []
	/// is to be used for this node.
	/// Default value: ""
	///
	/// @remarks The properties of this node can be changed by accessing them in lua, for example:
	/// MaterialInline {
	/// 	DEF  =		"MAT1",
	/// 	name =		"Heart"
	/// 	assetURLs =	{ "heart.program", "heart.material"},
	/// }
	/// self.MAT1.technique[0].pass[0].ambient = Color.WHITE
	/// 
	/// The list of properties :
	/// 
	///	1 ) SFBoolean lod_distances
	/// This attribute controls the distances at which different Techniques can come into effect.
	/// 
	///2 ) SFBoolean receive_shadows
	/// This attribute controls whether objects using this material can have shadows cast upon them.
	/// 
	/// 3 ) SFBoolean transparency_casts_shadows
	/// This attribute controls whether transparent materials can cast certain kinds of shadow.
	/// 
	/// 4 ) MFNode technique
	/// A material can be made up of many techniques - a technique is one way of achieving the effect you are looking for. 
	/// You can supply more than one technique in order to provide fallback approaches where a card does not have the 
	/// ability to render the preferred technique, or where you wish to define lower level of detail versions of the 
	/// material in order to conserve rendering power when objects are more distant.
	/// 
	/// 	4.1 ) SFInt32 lod_index
	/// 	Sets the level-of-detail (LOD) index this Technique belongs to. 
	/// 
	/// 	4.2 ) MFNode pass
	/// 	Each technique can be made up of many passes (See section 3.1.2 Passes), that is a complete render of the 
	/// 	object can be performed multiple times with different settings in order to produce composite effects.
	///	
	/// 		4.2.1 ) ambient
	/// 		4.2.2 ) diffuse
	///			4.2.3 ) specular
	/// 		4.2.4 ) emissive
	/// 		4.2.5 ) scene_blend
	/// 		4.2.6 ) depth_check
	/// 		4.2.7 ) depth_write
	/// 		4.2.8 ) depth_func
	/// 		4.2.9 ) depth_bias
	///			4.2.10 ) alpha_rejection
	/// 		4.2.11 ) cull_hardware
	/// 		4.2.12 ) cull_software
	/// 		4.2.13 ) lighting
	/// 		4.2.14 ) shading
	/// 		4.2.15 ) fog_override
	/// 		4.2.16 ) colour_write
	/// 		4.2.17 ) max_lights
	/// 		4.2.18 ) iteration  
	/// 		4.2.19 ) MFNode texture_unit
	///	
	/// 			4.2.19.1 ) texture
	/// 			4.2.19.2 ) anim_texture
	///				4.2.19.3 ) cubic_texture
	/// 			4.2.19.4 ) tex_coord_set
	/// 			4.2.19.5 ) tex_address_mode
	/// 			4.2.19.6 ) filtering
	/// 			4.2.19.7 ) max_anisotropy
	/// 			4.2.19.8 ) colour_op
	/// 			4.2.19.9 ) colour_op_ex
	///				4.2.19.10 ) colour_op_multipass_fallback
	///				4.2.19.11 ) alpha_op_ex
	///				4.2.19.12 ) env_map
	///				4.2.19.13 ) scroll
	///				4.2.19.14 ) scroll_anim
	///				4.2.19.15 ) rotate
	///				4.2.19.16 ) rotate_anim
	///				4.2.19.17 ) scale
	///				4.2.19.18 ) wave_xform 
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// MaterialInline presents a material loaded from a material file.
	/// Material description file formats currently supported include:
	/// <ul>
	/// <li> Ogre .material file
	/// </ul>
	/// <p>
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class MaterialInline : public MaterialNode {
	public:
		MaterialInline() { }
		virtual ~MaterialInline() { }

		DECLARE_CLASS(MaterialInline, MaterialNode);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value);

	private:
	};
}