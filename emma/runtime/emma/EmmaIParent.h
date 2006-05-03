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

#define IPARENT "{ get_IRenderableGroup='', setContent='value' }"

namespace Emma {

	class IRenderableGroup;

	/** interface implemented by any node that can be a parent of other nodes
	*/
	class IParent 
	{
	public :
		/** Interface implemented by any Emma node that can be a parent of other nodes
		* returns the pointer to the corresponding renderable group for this parent
		* the renderable group holds a pointer to the corresponding ogre scene node
		*/
		virtual IRenderableGroup*	get_IRenderableGroup()=0;
		virtual void				setContent(const Fusion::Value& content)=0;
		virtual int32_t				getNumChildren() const=0;
		virtual Fusion::IObject*	getChild(int32_t i)=0;
	};

} // end namespace

