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
#include "EmmaChildNode.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaIParent.h"
#include "EmmaITransform.h"

namespace Emma {

	#ifdef CDK
	/// TransformNode is the abstract class for spatial transformation, from which all transformable nodes are derived.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// TransformNode {
	/// 	field SFVec3f		translation			0 0 0
	/// 	field SFRotation	rotation			0 1 0 0
	/// 	field SFVec3f		scale				1 1 1
	/// 	field SFRotation	scaleOrientation	0 1 0 0
	/// 	field SFVec3f		center				0 0 0
	/// 	field SFBoolean		visible				true
	/// 		// from PickableNode
	/// 	field SFBoolean		pickable			false
	/// 	eventOut SFDouble	clickTime
	/// 	eventOut SFString	pickEvent	// see table below for return values
	/// 
	///		function localToWorld();
	///		function worldToLocal();
	/// }
	/// @endcode
	///
	/// @param translation specifies a translation of the coordinate system.
	/// Default value: 0 0 0
	/// @param rotation specifies a rotation of the coordinate system.
	/// Default value: 0 1 0 0
	/// @param scale specifies a non-uniform scale of the coordinate system.
	/// Default value: 1 1 1
	/// @param scaleOrientation specifies a rotation of the coordinate system
	/// before the scale (in order to specify scale factors in an arbitrary orientation, e.g. skew).
	/// scaleOrientation is applied only to the scale operation.
	/// Default value: 0 1 0 0
	/// @param center specifies a translation offset from the origin of the
	/// local coordinate system, to establish a new center of  transformation.
	/// Default value: 0 0 0
	/// @param visible specifies if the children of this node will be visible or not
	/// Default value: true
	/// @param pickable specifies if the children of this node will be processed for pick testing or not
	/// Default value: false
	/// @param clickTime returns the eventTime when the pointing device's Left button is pressed
	/// @param pickEvent returns a string enumerating the occurance of a new pick event.
	/// Refer to the following table for a complete enumeration of these events.
	/// <p>
	/// The pickEvent string constants returned include:
	/// <p><table border="0">
	/// <tr><td>"ENTERED"</td><td>Pointing device has moved over this geometry</td></tr>
	/// <tr><td>"EXITED"</td><td>Pointing device has moved off of this geometry</td></tr>
	/// <tr><td>"OVERMOVED"</td><td>Pointing device has moved while over this geometry</td></tr>
	/// <tr><td>"OVERBUTTONDOWNMOVED"</td><td>Pointing device has moved while at least one of its buttons remains held down</td></tr>
	/// <tr><td>"OVERBUTTONDOWN"</td><td>Pointing device Left button has been pressed while over this geometry</td></tr>
	/// <tr><td>"OVERMBUTTONDOWN"</td><td>Pointing device Middle button has been pressed while over this geometry</td></tr>
	/// <tr><td>"OVERRBUTTONDOWN"</td><td>Pointing device Right button has been pressed while over this geometry</td></tr>
	/// <tr><td>"OVERBUTTONUP"</td><td>Pointing device Left button has been released</td></tr>
	/// <tr><td>"OVERMBUTTONUP"</td><td>Pointing device Middle button has been released</td></tr>
	/// <tr><td>"OVERRBUTTONUP"</td><td>Pointing device Right button has been released</td></tr>
	/// </table>
	/// </p>
	/// <p>
	/// <b>Functions:</b><br>
	/// </p>
	/// <p>
	/// <b>localToWorld</b><br>
	/// Converts given local coordinates to world coordinates
	/// </p>
	/// <p>
	/// <b>worldToLocal</b><br>
	/// Converts given world coordinates to local coordinates
	/// </p>
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// TransformNode defines a coordinate system for its children that
	/// is relative to the coordinate systems of its ancestors. The
	/// <tt>translation</tt>, <tt>rotation</tt>, <tt>scale</tt>, <tt>scaleOrientation</tt>
	/// and <tt>center</tt> fields define a geometric 3D transformation
	/// consisting of the following three items:
	/// <ul>
	/// <li> A (possibly) non-uniform scale about an arbitrary point
	/// <li> A rotation about an arbitrary point and axis
	/// <li> A translation
	/// </ul>
	/// For a description of coordinate systems and transformations, see @ref Transformations.
	///
	/// The <tt>scale</tt> field specifies a non-uniform scale of the coordinate system.
	/// Values for <tt>scale</tt> must be greater than zero.
	/// 
	/// Given a 3-dimensional point P and a Transform node, P is transformed into point P'
	/// in its parent's coordinate system by a series of intermediate transformations.
	/// In matrix transformation notation, where T (<tt>translation</tt>), R (<tt>rotation</tt>),
	/// S (<tt>scale</tt>), C (<tt>center</tt>), and SR (<tt>scaleOrientation</tt>) are the
	/// equivalent transformation matrices,
	///
	/// P' = T נC נR נSR נS נ-SR נ-C נP
	///
	/// The following two Transform examples, although different in appearance, are equivalent:
	///
	/// Non-nested Transform node example:
	/// @code
	/// Transform {
	///		translation T
	///		rotation R
	///		scale S
	///		scaleOrientation SR
	///		center C
	///		children [...]
	/// }
	/// @endcode
	/// Equivalent nested Transform nodes:
	/// @code
	/// Transform {
	///		translation T
	///		children Transform {
	///			translation C
	///			children Transform {
	///				rotation R
	///				children Transform {
	///					rotation SR
	///					children Transform {
	///						scale S
	///						children Transform {
	///							rotation -SR
	///							children Transform {
	///								translation -C
	///								children [...]
	/// }}}}}}}
	/// @endcode
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// TransformNode is the abstract class for objects with a spatial transform.
	/// @remarks Base class Node
	/// @author Chris Marrin, Murat Aktihanoglu @date 5/26/2005
	#endif // SDK

