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

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Vector
	//
	//////////////////////////////////////////////////////////////////////////////

	template <class type> class Vector : public std::vector<type> {
	public:
		Vector(uint32_t initialSize = 0)
		{ Vector::reserve(initialSize); }

		Vector(const Vector<type>& t)	{ *this = t; }

		~Vector() { }

		uint32_t getNum() const						{ return (uint32_t)Vector::size(); }
		void    setNum(uint32_t n)					{ Vector::resize(n); }
		type&	append()
		{
			size_t i = std::vector<type>::size();
			std::vector<type>::resize( i + 1 );
			return std::vector<type>::operator [](i);
		}
		type&	append(const type& v)
		{
			int32_t i = (int32_t)std::vector<type>::size();
			std::vector<type>::insert(Vector::end(), v);
			return std::vector<type>::operator [](i);
		}

		// This is really 'make sure index i is allocated
		// There is no vector::insert(i)
		void    insert(uint32_t i)
		{
			std::vector<type>::insert(Vector::begin()+i, type());
		}
		void    insert(uint32_t i, const type& v)
		{
			std::vector<type>::insert(Vector::begin()+i, v);
		}
		void	clear()
		{
			std::vector<type>::clear();
		}
		void    removeIndex(uint32_t i, uint32_t n=1)
		{
			std::vector<type>::erase(Vector::begin()+i, Vector::begin()+i+n);
		}
		void	removeItem(type& v)
		{
			int32_t i = find(v);
			if (i >= 0)
				removeIndex(i);
		}

		void    insert(uint32_t i, const Vector<type>& v)
		{
			for (uint32_t n = getNum(); n > 0; ++i, --n)
				insert(i, v[i]);
		}

		Vector<type>& operator =(const Vector<type>& t)
		{
			std::vector<type>::operator =(t);
			return *this;
		}

		// Return a value with the given index
		type&   operator [](uint32_t i)
		{
			return std::vector<type>::operator [](i);
		}

		const type&	operator [](uint32_t i) const
		{
			return std::vector<type>::operator [](i);
		}

		// functions to perform Javascript-like array ops
		int32_t find(const type& val) const
		{
			for (uint32_t i = 0; i < getNum(); ++i) {
				if ((*this)[i] == val)
					return (int32_t) i;
			}
			return -1;
		}

	};

}
