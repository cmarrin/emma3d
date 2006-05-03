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

	/** RenderableGroup corresponds to an Ogre SceneNode
	*/
	class IRenderableGroup
	{
	public :
		virtual Fusion::ResultType		initialize()=0;
		virtual Fusion::ResultType		finalize()=0;

		/** Create another RenderableGroup as the child of this RenderableGroup
			This creates a RenderableGroup object for each Emma object that can
			contain other Renderable objects.
			For example, an Emma Shape object corresponds to a RenderableGroup
			and an Emma MeshInline corresponds to a Renderable.
		*/
		virtual IRenderableGroup*		createRenderableGroup(IInstance*,Fusion::IObject*)=0;

		/** Attach an Emma or Ogre Renderable to this group
		*/
		virtual Fusion::ResultType		attach(IRenderable*)=0;

		/** Detach an Emma or Ogre Renderable from this group
		*/
		virtual Fusion::ResultType		detach(IRenderable*)=0;

		/** When an Emma object changes, this method should be called
			on the corresponding Emma RenderableGroup object.
		*/
		virtual Fusion::ResultType		beginFieldFiring(const char* property, const Fusion::Value& value)=0;

		/** Make this renderable group to be the child of the passed-in renderable group
		*/
		virtual Fusion::ResultType		reparentRenderableGroup(IRenderableGroup*)=0;

		/** Remove this RG from the children list of the passed-in parent renderable group
		*/
		virtual Fusion::ResultType		removeRenderableGroup(IRenderableGroup*)=0;

		/** This returns the passed local coordinate point in screen coordinates
		*/
		virtual bool					localToWorld(const Fusion::Vec3f& localPos, Fusion::Vec3f& worldPos)=0;

		/** This returns the passed screen coordinate point in local coordinates
		*/
		virtual bool					worldToLocal(const Fusion::Vec3f& worldPos, Fusion::Vec3f& localPos)=0;

		/** Add the given RG as child of this RG
		*/
		virtual bool					addChildRenderableGroup(IRenderableGroup*)=0;
		
		/** Get this RenderableGroup's Parent.  NOTE this is NOT the same as
		 * EmmaNode::getParent()!  The Rendering tree has SINGLE parentage, so
		 * there can be only one parent. 
		 */
		virtual IRenderableGroup*		getParent()=0;

		/** Set this RenderableGroup's Parent.
		 */
		virtual void					setParent(IRenderableGroup*)=0;
		
		/** Get this Group's associated "Object"
		 */
		virtual Fusion::IObject*		getObject()=0;

		/** Is this a "root" group?
		 */
		virtual bool					isRoot()=0;
		
		/** Set this as a "root" group
		 */
		virtual void					setIsRoot(bool flag)=0;
	};

} // end namespace