	class TransformNode : public ChildNode, public IParent, public ITransform {
	public:
		TransformNode(): 
			myRenderableGroup(NULL), 
			myIsNullTransform(true),
			mybTransformChanged(false)
		{ 
		}
		virtual ~TransformNode() 
		{  
			if (myRenderableGroup)
			{ 
				myRenderableGroup->finalize(); 
				myRenderableGroup=NULL; 
			}
		}

		DECLARE_CLASS(TransformNode, ChildNode);

		// Implementation of IParent
		virtual IRenderableGroup*	get_IRenderableGroup()						{ return _get_IRenderableGroup(); }
		virtual void				setContent(const Fusion::Value& content);
		virtual int32_t				getNumChildren() const;
		virtual Fusion::IObject*	getChild(int32_t i);
		// end Implementation of IParent

		// Implementation of ITransform
		virtual Fusion::Value get_translation() { return _get_translation(); }
		virtual void  set_translation(Fusion::Value v) { setProperty("translation",v); }
		virtual Fusion::Value get_rotation() { Fusion::Value v; getProperty("rotation",v); return v; }
		virtual void  set_rotation(Fusion::Value v){ setProperty("rotation",v); }
		virtual Fusion::Value get_scale()  { Fusion::Value v; getProperty("scale",v); return v; }
		virtual void  set_scale(Fusion::Value v){ setProperty("scale",v); }
		virtual Fusion::Value get_visible() { Fusion::Value v; getProperty("visible",v); return v; }
		virtual void  set_visible(Fusion::Value v){ setProperty("visible",v); }
		virtual Fusion::Value get_pickable() { Fusion::Value v; getProperty("pickable",v); return v; }
		virtual void  set_pickable(Fusion::Value v){ setProperty("pickable",v); }
		// end Implementation of ITransform


		// from Node
		virtual Fusion::ResultType	preInitialize();
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value);
		virtual void				parentTransformChanged(Fusion::IObject* parent);
		// end from Node

		// from IChild
		virtual void				setParent(IParent* parent);
		// end from IChild
		
		//This function walks up the _renderable_ parent chain to the actual scene
		Fusion::IObject *	getSceneRoot();
		
		virtual bool		localToWorld(const Fusion::Vec3f& localPos, Fusion::Vec3f& worldPos);
		virtual bool		worldToLocal(const Fusion::Vec3f& worldPos, Fusion::Vec3f& localPos);

		Fusion::Vec3f		_localToWorld(const Fusion::Vec3f& localPos)
		{ Fusion::Vec3f v; localToWorld(localPos, v); return v; }

		Fusion::Vec3f		_worldToLocal(const Fusion::Vec3f& worldPos)
		{ Fusion::Vec3f v; worldToLocal(worldPos, v); return v; }

		IRenderableGroup*	myRenderableGroup;
		bool				mybTransformChanged;
	protected:
		IRenderableGroup*	_get_IRenderableGroup()		{ return myRenderableGroup; }
		Fusion::Value		_get_translation()			{ Fusion::Value v; getProperty("translation",v); return v; }

	private:
		bool				myIsNullTransform;
	};
}
