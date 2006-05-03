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

#include "EmmaRenderableOgre.h"


namespace Emma {

	/** RenderableOgreMeshInline extends RenderableOgre
		specializes for handling Ogre assets
	*/
	class RenderableOgreMeshInline : public RenderableOgre
	{
	public:
	
		RenderableOgreMeshInline(Fusion::IObject*, RenderableType,IRenderable*);
		virtual ~RenderableOgreMeshInline();

		// These implement IRenderable
		virtual Fusion::ResultType beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType processAssets(RenderManager*);
		virtual void		setMaterialName(const Fusion::String&);
		//End IRenderObject

		// meshinlines would return their top-level material name, if they have one
		// this is used in cloning
		virtual Fusion::String		getOverallMaterialName();

	private:
		// there is no way to get the set material name from ogre, so cache it here
		Fusion::String		mySetMaterialName;
	};

} // end namespace

