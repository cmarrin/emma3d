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
#include "EmmaExtension.h"

namespace Emma {

#ifndef CYGWIN_BUILD

#if defined( NODE3D_EXPORTS )
#  	define NODE3D_EXPORT _FUSION_EXPORT
#else
#  	define NODE3D_EXPORT _FUSION_IMPORT
#endif

#  	define NODE3D_CW_EXPORT

#else

#if defined( NODE3D_EXPORTS )
#  	define NODE3D_EXPORT _FUSION_EXPORT
#  	define NODE3D_CW_EXPORT
#else
#  	define NODE3D_EXPORT
#  	define NODE3D_CW_EXPORT _FUSION_IMPORT
#endif

#endif


#define M_NODE3D	"node3d"

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Node3D
	//
	//  library of 3D nodes
	//
	//////////////////////////////////////////////////////////////////////////////

	class Node3D : public Node, public Extension {
	public:
		Node3D() { }
		virtual ~Node3D() { }

		DECLARE_CLASS(Node3D, Node);
		
	protected:
	private:
	};
}