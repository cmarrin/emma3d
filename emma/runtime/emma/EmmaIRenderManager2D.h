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

namespace Emma {

	class IRenderManager2D
	{
	public :
		/** this sets a global property on the 2D render manager
		*/
		//virtual ResultType setProperty(Value&, Value&)=0;

		/** This creates a renderable object for each Emma object that needs 
			 to be rendered in Ogre.
			This method asks the IObject interface about the properties
			of the Emma object and creates a corresponding Emma Renderable object.
			If this object directly correponds to an Ogre mesh, it loads the mesh.
		*/
		virtual IRenderable2D* createRenderable(IInstance*,Fusion::IObject*,RenderableType, IRenderable*p=NULL)=0;

		/** makes sure only one-thread is using the render manager at any given instant
		*/
		//virtual void	lock()=0;

		/** releases the lock. when 
		*/
		//virtual void	unlock()=0;
	};

} // end namespace
