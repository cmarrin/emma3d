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
#include "EmmaLightNode.h"

namespace Emma {
	
	#ifdef CDK
	/// DirectionalLight defines a directional light source that illuminates along rays parallel to
	/// a given 3-dimensional vector.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// DirectionalLight {
	/// 	field	SFVec3f	direction	0 0 -1
	/// 			// from LightNode
	/// 	field	SFBoolean	on				true
	/// 	field	SFColor3f	color			white
	/// 	field	SFColor3f	specularColor	white
	/// }
	/// @endcode
	///
	/// @param direction specifies the direction vector of the illumination emanating from the
	/// light source in the local coordinate system.
	/// Default value: 0 0 -1
	///
	/// @param on specifies whether geometry will be illuminated from this source.
	/// Default value: true
	/// @param color specifies the spectral color properties of the direct light emission.
	/// Default value: white
	/// @param specularColor specifies the spectral color properties of the specular illumination component.
	/// Default value: white
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// DirectionalLight defines a directional light source that illuminates along rays parallel to
	/// a given 3-dimensional vector.  Light is emitted along parallel rays from an infinite distance away.
	/// A directional light source illuminates only the children and descendants of its parent group.
	/// DirectionalLight nodes do not attenuate with distance.  The accumulated transformations of the
	/// DirectionalLight object's parent nodes are applied to the direction vector to determine the
	/// world space direction vector.
	///
	/// For further details on the lighting model, see @ref Lighting.
	/// <br> XXX verify with Ogre's lighting model, and revise to match.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// DirectionalLight defines a directional light source that illuminates along rays parallel to
	/// a given 3-dimensional vector.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK

	class DirectionalLight : public LightNode {
	public:
		DirectionalLight() { }
		virtual ~DirectionalLight() { }

		DECLARE_CLASS(DirectionalLight, LightNode);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

	protected:
	private:
	};
}