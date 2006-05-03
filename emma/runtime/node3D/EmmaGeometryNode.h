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
#include "EmmaChildNode.h"
#include "EmmaIGeometry.h"
#include "EmmaIRenderable.h"
#include "EmmaNode3D.h"

namespace Emma {
	
	#ifdef CDK
	/// GeometryNode is a class for rendering geometry, from which all geometry types are derived.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// GeometryNode {
	///		field	MFString	customParameters	[ ]
	/// }
	/// @endcode
	///
	/// @param customParameters is used to set custom parameters for this GeometryNode, which may be used to 
    ///	drive calculations for this specific Renderable, like GPU program parameters.
	/// Default value: ""
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// GeometryNode is the abstract class for rendering geometry, from which all geometry types are derived.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 5/26/2005
	#endif // SDK

	class GeometryNode : public ChildNode, public IGeometry {
	protected:
		NODE3D_EXPORT virtual ~GeometryNode() 
		{ 
			if (myRenderable)
			{ 
				myRenderable->finalize(); 
				myRenderable=NULL; 
			}
		}

	public:
		NODE3D_EXPORT GeometryNode() : myRenderable(NULL) { }
		DECLARE_CLASS_LINKAGE(NODE3D_EXPORT, GeometryNode, ChildNode);

		// implementing interface IGeometry
		NODE3D_EXPORT virtual void  set_material(Fusion::IObject* obj);
		NODE3D_EXPORT virtual void	setContent(const Fusion::Value& content);
		// end of implementing interface IGeometry

		// Override from ChildNode
		NODE3D_EXPORT virtual void		setParent(IParent* parent);
		// End override from ChildNode

		NODE3D_EXPORT IRenderable*		getIRenderable() { return myRenderable; }

		NODE3D_EXPORT virtual bool		localToWorld(const Fusion::Vec3f& localPos, Fusion::Vec3f& worldPos);
		NODE3D_EXPORT virtual bool		worldToLocal(const Fusion::Vec3f& worldPos, Fusion::Vec3f& localPos);

		// mesh overrides this and returns true
		NODE3D_EXPORT virtual bool		useResourceGroupMaterialName() { return false; }



	protected:
		IRenderable*					myRenderable;
	private:
	};
}