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

//#define OGRE_DEBUG_MEMORY_MANAGER 0

#include "OgreLogManager.h"
#include "OgreRoot.h"
#include "OgreConfigFile.h"
#include "OgreEventListeners.h"

#include "EmmaOgreHttp.h"

#include "Emma.h"
#include "EmmaThread.h"
#include "EmmaIWindow.h"

#include "FusionOrderedArray.h"

namespace Emma {

	class OgreInstance;

	/** Class to get log messages from Ogre
	*/
	class OgreLogListener : public Ogre::LogListener
	{
	public:
		OgreLogListener() : myEnabled(true) { }
		virtual ~OgreLogListener() { }
		void		setEnabled(bool v) { myEnabled = v; }

		virtual void write( const Ogre::String& name,
								const Ogre::String& message, 
								Ogre::LogMessageLevel lml = Ogre::LML_NORMAL, 
								bool maskDebug = false );
	private:
		bool	myEnabled;
	};

	/** Base class which manages the standard startup of an Ogre application.
	*/
	class OgreApplication
	{
	public:
		/// Standard constructor
		OgreApplication();
		/// Standard destructor
		virtual ~OgreApplication();

		Fusion::ResultType			initialize();
		Fusion::ResultType			finalize();

		OgreInstance*		createOgreInstance(IInstance*, IWindow*, RenderManager*);
		OgreInstance*		createOgreInstanceSceneSurface(IInstance*, OgreInstance* p, Fusion::IObject*, IRenderableGroup*, Fusion::String&);
		uint32_t			destroyOgreInstance(void*);

		/**
		 * Given an IRenderableGroup, get the corresponding OgreInstance.
		 * Pass in NULL to get the "root" OgreInstance
		 */
		OgreInstance*		getOgreInstance(void*);
		
		Ogre::Root *		getRoot() { return myRoot; }

		RendererType		getRendererType(){ return myRendererType; }

		Mutex*				getMutex() { assert(myMutex); return myMutex; }

	private:
		Fusion::ResultType	_loadPluginsConfigFile();
		Fusion::ResultType	_pickBestRenderer();
		Fusion::ResultType	_pickRenderer();

		Ogre::Root *		myRoot;
		
		// OrderedArray of OgreInstance objects, keyed by IRenderableGroup*
		// It is keyed by RenderManager* since OgreInstance has to be created before the first
		// RenderableGroup.
		Fusion::OrderedArray<void*, OgreInstance*> myOgreInstances;
		
		OgreLogListener		myOgreLogListener;
		RendererType		myRendererType;
		Mutex*				myMutex;

		Ogre::HttpArchiveFactory*	myHttpFactory;
		bool				myInitialized;
	};

} // end namespace
