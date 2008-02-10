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

#include <errno.h>
#include "Fusion.h"
#include "FusionString.h"
#include "FusionOrderedArray.h"

#define STRING_WRITE_SIZE 1024

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: DataStream
	//
	//  Common DataStream class
	//
	//////////////////////////////////////////////////////////////////////////////

	class IDataStreamHandler;
	class IDataStreamHandlerFactory;

	class DataStream {
	public:
		FUSION_EXPORT DataStream() :
			myFile( NULL),
			myErrorCode(OK),
			myBuffer(NULL),
			myHandler(NULL),
			myHandlerFactory(NULL),
			myIsHandlerAllocated(false),
			myIsDevice(false),
			myBufferSize(0),
			myBufferAlloc(0),
			myBufferPtr(NULL),
			myLookahead(-1)
		{
		}
		virtual FUSION_EXPORT ~DataStream()
		{ 
			close(); 
		}

		FUSION_EXPORT bool	open(const String& fileName, const String& mode)
		{ return open(fileName, mode.getString()); }

		FUSION_EXPORT bool		open(const String& fileName, const char* mode = "rb");
		FUSION_EXPORT bool		openString(const String& s)			{ return openBuffer((const uint8_t*) s.getString(), s.length()); }
		FUSION_EXPORT bool		openBuffer(const uint8_t* buf, size_t size);
		FUSION_EXPORT bool		openString();
		FUSION_EXPORT void		close();

		FUSION_EXPORT double	seek(double n=0, SeekType t=ST_CUR);

		FUSION_EXPORT void		flush();

		FUSION_EXPORT int32_t	getchar()
		{
			uint8_t c;
			int32_t size = read(&c, 1);
			if (size == 0) {
				return EOF;
			}
			if (size < 0) {
				return -1;
			}

			return (int32_t) c;
		}

		FUSION_EXPORT void		ungetchar(int32_t c)
		{
			assert(myLookahead == -1);
			myLookahead = c;
		}

		FUSION_EXPORT bool		read(double& v);
		FUSION_EXPORT int32_t	read(void* buf, uint32_t size);
		FUSION_EXPORT bool		readline(String& s, int32_t n);
		FUSION_EXPORT int32_t	write(const void* buf, uint32_t size);
		FUSION_EXPORT int32_t	write(const char* buf)			{ return (int32_t)write((void*) buf, (uint32_t)strlen(buf)); }
		FUSION_EXPORT int32_t	write(double d);
		FUSION_EXPORT int32_t	write(int32_t i);
		FUSION_EXPORT bool		setvbuf(char* buf, int mode, size_t size)
		{
			if (myFile != NULL) {
				return ::setvbuf(myFile, buf, mode, size) == 0;
			}
			return false;
		}

		FUSION_EXPORT ResultType		getErrorCode()						{ return myErrorCode; }
		FUSION_EXPORT static String		getErrorString(ResultType code);

		FUSION_EXPORT const String&		getExtension() const				{ return myExt; }
		FUSION_EXPORT const String&		getMimeType() const					{ return myMimeType; }
		FUSION_EXPORT void				setMimeType(const String& mimetype)	{ myMimeType = mimetype; }
		FUSION_EXPORT const String&		getDeviceString() const				{ return myDeviceString; }
		FUSION_EXPORT bool				isDevice() const					{ return myIsDevice; }
		FUSION_EXPORT const String&		getProtocol() const					{ return myProtocol; }
		FUSION_EXPORT bool				isOpen() const
		{
			return myFile || myBuffer || myHandler;
		}

		FUSION_EXPORT void				setFileBase(const String& f)		{ myFileBase = f; }
		FUSION_EXPORT const String&		getFileName() const					{ return myFileName; }
		FUSION_EXPORT const String&		getFileBase() const					{ return myFileBase; }
		FUSION_EXPORT const String&		getOpenMode() const					{ return myOpenMode; }
		FUSION_EXPORT String			getResolvedFileName() const
		{ return myFileName.resolveFileName(myFileBase); }

		FUSION_EXPORT static void addProtocolHandler(const String& protocol, IDataStreamHandlerFactory* h);
		FUSION_EXPORT static void removeProtocolHandler(const String& protocol);
		FUSION_EXPORT static void addDeviceHandler(const String& protocol, IDataStreamHandlerFactory* h);
		FUSION_EXPORT static void removeDeviceHandler(const String& protocol);
		
		FUSION_EXPORT const uint8_t*	getBuffer()			{ return myBuffer; }

	protected:

	private:
		FILE*		myFile;
		ResultType	myErrorCode;
		String		myExt;
		String		myMimeType;
		String		myDeviceString;
		bool		myIsDevice;
		String		myProtocol;

		String		myFileBase;
		String		myFileName;
		String		myOpenMode;

		uint8_t*	myBuffer;
		uint8_t*	myBufferPtr;
		uint32_t	myBufferSize, myBufferAlloc;
		int32_t		myLookahead;

		IDataStreamHandler*			myHandler;
		IDataStreamHandlerFactory*	myHandlerFactory;
		bool						myIsHandlerAllocated;

		static OrderedArray<String, IDataStreamHandlerFactory*> mygProtocolHandlers;
		static OrderedArray<String, IDataStreamHandlerFactory*> mygDeviceHandlers;
	};

}

