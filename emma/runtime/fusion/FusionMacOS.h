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
