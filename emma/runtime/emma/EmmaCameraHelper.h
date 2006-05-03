/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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
#include "EmmaICamera.h"
	
namespace Emma {

	/**
	 * Convenient helper class that helps folks implementing ICamera to
	 * implement setViewpoint, bindToViewpoint, and getBoundViewpoint
	 */
	class CameraHelper {
	public:
		CameraHelper() : boundVP(NULL) {}
		~CameraHelper() {}
		// Returns OK iff it an effect, 
		EMMA_EXPORT Fusion::ResultType setViewpointHelper( ICamera *cam, const Fusion::IObject *vp );
		// Returns OK iff setViewpointHelper had an effect, 
		EMMA_EXPORT Fusion::ResultType bindToViewpointHelper( ICamera *cam, Fusion::IObject *vp );
		EMMA_EXPORT Fusion::IObject *getBoundViewpointHelper() { return boundVP; }
	private:
		Fusion::IObject*	boundVP;
	};

}
