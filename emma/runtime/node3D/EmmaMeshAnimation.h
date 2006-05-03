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
#include "EmmaIRenderable.h"

namespace Emma {
	
	#ifdef CDK
	/// MeshAnimation provides a control interface for skeletal animations embedded within a mesh file.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// MeshAnimation {
	/// 	field	SFBoolean	enabled		true
	/// 	field	SFFloat		weight		1
	/// 	field	SFDouble	position	0
	/// 	field	SFDouble	length		0
	/// 	field	SFBoolean	loop		true
	/// 	field	SFString	name		""
	///
	/// 	eventOut	SFString	bindStatus	// not implemented in V0.1
	/// }
	/// @endcode
	///
	/// @param enabled enables or disables the node.  If <tt>TRUE</tt>, the named MeshAnimation
	/// will be included in the set of active animations, otherwise, this animation is ignored.
	/// Default value: true
	/// @param weight specifies the level of contribution this MeshAnimation makes to the composite
	/// animation of the target mesh.
	/// Default value: 1.0
	/// @param position holds the value for the current position relative to the beginning of this 
	/// animation. For example, position = 1 means this animation is 1 second away from the starting position.
	/// Default value: 0.0
	/// @param length can trim an existing animation to a shorter length. For example an animation
	/// can be of length 5.2. If length is specified as 4.0, the last 1.2 seconds of this animation will
	/// be trimmed. A length of 0 sets this field to the actual length of the animation.
	/// Default value: 0
	/// @param loop If the named MeshAnimation has a shorter duration than the <tt>interval</tt> of
	/// the Timer controlling the animation, then <tt>loop</tt> <tt>TRUE</tt> causes this constituent
	/// MeshAnimation to loop within the Timer's longer interval.  If <tt>loop</tt> is <tt>FALSE</tt>,
	/// this constituent MeshAnimation will only playback over the beginning of Timer's interval, and
	/// will make a static contribution to the composite animation of the target mesh over the balance
	/// of that interval.
	/// Default value: true
	/// @param name specifies the name of a target skeletal animation, to be found embedded within the
	/// associated mesh.  If the named animation is found, the MeshAnimation controller is used to
	/// manage that constituent animation's influence on the target mesh.  If the named animation
	/// cannot be found within the associated mesh, the MeshAnimation controller has no effect.
	/// Default value: ""
	/// @param bindStatus provides feedback about the attempt to find the named MeshAnimation within
	/// the associated mesh.
	/// Possible values are "NONE", "REQUESTED", "FAILED", "ABORTED", and "BOUND".
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// MeshAnimation provides a control interface for skeletal animations embedded within a mesh file.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 5/23/2005
	#endif // SDK


	class MeshAnimation : public Node {
	public:
		MeshAnimation() : myRenderable(NULL) { }
		virtual ~MeshAnimation()
		{ 
			if (myRenderable)
			{ 
				myRenderable->finalize(); 
				myRenderable=NULL; 
			}
		}

		DECLARE_CLASS(MeshAnimation, Node);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		IRenderable*		postProcess(IRenderable*);

	protected:
		IRenderable*		myRenderable;		
	private:
	};
}