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

#include "EmmaOgreInstance.h"

namespace Emma {

	/** OgreInstanceSceneSurface extends  Ogre Instance that correspond to this Emma Instance.
	*/
	class OgreInstanceSceneSurface : public OgreInstance
	{
	public:
		/// Standard constructor
		OgreInstanceSceneSurface(Ogre::Root*, IInstance*, OgreInstance* p, Fusion::IObject*,IRenderableGroup*,Fusion::String&);
		/// Standard destructor
		virtual	~OgreInstanceSceneSurface();

		virtual Fusion::ResultType 			initialize(OgreApplication* app);
		virtual Fusion::ResultType 			finalize();

		// Override this from OgreInstance.  It is very similar, except it
		// works with myRenderTexture instead of myWindow.
		void						createViewport(RenderableOgreCamera *c);

	private:
		Fusion::ResultType			_initializeFieldValues();

		Fusion::IObject*			myObject;
		IRenderableGroup*			myRenderableGroup;
		Fusion::String			myTextureName;

		uint32_t					myWidth;
		uint32_t					myHeight;

		Ogre::RenderTexture*		myRenderTexture;
	};
} // end namespace
