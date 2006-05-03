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
#include "EmmaEvent.h"
#include "EmmaEventHandler.h"
#include "EmmaMesh.h"
#include "EmmaIRenderable2D.h"

namespace Emma {
	
	#ifdef CDK
	/// SvgInline represents SVG graphics.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// SvgInline {
	///		field	SFString	url			""
	///		field	SFInt32		width		256
	///		field	SFInt32		height		256
	/// }
	/// @endcode
	/// </p>
	/// @param url specifies the svg file to be displayed.  Default value: ""
	/// @param width must be specified to set the width of the SVG surface. 
	/// Default value: 256
	/// @param height must be specified to set the height of the SVG surface. 
	/// Default value: 256
	/// </p>
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// SvgInline represents SVG graphics.
	/// @remarks Base class Mesh
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class SvgInline : public Mesh {
	public:
		SvgInline() : 
			myRenderable2D(NULL), 
			myRenderableMaterial(NULL)
		{ 
		}

		virtual ~SvgInline() 
		{ 
			_cleanup();
		}

		DECLARE_CLASS(SvgInline, Mesh);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value);

		// SvgInline overrides this from mesh and returns true
		// SvgInline has its own material, so do not use the default material ( to use vertex colors )
		virtual				bool	useResourceGroupMaterialName() { return false; }

	private:
		bool				_initialize();
		void				_cleanup();

		IRenderable2D*		myRenderable2D;
		IRenderable*		myRenderableMaterial;
	};
}