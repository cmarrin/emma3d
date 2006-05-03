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
#include "EmmaIRenderManager.h"
#include "EmmaRenderable.h"
#include "EmmaNode.h"

#include "OgreSimpleRenderable.h"

namespace Emma {

	/** RenderableMesh extends Renderable and implements Ogre::SimpleRenderable
	*/
	class RenderableMesh : public Renderable, public Ogre::SimpleRenderable
	{
	public :
	
		RenderableMesh(Fusion::IObject*, RenderableType,IRenderable*);
		virtual ~RenderableMesh();

		// These implement IObject
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		//End IObject

		virtual void Ogre::MovableObject::_updateRenderQueue(Ogre::RenderQueue* queue)
		{
			if (getNode() != NULL) {
				getNode()->preRender();
			}
			Ogre::SimpleRenderable::_updateRenderQueue(queue);
			if (getNode() != NULL) {
				getNode()->postRender();
			}
		}
		
		// These implement IRenderable
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	processAssets(RenderManager*);
		virtual void*				getMovableObject(){ return myMovableObject; }
		virtual void				setMaterialName(const Fusion::String&);
		virtual void				setToResourceGroupMaterialName();
		//End IRenderable


		/// Implementation of Ogre::SimpleRenderable
		virtual Ogre::Real			getBoundingRadius(void) const;
		virtual Ogre::Real			getSquaredViewDepth(const Ogre::Camera* cam) const;
		const Ogre::Quaternion &	getWorldOrientation(void) const;
		const Ogre::Vector3 &		getWorldPosition(void) const;
		// End of SimpleRenderable

		// From Renderable
		virtual Fusion::String			getOverallMaterialName();

	private:
		void						_initializeVertexIndexData();
		void						_initializeVertexDefinition(Fusion::Value);
		void						_createBuffers();
		void						_initializeBuffers();
		void						_setRenderOperation();
		void						_resizeVertexBuffer(uint32_t n);
		void						_resizeIndexBuffer(uint32_t n);
		void						_recomputeBoundingBox();

		Ogre::HardwareVertexBufferSharedPtr		myOgreMainBuf;
		Ogre::IndexData*						myOgreIndexData;
		Ogre::VertexData*						myOgreVertexData;

		uint32_t								myIndexNum;
		uint32_t								myVertexNum;
		int32_t*								myIndex;
		float*									myVertex;

		uint32_t								myFloatsPerVertex;

		Fusion::String								mySetMaterialName;
	};

} // end namespace