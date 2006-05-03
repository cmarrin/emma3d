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
#include "EmmaSurfaceNode.h"

namespace Emma {

	#ifdef CDK
	/// ImageSurface presents an image file as a pixel surface
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// ImageSurface {
	/// 		// from LoadStatusNode
	/// 	field SFURL url
	/// 	eventOut SFString loadStatus	 // not implemented in V0.1
	/// 	eventOut SFTime loadTime		// not implemented in V0.1
	/// 		// from SurfaceNode
	/// 	field SFInt32 width 0
	/// 	field SFInt32 height 0
	/// 	
	/// 	field SFBoolean mipmap false
	/// }
	/// @endcode
	///
	/// 
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// XXX to come
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// ImageSurface presents an image file as a pixel surface
	/// @remarks Base class SurfaceNode
	/// @author Chris Marrin, Murat Aktihanoglu @date 5/24/2005
	#endif // SDK

	class ImageSurface : public SurfaceNode {
	public:
		ImageSurface() { }
		virtual ~ImageSurface() { }

		DECLARE_CLASS(ImageSurface, SurfaceNode);
		
//		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value);
	};
}