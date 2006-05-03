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
	
	#ifdef CDK
	/// SurfaceNode is the abstract class for a pixel surface, from which all Surface nodes are derived.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// SurfaceNode {
    ///		field SFInt32 width 0
    ///		field SFInt32 height 0
	/// }
	/// @endcode
	///
	/// @param width specifies ...
	/// Default value: 0
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// SurfaceNode is the abstract class for a pixel surface, from which all Surface nodes are derived.
	/// <p>
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/30/2005
	#endif // SDK
	
	class SurfaceNode : public Node {
	protected:
		SurfaceNode() : myParent(NULL) { }
		virtual ~SurfaceNode() { }
	public:

		DECLARE_CLASS(SurfaceNode, Node);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType  endFieldFiring(const char* property, const Fusion::Value& value);
		virtual void				setParent(Node*);

	protected:
		Node*	myParent;
	private:
	};
}