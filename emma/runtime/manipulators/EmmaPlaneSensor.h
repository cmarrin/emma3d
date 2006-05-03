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
#include "EmmaPlaneProjector.h"
#include "EmmaPlane.h"
#include "EmmaEventHandler.h"

namespace Emma {

	class Fusion::Value;

	#ifdef CDK
	/// The PlaneSensor node is a simple manipulator that maps mouse movement
	/// onto a plane, specified by the 'plane' field.  Input is in normalized
	/// device coordinates (NDC), or {x,y} = {[0..1],[0..1]}.  Output is a 3D
	/// point in world space.  
	/// 
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// PlaneSensor {
	///     field SFVec4f plane 0 1 0 0
	///     eventIn SFVec2f ndcIn
	///     eventIn SFVec2f startPosIn
	///     eventOut SFVec3f transOut
	///     eventOut SFVec3f worldOut
    /// }
	/// @endcode
	///
	/// @param plane 4-vector defining a plane: first three vector elements is
	/// the plane normal, the fourth element is the distance of the plane from
	/// the origin.  The vector actually represents A, B, C, and D in the plane
	/// equation Ax + By + Cz + D = 0.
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
	/// the PlaneSensor to start at a particular point.  Typically this is done
	/// at mouse-down:
	/// Example: 
	/// @code
	/// DEF MyShape Shape {
	///    ...
	///    pickEvent  DO { 
	///      if ( self.pickEvent == "OVERBUTTONDOWN" ) then
	///		    MyPlaneSensor.startPosIn = self:_getMousePos();
	///      end
	///    }
	/// }
	/// @endcode
	/// @param worldOut projection of ndcIn onto given plane
	/// @param transOut 3D vector relative to the projected startPosIn,
	/// suitable for sending to the translation field of an object.
	/// Example:
	/// @code
	/// DEF MyPlaneSensor PlaneSensor {
	///    plane 0 0 1 0
	///    transOut DO { 
	///       MyShape.translation = MyShape.translation + self.transOut;
	///    } 
	/// }
	/// @endcode
	/// @author Rick Pasetto @date 10/7/2005
	#endif //CDK

	#ifdef SDK
	/// The PlaneSensor node is a simple manipulator that maps mouse movement
	/// onto a plane, specified by the 'plane' field.  Input is in normalized
	/// device coordinates (NDC), or {x,y} = {[0..1],[0..1]}.  Output is a 3D
	/// point in world space.  
	/// @author Rick Pasetto @date 12/26/2005
	#endif // SDK
	class PlaneSensor : public Node, public EventHandler {

	public:
		PlaneSensor();
		virtual ~PlaneSensor();

		DECLARE_CLASS(PlaneSensor, Node);

		Fusion::ResultType initialize();
		
		virtual Fusion::ResultType beginFieldFiring(const char* property, const Fusion::Value& value);

	    virtual bool handleEvent(const Event& event);
	
	private:
		Fusion::Vec3f	    project(const Fusion::Vec2f &point);

		PlaneProjector			myPlaneProj;
		Plane					myPlane;

		void reset();
	};
	
}
