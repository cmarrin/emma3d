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

	/** Renderable corresponds to an Ogre MovableObject/Entity
	*/
	class IRenderable2D
	{
	public :
		virtual Fusion::ResultType		initialize()=0;
		virtual Fusion::ResultType		finalize()=0;

		/** When an Emma object changes, this method should be called
			on the corresponding Emma Renderable object.
		*/
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value)=0;

		/** called after creation to create the internal ogre structure for this renderable
		*/
		virtual Fusion::ResultType	processAssets(IRenderManager2D*)=0;

		/** the 2d render manager draws into buffers that are textures in the 3d render manager
			hence we need an update method on renderable2d objects
		*/
		virtual Fusion::ResultType  update(uint8_t* buffer)=0;

		/** used to get the set width of a text string for a given text2d object
		*/
		virtual double		getSetWidth(const Fusion::String&s)=0;

		/** used to get the vertical alignment offset of the text2d object
		*/
		virtual double		getVerticalAlignmentOffset()=0;

		/** this is called to release the resources created by this Renderable
		*/
		virtual void		cleanup()=0;
	};

} // end namespace
