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