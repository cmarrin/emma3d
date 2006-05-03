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

	class IRenderable
	{
	public :
		virtual Fusion::ResultType		initialize()=0;
		virtual Fusion::ResultType		finalize()=0;

		/** When an Emma object changes, this method should be called
			on the corresponding Emma Renderable object.
		*/
		virtual Fusion::ResultType		beginFieldFiring(const char* property, const Fusion::Value& value)=0;

		/** When an Emma object changes, this method should be called
			on the corresponding Emma Renderable object.
		*/
		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value)=0;

		/** called after creation to create the internal ogre structure for this renderable
		*/
		virtual Fusion::ResultType		processAssets(RenderManager*)=0;

		/** get the ogre object pointer of this object
		*/
		virtual void*					getMovableObject()=0;

		/** set the ogre object pointer of this object 
		*/
		virtual void					setMovableObject(void*)=0;

		/** material renderables return their name
		*/
		virtual Fusion::String		getMaterialName()=0;

		/** set the material name for an ogre mesh
		*/
		virtual void				setMaterialName(const Fusion::String&)=0;

		/** set the active resource group to the resource group name of this renderable
		*/
		virtual void				setToResourceGroupMaterialName()=0;

		/** mesh material names can be overridden using this 
		*/
		virtual Fusion::String	getOverallMaterialName()=0;
		
		/** gets the pointer to the material texture buffer to draw into
		*/
		virtual uint8_t*			lockBuffer()=0;

		/** unlocks the material texture buffer
		*/
		virtual void				unlockBuffer()=0;

		/** this is called to release the resources created by this Renderable
		*/
		virtual void				cleanup()=0;

		/// set the parent to which this renderable is attached.
		virtual void				setParent(IRenderableGroup* g)=0;

		/// Return the IRenderableGroup to which this renderable is attached
		virtual IRenderableGroup*	getParent()=0;
	};

} // end namespace
