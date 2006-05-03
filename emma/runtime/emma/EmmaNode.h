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
#include "FusionValue.h"
#include "FusionObject.h"
#include "FusionVector.h"
#include "FusionArgs.h"
#include "EmmaMFNode.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Node
//
//  Base node for all Emma nodes. Handles firing events and fields. 
//
//////////////////////////////////////////////////////////////////////////////

namespace Emma {

	#ifdef CDK
	/// Node is the abstract class for node behavior, from which all node types are derived.
	/// It provides a common mechanism for encapsulating functionality which can be readily
	/// composed and delivered as an Emma scene graph.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Node is the abstract class for node behavior, from which all node types are derived.
	/// It provides a common mechanism for encapsulating functionality which can be readily
	/// composed and delivered as an Emma scene graph.
	/// @remarks Base class Object
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK

	class EMMA_CW_EXPORT Node : public Fusion::Object {
		friend class Instance;
	protected:
		EMMA_EXPORT virtual ~Node() { }

	public:
		EMMA_EXPORT Node() : myTop(NULL), myHasEventsProcessed(false), myHasInitialize(false) { }

		DECLARE_CLASS_LINKAGE(EMMA_EXPORT, Node, Object);
		
		EMMA_EXPORT virtual Fusion::ResultType	toString(Fusion::String& s) const;

		// Field registration
		EMMA_EXPORT void registerField(const Fusion::String& name, const Fusion::String& type, 
										const Fusion::Value& val=Fusion::Value(), bool hasFieldFiring=true);

		EMMA_EXPORT virtual int			setIndex(lua_State* l);

		// this is generally the function you want to override to
		// get notified when a field fires. It gets called before the
		// field is set to its new value and before any events fire.
		// Arguments passed are: self,prop,value
		EMMA_EXPORT 		virtual Fusion::ResultType	beginFieldFiring(const char* property, 
																		const Fusion::Value& value)	{ return Fusion::OK; }
		EMMA_EXPORT virtual void		eventsProcessed()						{ }

		EMMA_EXPORT void				setEventsProcessed();
		EMMA_EXPORT void				setInitialize();

		// event handling
		int32_t addEvent(IObject* self, const Fusion::String& prop, const Fusion::Value& val);
		bool	removeEvent(const Fusion::String& prop, int32_t i);

		// this is generally the function you want to override to
		// get notified when a field fires. It gets called after the
		// field is set to its new value
		EMMA_EXPORT virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value)	{ return Fusion::OK; }

		// if a node does not have a correponding Renderable
		// but is used to create the Renderable of the parent,
		// when its fields change, this is called
		// the parent then re-creates its Renderable accordingly
		EMMA_EXPORT virtual Fusion::ResultType		childFieldFired(Node* node, const char* property, const Fusion::Value& value)	{ return Fusion::OK; }

		// This method can be overridden to get notified when the parent's transform changes
		EMMA_EXPORT virtual void		parentTransformChanged(Fusion::IObject* parent) { }

		EMMA_EXPORT virtual void		preRender()			{ }
		EMMA_EXPORT virtual void		postRender()		{ }

		EMMA_EXPORT virtual bool		isNode() const						{ return true; }

		EMMA_EXPORT virtual Fusion::String	getFileBase() const;

		EMMA_EXPORT virtual void		printSelf(uint32_t level);

		typedef bool (*typeSubsceneCallbackFunction)(Node*, Node*);

		/**
		 * Call the given function on all *renderable* children of this node (
		 * that is, on all values in fields that are marked "isRenderable")
		 */
		EMMA_EXPORT void callFunctionOnAllChildren(typeSubsceneCallbackFunction);

	protected:
		EMMA_EXPORT void				clearHasEventsProcessed()		{ myHasEventsProcessed = false; }
		EMMA_EXPORT void				clearHasInitialize()			{ myHasInitialize = false; }

		EMMA_EXPORT virtual void		_callParentTransformChangedOnChildren();

		EMMA_EXPORT void _registerField(const Fusion::String& name, const Fusion::String& type);

	private:
		void	_pushFieldIndicator(Fusion::Args& args, int32_t selfIndex, int32_t propIndex)
		{
			// The property of self is either a field or not.
			// Each node has a property whose key is a lightuserdata
			// which is the pointer to the node. This property is
			// a table containing names of properties in the node
			// as keys and whose value is:
			//
			//	false    - this is not a field
			//  function - this is a field and function
			//             is the conversion function for
			//             this type
			//	table    - this is a field and the table
			//             holds a list of event functions
			//
			// If the node does not have the property table, or
			// if there is not an entry for this property in it
			// we must go to the proto and look for a property
			// named '__field_<prop>'. If it does not exist, this
			// is not a field. If it exists, it is the function
			// that will set this property, doing the appropriate 
			// type cast.
			//
			// return the field table and the field indicator 
			// for this field on the stack.
			//
			// selfIndex and propIndex must be negative indexes
			args.pushfenv(selfIndex);		// t
			args.push((void*) this);		// t,this
			args.pushTable(-2, true);		// t,field table
			if (args.isNil(-1)) {
				// we don't have an event table, create one
				args.pop();					// t
				args.createTable();			// t,field table
				args.push((void*)this);		// t,field table,this
				args.dup(-2);				// t,field table,this,field table
				args.setTable(-4,true);		// t,field table
			}

			args.dup(propIndex-2);			// t,field table,prop
			args.pushTable(-2, true);		// t,field table,field ind

			if (args.isNil(-1)) {
				// we don't know, find out
				args.pop();					// t,field table
				args.dup(propIndex-2);		// t,field table,prop
				if (strcmp(args.getString(-1), "environment")==0) {
					printf("");
				}
				args.push("__field_");		// t,field table,prop,"__field_"
				args.dup(-2);				// t,field table,prop,"__field_",prop
				args.concat(2);				// t,field table,prop,name
				args.pushTable(selfIndex-4);// t,field table,prop,field func

				if (args.isFunction(-1)) {
					// this is a field
					args.dup(-1);			// t,field table,prop,field func,field func
					args.insert(-3);		// t,field table,field func,prop,field func
					args.setTable(-4, true);// t,field table,field func
				}
				else {
					// this is not a field
					args.pop();							// t,field table,prop
					args.push(Fusion::Value(false));	// t,field table,prop,false
					args.setTable(-3,true);				// t,field table
					args.push(Fusion::Value(false));	// t,field table,false
				}
			}

			args.remove(-3);				// field table,field ind
		}

		void*					myTop;
		bool					myHasEventsProcessed;
		bool					myHasInitialize;
	};

} // end namespace Emma
