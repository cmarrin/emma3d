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

/** This is the minimum file to use Fusion
	This file should be included by all files that will use 
	or implement Fusion's interfaces
*/

namespace Fusion {
	// Define Fusion version
    #define FUSION_VERSION_MAJOR 0
    #define FUSION_VERSION_MINOR 6
    #define FUSION_VERSION_NAME "MaruRoku"
} // end namespace

/// These include files define the platform-specific symbols and include files
#if defined(_WIN32) || defined (WIN32)
#include "FusionWin32.h"
#elif defined(LINUX)
#include "FusionLinux.h"
#elif defined(MACOS)
#include "FusionMacos.h"
#else
#error "Error : Platform not specified"
#endif

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// bit flags for file access control
#define ACL_ALLOW	0x01				// if set then this entry asks to allow the specified type of access
#define ACL_READ	0x02				// Allow read access
#define ACL_WRITE	0x04				// Allow write access
#define ACL_EXEC	0x08				// Allow file execution
#define ACL_RENAME	0x10				// Allow rename in this directory (both old and new names must allow rename)
#define ACL_REMOVE	0x20				// Allow removal
#define ACL_DIR		0x40				// Allow directory reading

namespace Fusion {
	/// Define some symbols
	#ifndef NULL
	#define NULL		0
	#endif
	#define FUSION_PI            3.14159265358979323846
	// this is a number that can be used to represent a large number of seconds
	// It can be stored in a double to a precision exceeding 0.25 us. It represents
	// over 31 years of time in seconds and up to 4 of these values can be added
	// together and the precision remains greater than 1 us.
	#define FUSION_LONG_TIME	((double) 1000000000)
	// End Define some symbols

	/** Result enumeration - used by methods to return information.
	/** Codes from 1-1000 match their Unix counterpart errno codes.
	/** Codes starting at 1001 are custom error codes for Fusion.
	*/
	enum ResultType {	OK=0, 
						FAILED=1001,			// This MUST be the lowest custom error code
						BADPOINTER=1002, 
						BADARGUMENT=1003, 
						NOTPROCESSED=1004, 
						NOTFOUND=1005, 
						NOTENOUGHDATA=1006, 
						FINISHED=1007, 
						NOT_IMPLEMENTED_YET=1008,
						NOT_IMPLEMENTED=1009,
						NO_CHANGE=1010,

						// these are device related error codes returned by DataStream
						BADDEV=1011,				// device string syntax is invalid
						DEVNOTSUP=1012,				// mimetype for device not in list
						PROTNOTSUP=1013,			// protocol not in list
						BADFILENAME=1014,			// invalid filename
						MUSTBEWRITESTRING=1015,		// tried to reopen a file that was not a write string

						// these are standard errno error codes. They have the same error
						// codes as in errno.h for simplicity. Therefore all the Fusion
						// errors start above this.
						PERM           = 1,
						NOENT          = 2,
						SRCH           = 3,
						INTR           = 4,
						IO             = 5,
						NXIO           = 6,
						TOOBIG         = 7,
						NOEXEC         = 8,
						BADF           = 9,
						CHILD          = 10,
						AGAIN          = 11,
						NOMEM          = 12,
						ACCES          = 13,
						FAULT          = 14,
						BUSY           = 16,
						EXIST          = 17,
						XDEV           = 18,
						_NODEV         = 19,
						NOTDIR         = 20,
						ISDIR          = 21,
						INVAL          = 22,
						NFILE          = 23,
						MFILE          = 24,
						NOTTY          = 25,
						FBIG           = 27,
						NOSPC          = 28,
						SPIPE          = 29,
						ROFS           = 30,
						MLINK          = 31,
						PIPE           = 32,
						DOM            = 33,
						RANGE          = 34,
						DEADLK         = 36,
						NAMETOOLONG    = 38,
						NOLCK          = 39,
						NOSYS          = 40,
						NOTEMPTY       = 41,
						ILSEQ          = 42
					};

	/** Level of a log message enumeration
	*/
	enum LogLevelType { L_OFF=0, 
						L_ERROR, 
						L_WARNING, 
						L_INFO, 
						L_DEBUG, 
						L_REPORT };

	/** Hints for getValue
	*/
	enum HintType { HINT_STRING, 
					HINT_NUMBER, 
					HINT_BOOLEAN, 
					HINT_VEC2F,
					HINT_VEC3F,
					HINT_VEC4F,
					HINT_ROTATION,
					HINT_COLOR3F,
					HINT_COLOR4F,
					HINT_MATRIX,
					HINT_NONE };

	enum SeekType { ST_SET, ST_END, ST_CUR };

	// forward class declarations
	// this reduces cross-dependencies a lot
	class IObject;
	class IEngine;
	class ILogger;
	class UString;
	class String;
	class Value;
	class Id;
	class Args;
	class DataStream;
	class Loader;
	class Object;
	class Engine;
	class IDataStreamHandlerFactory;
	class Rotation;
	class Vec2f;
	class Vec3f;
	class Vec4f;
	class Color3f;
	class Color4f;

} // end namespace
