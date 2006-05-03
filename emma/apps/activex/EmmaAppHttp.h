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

#include "Emma.h"
#include "FusionIDataStreamHandler.h"
#include "EmmaThread.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: AppHttp
	//
	//	Provides an IDataStreamHandler interface to DataStream for Http.
	//	Uses mozilla http API to fetch assets
	//
	//////////////////////////////////////////////////////////////////////////////

	class AppHttp : public Fusion::IDataStreamHandler { //, public Thread {
	public:
		AppHttp(void* p);
		virtual ~AppHttp();

		static void finalize();

		// override for Thread
		//ResultType	execute();

		// overrides for IDataStreamHandler
		virtual char*	open(const char* filename);
		virtual bool	close();
		virtual double	seek(double n=0, Fusion::SeekType t=Fusion::ST_CUR);
		virtual int32_t	read(void* buf, uint32_t size);
		virtual int32_t	write(const void* buf, uint32_t size);

		int32_t		getSize() { return mySize; }
		void		setSize(int32_t v) { mySize=v; }
		
		void		writeCallback(void* buf, size_t size);
		
		enum { READBUFFERSIZE = 8192 };
	private:	

		uint8_t		myReadBuf[READBUFFERSIZE+1];
		uint8_t*	myReadBufReadPosition;
		int32_t		myReadSize;
		char*		myURL;

		Gate		myDataAvail, myDataAck;

		int32_t		mySize;
		void*		myActiveXInstance;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: AppHttpFactory
	//
	//////////////////////////////////////////////////////////////////////////////

	class AppHttpFactory : public Fusion::IDataStreamHandlerFactory {
	public:
		AppHttpFactory() : myActiveXInstance(NULL)
		{
		}

		void setApp(void*v) { myActiveXInstance = v; }

		virtual Fusion::IDataStreamHandler* create()	
		{
			assert(myActiveXInstance);
			return new AppHttp(myActiveXInstance); 
		}
		virtual void destroy(Fusion::IDataStreamHandler*p)
		{
			assert(p);
			delete (AppHttp*)p;
		}
	private:
		void*	myActiveXInstance;
	};

}