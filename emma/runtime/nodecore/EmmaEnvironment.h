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
#include "EmmaNode.h"

namespace Emma {

	#ifdef CDK
	/// Environment presents a scene's global rendering parameters.
	/// Note that multiple scenes can each have their own unique Environment. 
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Environment {
	/// 	field	SFString	shadingModel		""
	/// 	field	SFString	shadowTechnique		""
	/// 	field	SFDouble	particleTimeFactor	1.0
	/// 	field	SFString	detailLevel 		"SOLID"
	/// 	field	SFDouble	lodBias				1.0
	/// 	field	SFColor3f	backgroundColor 	black
	/// 	field	SFColor3f	ambientColor		0.5 0.5 0.5
	///		field	SFBoolean	headlight			true
	///		field	SFNode		camera				Camera {}
	///		field	SFNode		viewer				Viewer {}
	///     field   MFNode      viewpoints          []
	///		field	SFString	sceneManagerType	"GENERIC"
	///		field	SFURL		worldGeometry		""
	/// }
	/// @endcode
	///
	/// @param shadingModel specifies the name of a shading model used to render the scene.
	/// Possible values are "FLAT", "GOURAUD" or "PHONG".
	/// Default value: "GOURAUD"
	/// @param shadowTechnique specifies the name of the shadow casting technique to be used.
	/// Possible values are "SHADOWTYPE_NONE", "SHADOWTYPE_STENCIL_MODULATIVE", "SHADOWTYPE_STENCIL_ADDITIVE",
	///	"SHADOWTYPE_TEXTURE_MODULATIVE"
	/// Default value: "SHADOWTYPE_NONE"
	/// @param particleTimeFactor specifies a global rate for all particle system rendering.
	/// Default value: 1.0
	/// @param detailLevel specifies the geometric representation used to render the scene.
	/// Possible values are "SOLID", "POINTS" or "WIREFRAME".
	/// Default value: "SOLID"
	/// @param lodBias specifies a global bias for selecting Level of Detail within the scene.
	/// Default value: 1.0
	/// @param backgroundColor specifies a background color for the scene.
	/// Default value: 0 0 0
	/// @param ambientColor specifies overall ambient color lighting for all objects in the scene.
	/// Default value: 0.5 0.5 0.5
	/// @param headlight specifies if a default directional light attached to the camera should
	///	be created in the scene.
	/// Default value: true
	/// @param camera the current Camera node used in this scene
	/// @param viewer the current Viewer used to navigate this scene
	/// @param viewpoints references to viewpoints in the scene, for use by the Viewer, if it chooses
	/// @param worldGeometry Sets the source of the 'world' geometry, i.e.
	///	the large, mainly static geometry making up the world e.g. rooms, landscape etc. 
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Environment presents a scene's global rendering parameters.
	/// Note that multiple scenes can each have their own unique Environment.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/1/2005
	#endif // SDK

	class Environment : public Node {
	public:
		Environment();
		virtual ~Environment();

		DECLARE_CLASS(Environment, Node);

		virtual Fusion::ResultType	initialize();
		
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		void setIScene(void *s);
		
 	private:
		IScene *		myScene;
	};
	
}
