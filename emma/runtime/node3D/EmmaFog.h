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
#include "EmmaNode.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Fog
	//
	//  Represents fog information for the scene
	//		fields:
	//			field	SFString		fogMode	"FOG_NONE"
	//											FOG_NONE 	No fog.
	//											FOG_EXP 	Fog density increases exponentially from the camera (fog = 1/e^(distance * density)).
	//											FOG_EXP2 	Fog density increases at the square of FOG_EXP, i.e. even quicker (fog = 1/e^(distance * density)^2).
	//											FOG_LINEAR 	Fog density increases linearly between the start and end distances.
	//
	//			field	SFColor			fogColor
	//			field	SFFloat			expDensity	0.001
	//			field	SFFloat			linearStart	0.0
	//			field	SFFloat			linearEnd	1.0
	//
	//////////////////////////////////////////////////////////////////////////////
	
	#ifdef CDK
	/// Fog establishes fog processing for the containing scene.
	/// XXX Should this be in the Environment node?
	///
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Fog {
	/// 	field	SFString	fogMode		"FOG_NONE"
	/// 	field	SFColor		fogColor	1 1 1
	/// 	field	SFFloat		expDensity	0.001
	/// 	field	SFFloat		linearStart	0.0
	/// 	field	SFFloat		linearEnd	1.0
	/// }
	/// @endcode
	///
	/// @param fogMode specifies the fog processing method to be used in this scene.
	/// Possible values are "FOG_NONE", "FOG_EXP", "FOG_EXP2", and "FOG_LINEAR".
	/// Default value: "FOG_NONE"
	/// <br>XXX Should be "NONE", "EXPONENTIAL", "EXPONENTIAL_SQUARED", and "LINEAR".
	/// @param fogColor specifies the color of the fog to be rendered.
	/// Default value: 1 1 1
	/// @param expDensity specifies how density increases over depth under EXPONENTIAL fog processing.
	/// Default value: 0.001
	/// @param linearStart specifies the distance away from the camera where LINEAR fog processing starts.
	/// Default value: 0.0
	/// @param linearEnd specifies the distance away from the camera where LINEAR fog processing ends with opacity.
	/// Default value: 1.0
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// XXX To be written
	/// @code
	///	FOG_NONE 	No fog.
	///	FOG_EXP 	Fog density increases exponentially from the camera (fog = 1/e^(distance * density)).
	///	FOG_EXP2 	Fog density increases at the square of FOG_EXP, i.e. even quicker (fog = 1/e^(distance * density)^2).
	///	FOG_LINEAR 	Fog density increases linearly between the start and end distances.
	/// @endcode
	///
	/// <p>
	/// <b>Derivation:</b>
	/// </p>
	/// <p>
	/// Node <- Fog
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Fog establishes fog processing for the containing scene.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/3/2005
	#endif // SDK


	class Fog : public Node {
	public:
		Fog() { }
		virtual ~Fog() { }

		DECLARE_CLASS(Fog, Node);
		
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

	protected:
	private:
	};
}
