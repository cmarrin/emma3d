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
	/// Material presents a material as a set of appearance properties.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Material {
	/// 	field SFColor4f		ambient 0.2 0.2 0.2 1.0
    /// 	field SFColor4f		diffuse 0.8 0.8 0.8 1.0
    /// 	field SFColor4f		specular 0.0 0.0 0.0 0.0
    /// 	field SFColor4f		emissive 0.0 .0 0.0 0.0
    /// 	field SFFloat		shininess 0.2
    /// 	field MFTexture		texture [ ]
	///		field SFString		sceneBlend "NONE"
	///		field SFBoolean		depthCheck	true
	///		field SFBoolean		depthWrite	true
	/// 		// Ogre material properties not implemented in V0.1
	/// 		//
	/// 		// depth_func
	/// 		// depth_bias
	/// 		// alpha_rejection
	/// 		// cull_hardware
	/// 		// cull_software
	/// 		// lighting
	/// 		// shading
	/// 		// fog_override
	/// 		// colour_write
	/// 		// max_lights
	/// 		// iteration  
	/// }
	/// @endcode
	///
	/// @param ambient specifies a material's ambient color.
	/// Default value: 0.2 0.2 0.2 1.0
	/// @param diffuse specifies a material's diffuse color.
	/// Default value: 0.8 0.8 0.8 1.0
	/// @param specular specifies a material's specular color.
	/// Default value: 0.0 0.0 0.0 0.0
	/// @param emissive specifies a material's emissive color.
	/// Default value: 0.0 0.0 0.0 0.0
	/// @param shininess specifies a material's shininess.
	/// Default value: 0.2
	/// @param texture specifies an ordered list of Texture nodes, to support multitexturing.
	/// Default value: [ ]
	/// @param sceneBlend specifies the kind of blending this material has with the existing contents of the scene.
	/// Possible values: 
	/// "NONE" : no blending is specified.
	///	"ADD" : The color of the rendering output is added to the scene. Good for exposions, flares, lights, ghosts etc. 
	/// "MODULATE" : The color of the rendering output is multiplied with the scene contents. Generally colors and darkens the scene, good for smoked glass, semi-transparent objects etc.
	/// "ALPHA_BLEND" : The alpha value of the rendering output is used as a mask. 
	/// "COLOR_BLEND" : Color the scene based on the brightness of the input colors, but don't darken.
	/// Default value: "NONE"
	/// @param depthCheck specifies whether this material renders with depth-buffer checking on or not.
	/// Default value: true
	/// @param depthWrite specifies whether this material renders with depth-buffer writing on or not.
	/// Default value: true
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Material presents a material as a set of appearance properties
	/// <p>
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class Material : public MaterialNode {
	public:
		Material() { }
		virtual ~Material() { }

		DECLARE_CLASS(Material, MaterialNode);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

	private:

	};
}