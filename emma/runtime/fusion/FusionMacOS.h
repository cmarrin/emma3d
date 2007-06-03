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

#include <math.h>
#include <pthread.h>

#ifndef MACOS
#error "Wrong include directives for this platform !!!"
#endif

#define _strdup strdup

#define INT64(i) i##i64
#define UINT64(i) i##Ui64

#if defined( FUSION_SELF_BUILD )
#  	define FUSION_EXPORT
#else
#  	define FUSION_EXPORT
#endif

#define FUSION_DIRECT_EXPORT

#define FUSION_CW_EXPORT

namespace Fusion {

	#define ThreadStorage __thread
	
	// define a value that no thread can have on this platform
	#define NO_THREAD 0

	// define the thread ID type
	typedef pthread_t threadid_t;

	#define M_NAN	    (nan(NULL))
	#define M_INF	    (__inf())
	#define M_MINUS_INF	(-__inf())

	#define IS_INF(n)   (isinf(n))

	#define IS_NAN(n)	(isnan(n))
					 
	// these inlines define the mechanism for creating and accessing
	// Thread Local Storage (TLS)
	typedef pthread_key_t tlskey_t;
	#define TLS_NOKEY	((pthread_key_t) -1)

	inline tlskey_t	tlsAlloc()							{ tlskey_t key; pthread_key_create(&key, NULL); return key; }
	inline bool		tlsFree(tlskey_t k)					{ return pthread_key_delete(k) == 0; }
	inline bool		tlsSetValue(tlskey_t k, void* d)	{ return pthread_setspecific(k, d) == 0; }
	inline void*	tlsGetValue(tlskey_t k)				{ return pthread_getspecific(k); }
					 
} // end namespace
