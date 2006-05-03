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
#include "EmmaIChild.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: ChildNode
	//
	///  Base class for all nodes that can be at the top-level or a child
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// ChildNode is the abstract base class for all node types that can be
	/// composed into a scene graph for rendering traversal.
	#endif //CDK

	#ifdef SDK
	/// ChildNode is the abstract base class for all node types that can be
	/// composed into a scene graph for rendering traversal.
	/// @remarks Base class Node
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK

	class EMMA_CW_EXPORT ChildNode : public Node, public IChild {
	protected:
		EMMA_EXPORT virtual ~ChildNode() { }

	public:
		EMMA_EXPORT ChildNode() { }

		DECLARE_CLASS_LINKAGE(EMMA_EXPORT, ChildNode, Node);

		virtual void setParent(IParent*)	{ }
		
	protected:
		void _setParent(Fusion::IObject*);

	private:
	};

}
