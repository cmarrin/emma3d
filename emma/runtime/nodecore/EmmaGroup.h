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

	#ifdef CDK
	/// Group contains a TransformNode interface, a picking interface, and a list of ChildNodes to be rendered under that Transform.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Group {
	/// 		// from TransformNode
	/// 	field SFVec3f		translation			0 0 0
	/// 	field SFRotation	rotation			0 1 0 0
	/// 	field SFVec3f		scale				1 1 1
	/// 	field SFRotation	scaleOrientation	0 1 0 0
	/// 	field SFVec3f		center				0 0 0
	/// 	field SFBoolean		visible				true
	/// 		// from PickableNode.  Note: picking not yet implemented for Groups
	/// 	field SFBoolean		pickable			false
	/// 	eventOut SFDouble	clickTime
	/// 	eventOut SFString	pickEvent	// see table below for return values
	/// 	
	/// 	field MFChildNode	children			[ ]
	/// }
	/// @endcode
	///
	/// @param translation specifies a translation of the coordinate system.
	/// Default value: 0 0 0
	/// @param rotation specifies a rotation of the coordinate system.
	/// Default value: 0 1 0 0
	/// @param scale specifies a non-uniform scale of the coordinate system.
	/// Default value: 1 1 1
	/// @param scaleOrientation specifies a rotation of the coordinate system
	/// before the scale (in order to specify scale factors in an arbitrary orientation, e.g. skew).
	/// scaleOrientation is applied only to the scale operation.
	/// Default value: 0 1 0 0
	/// @param center specifies a translation offset from the origin of the
	/// local coordinate system, to establish a new center of  transformation.
	/// Default value: 0 0 0
	/// @param visible specifies if the children of this node will be visible or not
	/// Default value: true
	/// @param pickable specifies if the children of this node will be processed for pick testing or not
	/// Default value: false
	/// @param clickTime returns the eventTime when the pointing device's Left button is pressed
	/// @param pickEvent returns a string enumerating the occurance of a new pick event.
	/// Refer to the table below for a complete enumeration of these events.
	/// @param children enumerates a list of ChildNodes to be traversed for rendering.
	/// Default value: [ ]
	/// <p>
	/// The pickEvent string constants returned include:
	/// <p><table border="0">
	/// <tr><td>"ENTERED"</td><td>Pointing device has moved over this geometry</td></tr>
	/// <tr><td>"EXITED"</td><td>Pointing device has moved off of this geometry</td></tr>
	/// <tr><td>"OVERMOVED"</td><td>Pointing device has moved while over this geometry</td></tr>
	/// <tr><td>"OVERBUTTONDOWNMOVED"</td><td>Pointing device has moved while at least one of its buttons remains held down</td></tr>
	/// <tr><td>"OVERBUTTONDOWN"</td><td>Pointing device Left button has been pressed while over this geometry</td></tr>
	/// <tr><td>"OVERMBUTTONDOWN"</td><td>Pointing device Middle button has been pressed while over this geometry</td></tr>
	/// <tr><td>"OVERRBUTTONDOWN"</td><td>Pointing device Right button has been pressed while over this geometry</td></tr>
	/// <tr><td>"OVERBUTTONUP"</td><td>Pointing device Left button has been released</td></tr>
	/// <tr><td>"OVERMBUTTONUP"</td><td>Pointing device Middle button has been released</td></tr>
	/// <tr><td>"OVERRBUTTONUP"</td><td>Pointing device Right button has been released</td></tr>
	/// </table>
	/// </p>
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// See @ref TransformNode.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Group contains a TransformNode interface, a picking interface, and a list of ChildNodes to be rendered under that Transform.
	/// @remarks Base class TransformNode
	/// @author Chris Marrin, Murat Aktihanoglu @date 5/24/2005
	#endif // SDK

	class Group : public TransformNode {
	public:
		Group() { }
		virtual ~Group() { }

		DECLARE_CLASS(Group, TransformNode);
		
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	initialize();

		virtual int32_t				getNumChildren() const;
		virtual Fusion::IObject*	getChild(int32_t i);

	protected:
	private:
	};
}
