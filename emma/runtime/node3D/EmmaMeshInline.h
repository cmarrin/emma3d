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
	
	#ifdef CDK
	/// MeshInline presents 3D mesh geometry, loaded from a mesh description file.
	/// Mesh description file formats currently supported include:
	/// <ul>
	/// <li> Ogre .mesh file
	/// </ul>
	/// Any internal mesh animations are driven from an attached Timer.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// MeshInline {
	/// 	field	SFURL		url					""
	/// 	field 	MFAnimation	currentAnimations	[ ]
	///		field    MFMeshBone	bones				[ ]
	/// 	field	SFTimerNode	timer				NULL
	/// 	field	SFBoolean	castShadows			true
	///		field	MFString	assetURLs			[ ]
	///		field	SFBoolean	normalizeNormals	false
	///
	/// 	eventOut	MFAnimationInfo	animations	// from LoadStatusNode
	/// 	eventOut	SFEnumeration	loadStatus	// not implemented in V0.1
	/// 	eventOut	SFTime			loadTime	// not implemented in V0.1
	/// }
	/// @endcode
	///
	/// @param url specifies a mesh filename to be loaded and presented in the scene.
	/// Default value: ""
	/// @param currentAnimations specifies 0 or more MeshAnimation objects,
	/// each of which names an animation internal to the loaded mesh file.  Any
	/// and all mesh animations found will be actively animated simultaneously.
	/// See MeshAnimation.
	/// Default value: [ ]
	/// @param timer supplies a Timer node to activate and control mesh animation.
	/// Default value: NULL
	/// @param castShadows specifies whether this mesh will cast a shadow when shadow
	/// processing is enabled.
	/// Default value: true
	/// @param assetURLs specifies a list of external assets that this MeshInline uses,
	/// and that are not directly referenced from the .mesh file, 
	///	usually ".material" and ".program" files.
	/// Emma needs these explicit references since it does not preload all existing material 
	/// scripts found in a directory.
	/// IMPORTANT : Since .material files reference to programs found in .program files
	/// .program files should always be listed BEFORE the .material files.
	/// for example [ "robot.program", "robot.material", "robotArm.material", "http://www.emma3d.org/media/ogre/robotLeg.material"  ]
	/// All these material scripts will be parsed but not loaded/created until they are actually used.
	/// Default value: [ ]
	/// @param normalizeNormals specifies whether hardware should automatically normalize the normals of the model
	///	when it is scaled. If this is false, scaling the model can cause dynamic lighting artifacts.
	/// You only need to set this if you will be scaling your model extensively.
	/// Default value: false
	/// @param animations lists all animations found within the currently loaded mesh.
	/// @param loadStatus indicates the status of the mesh file that is loading.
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
	/// MeshInline presents 3D mesh geometry, loaded from a mesh description file.
	/// Mesh description file formats currently supported include:
	/// <ul>
	/// <li> Ogre .mesh file
	/// </ul>
	/// Any internal mesh animations are driven from an attached Timer.
	/// @remarks Base class GeometryNode
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class MeshInline : public GeometryNode {
	public:
		MeshInline() { }
		virtual ~MeshInline() { }

		DECLARE_CLASS(MeshInline, GeometryNode);
		
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		// timing related
		void		start(IObject* timer);
		void		update(IObject* timer);
		void		stop(IObject* timer);
		double		getDuration();

	private:
		void		_initializeChildren();
	};
}
