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

#ifndef _WIN32
#error "Wrong include directives for this platform !!!"
#endif

#include <math.h>
#include <cfloat>

// force Emma to compile using an earlier version of Platform SDK header files
// so it can run on win98, winnt, win2k, etc.
#ifndef WINVER
#define  WINVER  0x0400
#endif

// avoid including Windows.h
#ifndef TLS_OUT_OF_INDEXES
extern "C" {
	__declspec(dllimport) unsigned long __stdcall TlsAlloc();
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	__declspec(dllimport) bool __stdcall TlsSetValue(unsigned long dwTlsIndex, void* lpTlsValue);
	__declspec(dllimport) bool __stdcall TlsFree(unsigned long dwTlsIndex);
	__declspec(dllimport) void* __stdcall LocalAlloc(unsigned long, unsigned long);
	__declspec(dllimport) void* __stdcall LocalFree(void*);
}
#define TLS_OUT_OF_INDEXES ((unsigned long)0xFFFFFFFF)
#endif

/*
* Declare basic integer types. These are outside the Fusion namespace
* so they can be used anywhere.
*/
#ifdef CYGWIN_BUILD

#include <stdint.h>

#define INT64(i) i##LL
#define UINT64(i) i##ULL

#else /* CYGWIN_BUILD */

#ifndef FUSION_INT32_DEFINED
typedef unsigned int		uint32_t;
typedef int					int32_t;
#endif
typedef unsigned __int64	uint64_t;
typedef __int64				int64_t;
typedef unsigned short		uint16_t;
typedef short				int16_t;
typedef unsigned char		uint8_t;
typedef char				int8_t;

#define INT64(i) i##i64
#define UINT64(i) i##Ui64

#endif


// define all the import/export stuff

#ifndef CYGWIN_BUILD

#define _FUSION_EXPORT __declspec( dllexport )
#define _FUSION_IMPORT

#if defined( FUSION_SELF_BUILD )
#  	define FUSION_EXPORT _FUSION_EXPORT
#else
#  	define FUSION_EXPORT _FUSION_IMPORT
#endif

#  	define FUSION_CW_EXPORT


#else

// with cygwin, you cannot import a class or function 'definition'

#define _FUSION_EXPORT __attribute__((dllexport))
#define _FUSION_IMPORT __attribute__((dllimport))

#if defined( FUSION_SELF_BUILD )
#  	define FUSION_EXPORT _FUSION_EXPORT
#  	define FUSION_CW_EXPORT
#else
#  	define FUSION_EXPORT
#  	define FUSION_CW_EXPORT _FUSION_IMPORT
#endif


#endif



#define FUSION_DIRECT_EXPORT _FUSION_EXPORT

namespace Fusion {
	// define a value that no thread can have on this platform
	#define NO_THREAD 0

	// define the thread ID type
	typedef unsigned long threadid_t;

	// define some platform dependent math functions
	inline double __get_nan()
	{
		union { uint64_t i; double d; } nan = { UINT64(0x7ff8000000000000) };
		return nan.d;
	}

	inline double __get_inf()
	{
		union { uint64_t i; double d; } inf = { UINT64(0x7ff0000000000000) };
		return inf.d;
	}

	#define M_NAN	    (__get_nan())
	#define M_INF	    (__get_inf())
	#define M_MINUS_INF	(-__get_inf())

	#define IS_INF(n)   ((int64_t) (n) == (int64_t) (M_INF) || \
						(int64_t) (n) == (int64_t) (M_MINUS_INF))

	#define IS_NAN(n)	(::_isnan(n) != 0)

	// these inlines define the mechanism for creating and accessing
	// Thread Local Storage (TLS)
	typedef uint32_t tlskey_t;
	#define TLS_NOKEY	TLS_OUT_OF_INDEXES

	inline tlskey_t	tlsAlloc()							{ return TlsAlloc(); }
	inline bool		tlsFree(tlskey_t k)					{ return TlsFree(k) != 0; }
	inline bool		tlsSetValue(tlskey_t k, void* d)	{ return TlsSetValue(k, d) == 0; }
	inline void*	tlsGetValue(tlskey_t k)				{ return TlsGetValue(k); }

} // end namespace
