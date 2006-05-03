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
#include "FusionValue.h"
#include "FusionEngine.h"
#include "FusionObject.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: MFNode
	//
	//  array of nodes
	//
	//////////////////////////////////////////////////////////////////////////////

	#ifdef CDK
	/// MFNode presents a list of zero or more Node object references.
	#endif //CDK

	#ifdef SDK
	/// MFNode presents a list of zero or more Node object references.
	/// @remarks Base class Object
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK

	class MFNode : public Fusion::Object {
	protected:
		EMMA_EXPORT virtual ~MFNode()		{ }

	public:
		EMMA_EXPORT MFNode() : myLength(0){ }

		DECLARE_CLASS_LINKAGE(EMMA_EXPORT, MFNode, Object);

		EMMA_EXPORT virtual Fusion::ResultType	initialize();
		EMMA_EXPORT virtual Fusion::ResultType	toString(Fusion::String& s) const;
		EMMA_EXPORT virtual Fusion::ResultType	getValue(Fusion::Value& s, Fusion::HintType=Fusion::HINT_NONE) const;
		EMMA_EXPORT virtual Fusion::ResultType	setValue(const Fusion::Value& val);

		EMMA_EXPORT virtual void		setNum(uint32_t n);
		EMMA_EXPORT virtual uint32_t	getNum() const		{ return myLength; }

		EMMA_EXPORT virtual bool		set1Value(int32_t i, const Fusion::Value& v);
		EMMA_EXPORT virtual bool		get1Value(int32_t i, Fusion::Value& val) const
		{
			Fusion::Args args(getEngine());
			val.setValue(get1Value(args, i));
			return true;
		}

		EMMA_EXPORT virtual bool		set1Value(int32_t i, Fusion::IObject*);
		EMMA_EXPORT virtual IObject*	get1Value(int32_t i) const;

		EMMA_EXPORT virtual int		getIndex(lua_State* l);
		EMMA_EXPORT virtual int		setIndex(lua_State* l);

	private:
		Object*	get1Value(Fusion::Args& args, int32_t i) const
		{
			args.push(this);					// this
			args.pushfenv(-1);					// this,t
			if (i >= args.getTableSize(-1)) {
				args.pop(2);
				return NULL;
			}

			args.pushProperty(i+1, -1);			// this,t,val
			Object* obj = args.getObject(-1);
			args.pop(3);
			return obj;
		}

		int32_t myLength;
	};

} // end namespace