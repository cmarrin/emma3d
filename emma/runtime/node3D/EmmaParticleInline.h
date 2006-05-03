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
#include "EmmaGeometryNode.h"

namespace Emma {

	#ifdef CDK
	/// ParticleInline presents particle system geometry, loaded from a particle system description file.
	/// Particle system description file formats currently supported include:
	/// <ul>
	/// <li> Ogre .particle file
	/// </ul>
	/// The particle system animation is driven by an internal clock.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// ParticleInline {
	/// 	field	SFURL		url		""
	///		field	SFString	name	""
	///		field	MFString	assetURLs			[ ]
	///
	///		// from LoadStatusNode
	/// 	eventOut	SFEnumeration	loadStatus	// not implemented in V0.1
	/// 	eventOut	SFTime			loadTime	// not implemented in V0.1
	/// }
	/// @endcode
	///
	/// @param url specifies a particle system filename to be loaded and presented in the scene.
	/// Default value: ""
	/// @param name specifies the particle system to be loaded from the file specified in the url field.
	/// Each .particle file may contain many different Particle systems. This field lets the user choose one.
	/// Default value: ""
	/// @param assetURLs specifies a list of external assets that this MeshInline uses,
	/// and that are not directly referenced from the .mesh file, 
	///	usually ".material" and ".program" files.
	/// Emma needs these explicit references since it does not preload all existing material 
	/// scripts found in a directory.
	/// for example [ "robot.material", "materials/robotArm.material", "http://www.emma3d.org/media/ogre/robotLeg.material", "demo.program" ]
	/// All these material scripts will be parsed but not loaded/created until it is requested 
	/// by Ogre.
	/// Default value: [ ]
	/// @param loadStatus indicates the status of the particle system file that is loading.
	/// Possible values are "NONE", "REQUESTED", "FAILED", "ABORTED", and "LOADED".
	/// See @ref LoadStatusNode.
	/// @param loadTime sends the current time whenever a load succeeds.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// ParticleInline presents particle system geometry, loaded from a particle system description file.
	/// Particle system description file formats currently supported include:
	/// <ul>
	/// <li> Ogre .particle file
	/// </ul>
	/// The particle system animation is driven by an internal clock.
	/// @remarks Base class GeometryNode
	/// @author Murat Aktihanoglu @date 5/31/2005
	#endif // SDK

	class ParticleInline : public GeometryNode {
	public:
		ParticleInline() { }
		virtual ~ParticleInline() { }

		DECLARE_CLASS(ParticleInline, GeometryNode);
		
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
	};
}