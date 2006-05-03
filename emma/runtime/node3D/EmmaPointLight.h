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
	/// PointLight defines a point light source at a 3D location in the local coordinate system.
	/// Point lights operate in a sphere around the light, so the farther you get from it, 
	/// the "wider" the range of normals lit. 
	/// At infinite distance, the point light approximates a directional light.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// PointLight {
	/// 	field	SFVec3f	location	0 0 0
	/// 	field	SFVec3f	attenuation	1 0 0
	/// 	field	SFFloat	radius		100
	/// 			// from LightNode
	/// 	field	SFBoolean	on				true
	/// 	field	SFColor3f	color			white
	/// 	field	SFColor3f	specularColor	white
	/// }
	/// @endcode
	///
	/// @param location specifies the position of the center of the light, in local coordinate space.
	/// Default value: 0 0 0
	/// @param attenuation specifies, using 3 coefficients, how the PointLight node's illumination
	/// falls off with distance. Parameters are constant, linear and quadratic:
	/// constant 	The constant factor in the attenuation formula: 1.0 means never attenuate, 0.0 is complete attenuation
	/// linear 		The linear factor in the attenuation formula: 1 means attenuate evenly over the distance
	/// quadratic 	The quadratic factor in the attenuation formula: adds a curvature to the attenuation formula.
	/// Default value: 1 0 0
	/// @param radius specifies how far from its location a PointLight node illuminates geometry.
	/// Default value: 100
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
	/// PointLight defines a point light source at a 3D location in the local coordinate system.
	/// A point light source emits light equally in all direction; that is, it is omnidirectional.
	/// PointLights are specified in the local coordinate system and are affected by
	/// ancestor transformations.
	/// 
	/// With <tt>r</tt> as the distance from the light to the surface that is being illuminated,
	/// the <tt>attenuation</tt> factor is evaluated as follows:
	/// @code
	/// 1/max(attenuation[0] + attenuation[1] * r + attenuation[2] * r^2, 1)
	/// @endcode
	/// In other words, the three components of the <tt>attenuation</tt> value provide
	/// the constant, linear, and quadratic coefficients of the attenuation equation.
	/// The default (1, 0, 0) provides no attenuation.  An <tt>attenuation</tt> value of (0, 0, 0) is
	/// identical to the default.  <tt>attenuation</tt> component values must be greater than or
	/// equal to zero.
	///
	/// Both <tt>radius</tt> and <tt>position</tt> are affected by the transformations of
	/// ancestors (scales affect <tt>radius</tt>, and transformations affect <tt>position</tt>).
	/// The value of the <tt>radius</tt> field is always positive.
	///
	/// For further details on the lighting model, see @ref Lighting.
	/// <br> XXX verify with Ogre's lighting model, and revise to match.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// PointLight defines a point light source at a 3D location in the local coordinate system.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK

	class PointLight : public LightNode {
	public:
		PointLight() { }
		virtual ~PointLight() { }

		DECLARE_CLASS(PointLight, LightNode);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

	protected:
	private:
	};
}