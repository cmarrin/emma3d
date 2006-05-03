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

#ifndef MACOS
#error "Wrong include directives for this platform !!!"
#endif

namespace Emma {

#if defined( EMMA_SELF_BUILD )
#  	define EMMA_EXPORT __declspec( dllexport )
#else
#  	define EMMA_EXPORT __declspec( dllimport )
#endif

#define EMMADIRECT_EXPORT __declspec( dllexport )

#define ThreadStorage __thread
// define a value that no thread can have on this platform
#define NO_THREAD 0

/*
 * Declare basic integer types
 */
typedef unsigned __int64	uint64_t;
typedef __int64				int64_t;
typedef unsigned long		uint32_t;
typedef long				int32_t;
typedef unsigned short		uint16_t;
typedef short				int16_t;
typedef unsigned char		uint8_t;
typedef char				int8_t;

#define INT64(i) i##i64
#define UINT64(i) i##Ui64

#define IS_NAN(n)   ((int64_t) (n) == (int64_t) (M_NAN))
#define IS_INF(n)   ((int64_t) (n) == (int64_t) (M_INF) || \
					 (int64_t) (n) == (int64_t) (M_MINUS_INF))
} // end namespace
