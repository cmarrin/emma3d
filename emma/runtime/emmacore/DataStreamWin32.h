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

#include <windows.h>
#include "FusionDataStream.h"


class DataStreamWin32 : public Fusion::DataStream
{
	class MyWin32Stream : public IStream
	{
	public:
		MyWin32Stream(DataStreamWin32* ds)	{ myDataStream = ds; }

		virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void ** ppvObject)
		{ 
			if (iid == __uuidof(IUnknown)
				|| iid == __uuidof(IStream)
				|| iid == __uuidof(ISequentialStream))
			{
				*ppvObject = static_cast<IStream*>(this);
				AddRef();
				return S_OK;
			} else
				return E_NOINTERFACE; 
		}

		virtual ULONG STDMETHODCALLTYPE AddRef(void) 
		{ 
			return (ULONG)InterlockedIncrement(&_refcount); 
		}

		virtual ULONG STDMETHODCALLTYPE Release(void) 
		{
			ULONG res = (ULONG) InterlockedDecrement(&_refcount);
			if (res == 0) 
				delete this;
			return res;
		}

		// ISequentialStream Interface
	public:
		virtual HRESULT STDMETHODCALLTYPE Read(void* pv, ULONG cb, ULONG* pcbRead)
		{
			int32_t size = myDataStream->read(pv, (int32_t) cb);
			if (pcbRead != NULL)
				*pcbRead = (ULONG) size;
			return S_OK;
		}

		virtual HRESULT STDMETHODCALLTYPE Write(void const* pv, ULONG cb, ULONG* pcbWritten)
		{
			return E_NOTIMPL;   
		}

		// IStream Interface
	public:
		virtual HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER)
		{ 
			return E_NOTIMPL;   
		}
	    
		virtual HRESULT STDMETHODCALLTYPE CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*,
			ULARGE_INTEGER*) 
		{ 
			return E_NOTIMPL;   
		}
	    
		virtual HRESULT STDMETHODCALLTYPE Commit(DWORD)                                      
		{ 
			return E_NOTIMPL;   
		}
	    
		virtual HRESULT STDMETHODCALLTYPE Revert(void)                                       
		{ 
			return E_NOTIMPL;   
		}
	    
		virtual HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD)              
		{ 
			return E_NOTIMPL;   
		}
	    
		virtual HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD)            
		{ 
			return E_NOTIMPL;   
		}
	    
		virtual HRESULT STDMETHODCALLTYPE Clone(IStream **)                                  
		{ 
			return E_NOTIMPL;   
		}

		virtual HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER liDistanceToMove, DWORD dwOrigin,
			ULARGE_INTEGER* lpNewFilePointer)
		{
			double pos;

			switch(dwOrigin)
			{
			case STREAM_SEEK_SET:
				pos = myDataStream->seek((double) liDistanceToMove.QuadPart, Fusion::ST_SET);
				break;
			case STREAM_SEEK_CUR:
				pos = myDataStream->seek((double) liDistanceToMove.QuadPart, Fusion::ST_CUR);
				break;
			case STREAM_SEEK_END:
				pos = myDataStream->seek((double) liDistanceToMove.QuadPart, Fusion::ST_END);
				break;
			default:   
				return STG_E_INVALIDFUNCTION;
				break;
			}

			return S_OK;
		}

		virtual HRESULT STDMETHODCALLTYPE Stat(STATSTG* pStatstg, DWORD grfStatFlag) 
		{
			return E_NOTIMPL;   
		}

	private:
		DataStreamWin32* myDataStream;
		LONG _refcount;
	};

	public:
		IStream* createIStream()
		{
			return new MyWin32Stream(this);
		}
};

