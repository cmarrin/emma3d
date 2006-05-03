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
	//  Class: Http
	//
	//	Provides an IDataStreamHandler interface to DataStream for Http.
	//	Uses libcurl.
	//
	//////////////////////////////////////////////////////////////////////////////

	class Http : public Fusion::IDataStreamHandler, public Thread {
	public:
		Http();
		virtual ~Http();

		static void finalize();

		// override for Thread
		Fusion::ResultType	execute();

		// overrides for IDataStreamHandler
		virtual char*	open(const char* filename);
		virtual bool	close();
		virtual double	seek(double n=0, Fusion::SeekType t=Fusion::ST_CUR);
		virtual int32_t	read(void* buf, uint32_t size);
		virtual int32_t	write(const void* buf, uint32_t size);

		int32_t		getSize() { return mySize; }
		void		setSize(int32_t v) { mySize=v; }

	protected:
		static size_t	curlWriteFunction(void* buf, size_t size, size_t nmemb, void* data);

		bool	error(int err);

	private:	
		void*		myCurl;
		uint8_t*	myReadBuf;
		int32_t		myReadSize;
		char*		myURL;
		char*		myProxy;
		char*		myErrorBuffer;

		Gate		myDataAvail, myDataAck;
		int32_t		mySize;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: HttpFactory
	//
	//////////////////////////////////////////////////////////////////////////////

	class HttpFactory : public Fusion::IDataStreamHandlerFactory {
	public:
		virtual Fusion::IDataStreamHandler* create()		
		{ 
			return new Http(); 
		}
		virtual void destroy(Fusion::IDataStreamHandler*p)	
		{ 
			Http* temp = dynamic_cast<Http*>(p); 
			assert(temp);
			if (temp != NULL) {
				delete temp; 
			}
		}
	};

}