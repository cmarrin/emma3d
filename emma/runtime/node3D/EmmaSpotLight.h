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
#include "EmmaPointLight.h"

namespace Emma {
	
	#ifdef CDK
	/// SpotLight defines a light source at a 3D location in the local coordinate system
	/// which emits light along a given direction vector, constrained within a solid angle.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// SpotLight {
	/// 	field	SFVec3f	direction	0 0 -1
	/// 	field	SFFloat	beamWidth	0.261799395
	/// 	field	SFFloat	cutOffAngle	0.34906584
	/// 	field	SFFloat	fallOff		1.0
	///			// from PointLight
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
	/// @param direction specifies the direction vector of the central axis of illumination emanating from the
	/// light source in the local coordinate system.
	/// Default value: 0 0 -1
	/// @param beamWidth specifies an inner solid angle in which the light source emits light at uniform
	/// full intensity.
	/// Default value: 0.261799395
	/// @param cutOffAngle specifies the outer bound of the solid angle of illumination.  The light source
	/// does not emit light outside of this solid angle.
	/// Default value: 0.34906584
	/// @param fallOff specifies a factor which controls the fall off of light between beamWidth (full intensity)
	/// and cutOffAngle (no intensity).
	/// Default value: 1.0
	///
	/// @param location specifies the position of the apex of the solid angle which bounds light emission from this source.
	/// Default value: 0 0 0
	/// @param attenuation specifies, using 3 coefficients, how the SpotLight node's illumination
	/// falls off with distance.
	/// Default value: 1 0 0
	/// @param radius specifies how far from its location a SpotLight node illuminates geometry.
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
	/// SpotLight defines a light source at a 3D location in the local coordinate system
	/// which emits light along a given direction vector, constrained within a solid angle.
	/// A SpotLight illuminates geometry nodes that respond to light sources, if they intersect
	/// the cone of light defined by the SpotLight's solid angle and radius parameters.
	/// SpotLights are specified in the local coordinate system and are affected by
	/// ancestor transformations.
	///
	/// Both cutOffAngle and beamWidth are specified as half-angles (symmetric around the
	/// light's central axis), given in radians.
	/// If the beamWidth is greater than the cutOffAngle, beamWidth is defined to be equal to the cutOffAngle
	/// and the light source emits full intensity within the entire solid angle defined by cutOffAngle.
	/// Both beamWidth and cutOffAngle must be greater than 0.0 and less than or equal to PI/2.
	/// The default fallOff factor (1.0) yields a linear rate of falloff from beamWidth to cutOffAngle.
	/// A fallOff value < 1 yields a slower falloff; a fallOff factor > 1 yields a faster falloff effect
	/// along the sides of the light cone.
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
	/// SpotLight defines a light source at a 3D location in the local coordinate system
	/// which emits light along a given direction vector, constrained within a solid angle.
	/// @remarks Base class PointLight
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK

	class SpotLight : public PointLight {
	public:
		SpotLight() { }
		virtual ~SpotLight() { }

		DECLARE_CLASS(SpotLight, PointLight);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

	protected:
	private:
	};
}