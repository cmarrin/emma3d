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

/** This is the minimum file to use Emma
	This file should be included by all files that will use 
	or implement Emma's interfaces
*/

#include "Fusion.h"

namespace Emma {
	// Define Emma version
    #define EMMA_VERSION_MAJOR 0
    #define EMMA_VERSION_MINOR 6
    #define EMMA_VERSION_NAME "MaruRoku"
} // end namespace

#ifndef CYGWIN_BUILD

#if defined( EMMA_SELF_BUILD )
#  	define EMMA_EXPORT _FUSION_EXPORT
#else
#  	define EMMA_EXPORT _FUSION_IMPORT
#endif

#  	define EMMA_CW_EXPORT

#else

#if defined( EMMA_SELF_BUILD )
#  	define EMMA_EXPORT _FUSION_EXPORT
#  	define EMMA_CW_EXPORT
#else
#  	define EMMA_EXPORT
#  	define EMMA_CW_EXPORT _FUSION_IMPORT
#endif


#endif


#define EMMADIRECT_EXPORT _FUSION_EXPORT

// Emma enumeration values
namespace Emma {
	#define M_ENGINE		"engine"
	#define M_BASE			"base  "
	#define M_RENDERMANAGER	"rend3d"


	/** Logging output enumeration
	*/
	enum LogOutputType {LOG_NONE=0, 
						LOG_SCREEN=1, 
						LOG_FILE=2, 
						LOG_NETWORK=4, 
						LOG_STDERR=8 };

	/** Hook indentifier for the register callback function
	*/
	enum HookType {	NOHOOK,
					SCENELOADED,		// after root.scene is set
					PREUPDATE,			// before scene event processing starts
					POSTUPDATE,			// after scene event processing ends
					PRERENDER,			// before scene render is called
					POSTRENDER,			// after scene render is called
					PRESCRIPTRUN,		// before a script is run
					POSTSCRIPTRUN,		// after a script is run
					PRENODEINITIALIZE,	// before a node is initialized, this uses the last parameter
					POSTNODEINITIALIZE,	// after a node is initialized, this uses the last parameter
					PRENODEUPDATE,		// before a node is updated with a new value, this uses the last parameter
					POSTNODEUPDATE,		// after a node is updated with a new value, this uses the last parameter
					CAMERABOUND,		// after the camera ( active viewpoint) is initially bound
					CAMERAMOVED,		// after the camera ( active viewpoint) moves to a new position
					ASSETDROPPED,		// after an asset is dropped into the Emma window
					LASTHOOK
	};

	enum RenderableType { EMMA_MESH_ASSET, 
						EMMA_MATERIAL_ASSET,
						EMMA_MATERIALBUFFER_ASSET,
						EMMA_TEXTURE_ASSET,
						EMMA_SCENESURFACE_ASSET,
						EMMA_IMAGESURFACE_ASSET,
						OGRE_MESHINLINE_ASSET, 
						OGRE_MESHANIMATION_ASSET, 
						OGRE_MESHBONE_ASSET, 
						OGRE_PARTICLEINLINE_ASSET,
						OGRE_DIRECTIONALLIGHT_ASSET,
						OGRE_POINTLIGHT_ASSET,
						OGRE_SPOTLIGHT_ASSET,
						OGRE_MATERIALINLINE_ASSET, 
						OGRE_BACKGROUNDINLINE_ASSET,
						EMMA_CAMERA_ASSET,
						EMMA_TEXT2D_ASSET,
						EMMA_SVGINLINE_ASSET,
	};
	enum RendererType { EMMA_DIRECT3D9,
						EMMA_DIRECT3D7,
						EMMA_OPENGL,
						EMMA_NULL };

} // end namespace

namespace Emma {

	// forward class declarations
	// this reduces cross-dependencies a lot
	class IBaseApp;
	class IInstance;
	class IRenderManager;
	class ICamera;
	class IRenderable;
	class IRenderManager2D;
	class IRenderable2D;
	class IRenderableGroup;
	class IWindow;
	class IMutex;
	class IGate;
	class IScene;
	class IParent;
	class IChild;
	class IGeometry;
	class IMaterial;
	class ITransform;

	class BaseApp;
	class Event;
	class EventHandler;
	class RenderManager;
	class Node;
	class ProtoNode;
	class Matrix;
	class Matrix2D;
	class RawNode;
	class RawProto;
	class RawFunction;
	class ErrorLogHandler;
	class Box3f;

} // end namespace
