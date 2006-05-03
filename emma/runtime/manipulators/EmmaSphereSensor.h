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

#include "EmmaNode.h"
#include "EmmaSphereSectionProjector.h"
#include "EmmaSpherePlaneProjector.h"
#include "EmmaSphereSheetProjector.h"
#include "EmmaSphere.h"
#include "EmmaEventHandler.h"

namespace Emma {

	class Fusion::Value;

	#ifdef CDK
	/// The SphereSensor node is a simple manipulator that maps mouse movement
	/// onto a sphere or sphere-like projection, specified by the 'sphere'
	/// field.  Input is in normalized device coordinates (NDC), or {x,y} =
	/// {[0..1],[0..1]}.  Output is a 3D point in world space.  
	/// 
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// SphereSensor {
	///     field SFString type "SHEET"
	///     field SFVec4f sphere 0 0 0 1
	///     eventIn SFVec2f ndcIn
	///     eventIn SFVec2f startPosIn
	///     eventOut SFVec3f worldOut
	///     eventOut SFVec3f rotOut
    /// }
	/// @endcode
	///
	/// @param sphere 4-vector defining a sphere: first three vector elements
	/// is the sphere center, the fourth element is the radius
	/// @param ndcIn input mouse movement in Normalized Device Coordinates.
	/// You can use a WindowSensor and a ValueSensor in tandem to get NDC.
	/// Example: 
	/// @code
	/// DEF V ValueSensor { valueOfInterest [ "MOUSEX", "MOUSEY" ] }
	/// DEF W WindowSensor {}
	/// function _getMousePos() {
	///    return SFVec2f( V.value[0] / W.size[0], ( W.size[1] - V.value[1] ) / W.size[1]);
	/// }
	/// @endcode
	/// @param startPosIn send an NDC to this eventIn when you want to reset
	/// the SphereSensor to start at a particular point.  Typically this is done
	/// at mouse-down:
	/// Example: 
	/// @code
	/// DEF MyShape Shape {
	///    ...
	///    pickEvent  DO { 
	///      if ( self.pickEvent == "OVERBUTTONDOWN" ) then
	///		    MySphereSensor.startPosIn = self:_getMousePos();
	///      end
	///    }
	/// }
	/// @endcode
	/// @param worldOut 3D point projection of ndcIn
	/// @param rotOut Rotation vector relative to the projected point
	/// startPosIn suitable for sending to the rotation field of a node
	/// Example:
	/// @code
	/// DEF MySphereSensor SphereSensor {
	///    sphere 0 0 0 1
	///    rotOut DO { 
	///       MyShape.rotation = self.rotOut;
	///    } 
	/// }
	/// @endcode
	/// @param type type of sphere projection to use.  One of:
	/// <table border="1">
	/// <tr><td>"SHEET"</td>  
	/// <td>A projector that is a sphere with a hyperbolic sheet draped over
	/// it.  As the mouse moves away from the sphere, rotation gradually turns
	/// into pure roll.  This projector is good for trackballs that want to do
	/// a continuous roll. It allows pure roll as you move away from the
	/// sphere. Warning: This projector tends to become very unstable when the
	/// mouse position is beyond about 2*radius from the center of the
	/// sphere. Therefore, it is best to use this as a large, window-sized 
	/// trackball.</td></tr> 
	/// <tr><td>"SECTION"</td>
	/// <td>This projector projects the mouse position onto the section of a
	/// sphere that has been sliced by a plane.  The tolerance slice can be
	/// specified as a fraction of the radius of the sphere. The projection
	/// point will not extend beyond the sliced portion of the sphere. This
	/// projector is good for trackballs that only do pure roll when the mouse
	/// is off the sliced portion of the sphere.</td></tr> 
	/// <tr><td>"PLANE"</td>
	/// <td>This projector projects the mouse position onto a sphere with a
	/// plane cutting through it.  When the mouse position projects on to the
	/// plane, the rotations will be as if the plane is being dragged, causing
	/// the sphere to rotate beneath it.</td></tr>
	/// </table>
	/// @author Rick Pasetto @date 10/7/2005
	#endif //CDK

	#ifdef SDK
	/// The SphereSensor node is a simple manipulator that maps mouse movement
	/// onto a sphere or sphere-like projection, specified by the 'sphere'
	/// field.  Input is in normalized device coordinates (NDC), or {x,y} =
	/// {[0..1],[0..1]}.  Output is a 3D point in world space.  
	/// @author Rick Pasetto @date 12/26/2005
	#endif // SDK
	class SphereSensor : public Node, public EventHandler {

	public:
		SphereSensor();
		virtual ~SphereSensor();

		DECLARE_CLASS(SphereSensor, Node);

		Fusion::ResultType initialize();
		
		virtual Fusion::ResultType beginFieldFiring(const char* property, const Fusion::Value& value);

	    virtual bool handleEvent(const Event& event);
	
	private:

		SpherePlaneProjector    mySpherePlaneProj;
		SphereSheetProjector	mySphereSheetProj;
		SphereSectionProjector	mySphereSectionProj;
		
		Sphere mySphere;

		Fusion::Vec2f			myStartPos;
		
		void reset();
	};
	
}
