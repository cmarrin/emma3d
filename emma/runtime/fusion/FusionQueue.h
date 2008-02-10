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

#include <vector>

#include "Fusion.h"
#include "FusionVector.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Queue
	//
	/// Template class for a queue of values of any type. 
	/// Constraint on <type> is that it must have a copy constructor
	/// and a default constructor.
	//
	//////////////////////////////////////////////////////////////////////////////

	template <class type> class Queue : Vector<type> {
	public:
		/// Create a new Queue with an optional initial size. The size sets
		/// the maximum number of elements that can be added before the
		/// queue must be resized.
		Queue(uint32_t initialSize = 50) : Vector<type>(initialSize)
		{ myBack = 0; myFront = 0; Queue::setNum(initialSize); }
		
		virtual ~Queue() { }
	    
		/// Add an element to the back of the queue
		void add(const type& v)
		{
			if (isEmpty()) {
				myFront = 0;
				myBack = 0;
			}
			
			if (isFull()) {
				Queue::insert(myBack, v);
				if (myFront != 0) {
					myFront += 1;
				}
			} else {
				(*this)[myBack] = v;
			}
			myBack = (myBack + 1) % Vector<type>::getNum();
		}

		/// Remove the first element from the front of the queue
		void remove()	{ if (!isEmpty()) myFront = (myFront+1) % Vector<type>::getNum(); }

		/// Return true if the queue is empty
		bool isEmpty()	{ return myFront == myBack; }

		/// Get the first element from the front of the queue, without removing it.
		type *get()		{ return isEmpty() ? NULL : &((*this)[myFront]); }
	    
	private:
		bool isFull()					
		{ return (Vector<type>::getNum() == 0 || myFront == ((myBack+1) % Vector<type>::getNum())); }
	    
		uint32_t	myFront, myBack;
	};

}