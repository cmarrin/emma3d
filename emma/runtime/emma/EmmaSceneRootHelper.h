/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006 Manyone Foundation http://www.manyone.net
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

struct lua_State;
	
namespace Emma {

	class Fusion::IEngine;
	class Node;
	
	/**
	 * Convenient helper class that helps folks implementing Scene Root nodes
	 */
	class SceneRootHelper {
	public:
		EMMA_EXPORT SceneRootHelper();
		EMMA_EXPORT ~SceneRootHelper();

		/**
		 * Initialize once you have a scene root node and an IScene
		 */
		EMMA_EXPORT Fusion::ResultType initialize(Fusion::IEngine* engine, 
												  Fusion::IObject *sceneRootNode, 
												  IScene *scene);
		EMMA_EXPORT Fusion::ResultType setDefaultViewer();
	private:
			
		// static Lua callbacks for detecting changes to SceneRoot's
		// environment field and that environment's viewpoint field.
		static int processEnvironmentChanged(lua_State* );
		static int processViewpointsChanged(lua_State* );
		
	private:
		Fusion::IEngine *myEngine;
		Fusion::IObject	*mySceneRootNode;
		IScene		    *myScene;
		Fusion::IObject *myCameraObj;
		Fusion::IObject *myViewerObj;
		Fusion::IObject	*myEnv;
		int32_t			myEnvChangedIndex, myVPChangedIndex;
		
		void _connectToEnvironment(Fusion::IObject* envNode);
		void _viewpointsChanged(Fusion::IObject* envNode);
	};

}
