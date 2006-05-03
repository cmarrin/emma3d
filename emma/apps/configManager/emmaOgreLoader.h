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

#include "stdafx.h"

#include "Ogre.h"
#include "OgreConfigFile.h"
#include "OgreEventListeners.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"

#include "Emma.h"
#include "Fusion.h"
#include "FusionString.h"


namespace Emma {

	/** Base class which manages the standard startup of an Ogre application.
	*/
	class OgreLoader
	{
	public:
		/// Standard constructor
		OgreLoader(LPWSTR,LPWSTR);
		/// Standard destructor
		virtual ~OgreLoader();

		int							pickBestRenderer();
		void						log(char*b);

	private:
		void						_logCapabilities(const Ogre::RenderSystemCapabilities*);
		int							_saveRendererInLocalLua(char*);

		Fusion::ResultType			_initialize();
		Fusion::ResultType			_finalize();

		Ogre::Root *				myRoot;
		RendererType				myRendererType;
		Fusion::UString				myLogFileName;
		Fusion::UString				myOutputPath;
		FILE*						myFP;

		uint32_t					myOSMajorVersion;
		uint32_t					myOSMinorVersion;
		uint32_t					myDirectXVersion;
	};

} // end namespace