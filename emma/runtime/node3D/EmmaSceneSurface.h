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
#include "EmmaSurfaceNode.h"
#include "EmmaIParent.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaSceneRootHelper.h"
	
namespace Emma {

	#ifdef CDK
	/// SceneSurface renders its contained scene onto a pixel surface
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// SceneSurface {
    ///    // from SurfaceNode
	/// 	field SFInt32 width 256
	/// 	field SFInt32 height 256
	/// 
	/// 	field SRChildNode scene                       // the scene to be rendered goes in here
	/// }
	/// @endcode
	///
	/// 
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// See @ref SurfaceNode.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// SceneSurface renders its contained scene onto a pixel surface
	/// @remarks Base class SurfaceNode.  This is also considered a "Scene
	/// Root" node.
	/// @author Chris Marrin, Murat Aktihanoglu @date 5/24/2005
	#endif // SDK

	class SceneSurface : public SurfaceNode, public IParent {
	public:
		SceneSurface() : myRenderableGroup(NULL), 
						 myScene(NULL),
						 myIndex(-1), 
						 myInitialized(false)
		{ 
		}
		virtual ~SceneSurface() 
		{ 
			if (myRenderableGroup)
			{ 
				myRenderableGroup->finalize(); 
				myRenderableGroup=NULL; 
			}
		}

		DECLARE_CLASS(SceneSurface, SurfaceNode);
		
		// from Node.h
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	preInitialize();
		// end from Node.h

		// implementation of IParent
		virtual IRenderableGroup*	get_IRenderableGroup() 
		{ 
			return myRenderableGroup; 
		}

		// for now SceneSurface does not handle internal children
		virtual void				setContent(const Fusion::Value& content)	{ }
		virtual int32_t				getNumChildren() const						{ return 1; }
		virtual Fusion::IObject*	getChild(int32_t i)
		{
			Fusion::Value val;
			getProperty("scene", val);
			return val.getObject();
		}

		// end of implementation of IParent

	protected:
		IRenderableGroup*	myRenderableGroup;
		IScene*				myScene;
		
	private:
		int32_t				myIndex;
		Fusion::String	myTextureName;
		// Helper class to implement Scene Root-ness
		SceneRootHelper		mySceneRootHelper;
		bool				myInitialized;
	};
}
