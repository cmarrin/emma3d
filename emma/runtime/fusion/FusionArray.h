/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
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
