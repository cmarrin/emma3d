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

namespace Emma {

	/**
	 * Abstract interface for rendering a "scene".  Loosely speaking, a "scene"
	 * is a projected rendering of an object hierarchy.
	 */
    class IScene
	{
	public :
	    
		/**
		 * Set a property on this scene
		 */
		virtual Fusion::ResultType		setProperty(const Fusion::Id&, const Fusion::Value&) = 0;

		/**
		 * Create (and return) the camera for this scene.
		 */
		virtual ICamera *				createCamera(Fusion::IObject *) = 0;
		
		/**
		 * Get this scene's camera 
		 */
		virtual ICamera *				getCamera() = 0;

		/**
		 * Get the object associated with is scene's camera
		 */
		virtual Fusion::IObject *		getCameraObject() = 0;
	};

} // end namespace
