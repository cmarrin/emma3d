/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)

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

#include "Fusion.h"
#include "FusionObject.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Array
	//
	//  ECMAScript Array object.
	//
	//////////////////////////////////////////////////////////////////////////////
	
	#ifdef CDK
	/// Array provides an ECMAScript-compatible Array object.
	#endif //CDK

	#ifdef SDK
	/// Array provides an ECMAScript-compatible Array object.
	/// @remarks Base class <i>none</i>
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK


	class Array : public Object {
	protected:
		Array() : myLength(0) { }
		virtual ~Array() { }

	public:
		DECLARE_CLASS_LINKAGE(FUSION_EXPORT, Array, Object);
		
		FUSION_EXPORT virtual ResultType	initialize(int32_t nargs);
		FUSION_EXPORT virtual ResultType	toString(String& s) const;

		FUSION_EXPORT virtual int		getIndex(lua_State* l);
		FUSION_EXPORT virtual int		setIndex(lua_State* l);

		FUSION_EXPORT virtual ResultType		setValue(const Value& val);

		FUSION_EXPORT virtual uint32_t	getNum() const			{ return myLength; }
		FUSION_EXPORT virtual void		setNum(uint32_t n);

	protected:
	private:
		int32_t				myLength;
	};

}
