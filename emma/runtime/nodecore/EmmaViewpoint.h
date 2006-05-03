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
#include "EmmaTransformNode.h"

namespace Emma {
	
	class Camera;

	#ifdef CDK
	/// Viewpoint provides a handy place to hold camera params.  It is meant
	/// as a way-point, or a 3D bookmark.  It is NOT rendered.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Viewpoint {
	/// 	field SFVec3f		position		0 0 10
	/// 	field SFRotation	orientation		0 0 1 0
	/// 	field SFFloat		fieldOfView		0.785398
	///		field SFFloat		nearLimit		1.0
	/// 	field SFFloat		visibilityLimit	0.0
	/// 	field SFString		projectionType	"PERSPECTIVE" // or "ORTHO"
	/// 	field SFFloat		aspectRatio		XXX
	/// 	field SFString		description		""
	///     eventOut SFBoolean  isBound
	/// }
	/// @endcode
	///
	/// @param position specifies the location of the Viewpoint, establishing the camera's eyepoint.
	///	Position is relative to the coordinate system's origin (0,0,0)
	/// Default value: 0 0 10
	/// @param orientation specifies the Viewpoint's orientation, establishing the camera's direction of view.
	/// orientation specifies a rotation RELATIVE to the default orientation. In the default position
	/// and orientation, the viewer is on the Z-axis looking down the -Z-axis toward the origin with +X to the right and +Y
	/// straight up.
	/// For example:
	///				default direction is 0 0 -1
	///				to look to the left ( direction -1 0 0 ), use 0 1 0, Math.PI/2
	///             to look to the right( direction 1 0 0 ), use 0 1 0, -Math.PI/2
	///				to look back ( direction 0 0 1 ), use 0 1 0, Math.PI
	/// Default value: 0 0 1 0
	/// @param fieldOfView If <tt>orthographic</tt> is <tt>FALSE</tt>, <tt>fieldOfView</tt> specifies
	/// the Viewpoint's minimum viewing angle in radians.  If <tt>orthographic</tt> is <tt>TRUE</tt>,
	/// <tt>fieldOfView</tt> specifies the height of the viewing frustum.
	/// Default value: 0.785398
	/// @param nearLimit specifies near distance in front of which geometry will not be rendered.
	/// Default value: 1.0
	/// @param visibilityLimit specifies a far distance beyond which geometry may not be rendered.
	/// A value of 0.0 indicates an infinite visibility limit.
	/// <br> XXX this should be moved to a NavigationInfo node
	/// Default value: 0.0
	/// @param projectionType controls which projection is used.
	/// Possibilities include "PERSPECTIVE" and "ORTHOGRAPHIC".
	/// Default value: "PERSPECTIVE"  XXX should be restructured as the following:
	/// @param orthographic controls whether a perspective or an orthographic projection is used.
	/// Default value: false
	/// @param aspectRatio specifies the proportion of the viewing frustum.
	/// <br> XXX this should be determined by the surface consuming the camera (e.g. window viewport).
	/// @param description provides a descriptive label for this Viewpoint, which may be used
	/// to identify and select this Viewpoint in a navigational user interface.
	/// @param isBound eventOut that fires when it is bound/unbound to the Camera
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Viewpoint provides a handy place to hold camera params.  It is meant
	/// as a way-point, or a 3D bookmark.  It is NOT rendered.
	/// @remarks Base class GeometryNode
	/// @author Murat Aktihanoglu @date 6/7/2005
	#endif // SDK

	// XXX For now, we subclass from TransformNode, but we readlly didn't want
	// to pull in all those extra fields!  
	class Viewpoint : public TransformNode {
	public:
		Viewpoint() { }
		virtual ~Viewpoint() {}

		DECLARE_CLASS(Viewpoint, TransformNode);
   
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual void				parentTransformChanged(Fusion::IObject* parent);

	private:
		
		void _updateCameraIfBound();
		// might return NULL if not bound
		Camera *getCameraBoundFrom();
	};
	
}
