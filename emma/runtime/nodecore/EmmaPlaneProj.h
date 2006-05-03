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
#include "FusionObject.h"
#include "EmmaPlaneProjector.h"

namespace Emma {

	#ifdef CDK
	/// The PlaneProj node is an object that projects a point in
	/// screen coordinates into world coordinates, using a set
	/// plane and viewing frustum.
	/// 
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// PlaneProj { }
	/// @endcode
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// 
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// The PlaneProj node is an object that projects a point in
	/// screen coordinates into world coordinates, using a set
	/// plane and viewing frustum.
	/// @remarks Base class Object
	/// @author Chris Marrin @date 12/21/2005
	#endif // SDK

	class PlaneProj : public Fusion::Object 
	{
	protected:
		virtual ~PlaneProj()	{ }

	public:
		PlaneProj()				{ }

		DECLARE_CLASS(PlaneProj, Object);
		
		//
		// Functions exposed through Lua
		//
		
		/**
		 * project the screen space point into world coordinates
		 */
		Fusion::Vec3f project( const Fusion::Vec2f& v)
		{
			return myPlaneProjector.project(v);
		}

	protected:
	private:
		PlaneProjector	myPlaneProjector;
	};
}
