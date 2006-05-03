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

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: IDataStreamHandler
	//
	//  Interface for writing handlers for unsupported stream types.
	//
	//////////////////////////////////////////////////////////////////////////////

	class IDataStreamHandler {
	public:
		virtual char*	open(const char* filename) = 0;
		virtual bool	close() = 0;
		virtual double	seek(double n=0, SeekType t=ST_CUR) = 0;
		virtual int32_t	read(void* buf, uint32_t size) = 0;
		virtual int32_t	write(const void* buf, uint32_t size) = 0;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: IDataStreamHandlerFactory
	//
	//  Factory interface for returning IDataStreamHandler class instances.
	//
	//////////////////////////////////////////////////////////////////////////////

	class IDataStreamHandlerFactory {
	public:
		virtual IDataStreamHandler* create() = 0;
		virtual void destroy(IDataStreamHandler*) = 0;
	};

}

