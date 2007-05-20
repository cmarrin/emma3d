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
	  
	- The names of the contributors may not be used to endorse or promote 
	  products derived from this software without specific prior written 
	  permission.
	  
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
#include "FusionVector.h"

namespace Fusion {

	class String;
	
	/**
	 *  Int32Array
	 */
	class Int32Array {
	public:
		FUSION_EXPORT static void create(Args& args, int32_t nargs);
		FUSION_EXPORT static Value create(const Vector<int32_t>& a);
		FUSION_EXPORT static Value create();

		/**
		 * Default constructor 
		 */
		FUSION_EXPORT Int32Array() { }
	    
		/**
		 * constructor 
		 */
		FUSION_EXPORT Int32Array(const Vector<int32_t>& a) { setValue(a); }
	    
		/**
		 * Copy constructor 
		 */
		FUSION_EXPORT Int32Array(const Int32Array& a) { myArray = a.myArray; }

		/**
		 * Get a pointer to the values
		 */
		FUSION_EXPORT const int32_t *getValue() const { return &(myArray[0]); }
		
		FUSION_EXPORT uint32_t		getNum() const		{ return myArray.getNum(); }
		FUSION_EXPORT void			setNum(uint32_t n)	{ myArray.setNum(n); }

		/**
		 * Set value from another array
		 */
		FUSION_EXPORT void setValue(const Int32Array& a)		{ return setValue(a.myArray); }
	    
		/**
		 * Set value from a vector
		 */
		FUSION_EXPORT void setValue(const Vector<int32_t>& a)	{ return setValue(&(a[0]), a.getNum()); }
	    
		/**
		 * Set value from an array of int32_t
		 */
		FUSION_EXPORT void setValue(const int32_t *a, uint32_t n);
	    
		/**
		 * [] operator to make it look like a normal matrix
		 */
		FUSION_EXPORT int32_t& operator [](int i) { return myArray[i-1]; }
		FUSION_EXPORT const int32_t& operator [](int i) const { return myArray[i-1]; }
	    
		/**
		 * assignment operators
		 */
		FUSION_EXPORT Int32Array &	operator =(const Int32Array &a)			{ setValue(a); return *this; }
		FUSION_EXPORT Int32Array &	operator =(const Vector<int32_t> &a)	{ setValue(a); return *this; }

	private:
		Vector<int32_t>	myArray;
	};

}
