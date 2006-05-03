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

#include "plugin.h"
#include "Emma.h"
#include "EmmaAppHttp.h"
#include "EmmaIThread.h"

#include "IAppHttpCallback.h"

using namespace Emma;

AppHttp::AppHttp(void* p): 
myPluginInstance(p),
myReadSize(0),
myURL(NULL),
mySize(0),
mybUrlExists(false),
myDataAvail(NULL),
myDataAck(NULL),
myOpeningURL(NULL),
myCanDestroy(NULL)
{
	myReadBufReadPosition = &myReadBuf[0];

	nsPluginInstance*plugin = (nsPluginInstance*) p;
	assert(plugin != NULL);
	if (plugin != NULL) {
		IInstance* inst = plugin->getEmmaInstance();
		myDataAvail = inst->createGate();
		myDataAvail->close();
		myDataAck = inst->createGate();
		myDataAck->close();
		myOpeningURL = inst->createGate();
		myOpeningURL->close();
		myCanDestroy = inst->createGate();
		myCanDestroy->close();

		myClosingMutex = inst->createMutex();
		//myClosingMutex->unlock();
	}
}

AppHttp::~AppHttp()
{
	// maybe writeCallback is waiting on myDataAck
	myDataAck->open();

	myCanDestroy->wait();
	if ( myDataAvail )
	{
		delete myDataAvail;
		myDataAvail = NULL;
	}
	if ( myDataAck )
	{
		delete myDataAck;
		myDataAck = NULL;
	}
	if ( myOpeningURL )
	{
		delete myOpeningURL;
		myOpeningURL = NULL;
	}
	if ( myCanDestroy )
	{
		delete myCanDestroy;
		myCanDestroy = NULL;
	}
	if ( myClosingMutex )
	{
		delete myClosingMutex;
		myClosingMutex = NULL;
	}
}

void
AppHttp::finalize()
{
}

// 'writeCallback' and 'close' should not work at the same time


int32_t
AppHttp::writeCallback(void* buf, size_t size)
{
	myClosingMutex->lock();

	if ( size > 0 && !myOpeningURL->isOpen() )
	{
		// some data came for this url
		mybUrlExists = true;
		myOpeningURL->open();
	}

	// if myURL is NULL, this apphttp has already been closed
	// but the destructor is waiting for the myCanDestroy gate to open to proceed
	// we got some data but maybe close has been called on this request already
	// check that and return -1 to close this request by Mozilla
	if ( NULL == myURL )
	{
		// this will cause openFailed to get called, which will open the canDestroy gate
		myClosingMutex->unlock();
		return -1;
	}

	if ( 0!=myReadSize )
	{
		// if this is not 0, the void* passed back from Mozilla is garbage
		// do  not self-destruct and just return here
		myClosingMutex->unlock();
		return -1;
	}

	
	assert(0==myReadSize);
	assert(myReadBufReadPosition == &myReadBuf[0]);

	memcpy(myReadBuf,(uint8_t*)buf,size);

	myReadSize = (int32_t) size;

	// On entry, we know the previous data has been read because we
	// do not return until it has. So we can add the data, open the
	// avail gate and wait on the ack gate for it to be read.
	myDataAck->close();

	// tell the emma thread there is more data now in the read buffer
	myDataAvail->open();

	myClosingMutex->unlock();

	// wait until emma consumes all the data
	myDataAck->wait();

	return size;
}

char*
AppHttp::open(const char* filename)
{
	//OutputDebugString(filename);OutputDebugString(" opening\n");

	assert( 0 == myReadSize );
	assert( NULL == myURL );

	Fusion::String url = filename;
	myURL = new char[url.getLength()+1];
	strcpy(myURL, url.getString());

	//Emma::IAppHttpCallback* p = dynamic_cast<Emma::IAppHttpCallback*>(myPluginInstance);
	Emma::IAppHttpCallback* p = (Emma::IAppHttpCallback*)(myPluginInstance);
	p->callGetUrl(myURL, this);
	myDataAck->open();

	// Change this logic to wait until a first response comes in for this request
	// so that we can return true or false accordingly
	
	// the Mozilla thread might already have come and opened this gate on the other thread,
	// do not assert here
	//assert( !myOpeningURL->isOpen() );


	myOpeningURL->wait();

	// when this returns, we know if the url exists or not
	if (mybUrlExists) {
		char* mt = new char[1];
		mt[0] = '\0';
		return mt;
	}

	return NULL;
}

bool
AppHttp::close()
{
	myClosingMutex->lock();
	if (myURL != NULL)
	{
		//OutputDebugString(myURL);OutputDebugString(" closing\n");

		delete [] myURL;
		myURL = NULL;

		// this will tell the emma thread that eof is reached
		myReadSize = -1;
		myDataAvail->open();

		// do we need to do this ?
		myDataAck->open();
	}

	myClosingMutex->unlock();
	return true;
}

// doesn't work for http
double
AppHttp::seek(double n, Fusion::SeekType t)
{
	return -1;
}

// read 'size' bytes from the http stream
// this doesn't return ( blocks ) until 'size' bytes are read or
// eof is reached
int32_t
AppHttp::read(void* buf, uint32_t size)
{
	int32_t totalBytesCopied = 0;
	
	// loop until we get all the data that is requested
	while(size > 0) {

		// wait until mozilla fetched more data
		myDataAvail->wait();
		
		// now mozilla has more data for us

		// check for eof
		if (myReadSize <= 0) {
			return totalBytesCopied;
		}

		int32_t numBytesToRead = ( (int32_t) size > myReadSize ) ? myReadSize : (int32_t) size;
		
		memcpy(((uint8_t*) buf)+totalBytesCopied, myReadBufReadPosition, numBytesToRead);
		
		//TODO don't do this *(((uint8_t*)buf)+tot+n) = 0;

		// decrease available bytes by this amount
		myReadSize -= numBytesToRead;

		// requested size should decrease by this amount
		size -= numBytesToRead;

		// adjust total bytes read so far
		totalBytesCopied += numBytesToRead;
		myReadBufReadPosition+= numBytesToRead;

		assert(myReadSize >= 0);

		if (myReadSize <= 0) {
			// no more data, wait for more
			myReadBufReadPosition = &myReadBuf[0];
			myDataAvail->close();
			myDataAck->open();
		}
	}
	return totalBytesCopied;
}

// writing to a http data stream is not supported yet
// but can be, using NPP_PostURLNotify
int32_t
AppHttp::write(const void* buf, uint32_t size)
{
	return -1;
}

void
AppHttp::openFailed()
{
	// this might have been 'closed' already
	if ( NULL != myURL )
	{
		//OutputDebugString(myURL);OutputDebugString(" open failed!\n");
		assert( !myOpeningURL->isOpen() );
		// open failed
		mybUrlExists = false;
		myOpeningURL->open();
	}
	else
	{
		// now this object can be destroyed becase we are telling mozilla to destroy this stream object
		//OutputDebugString("Open failed on already closed http request!!!\n");
	}
	myCanDestroy->open();
}

void
AppHttp::readCompleted()
{
	if ( myCanDestroy && myDataAvail )
	{
		if ( myURL )
		{
			//OutputDebugString(myURL);OutputDebugString(" read completed\n");
		}
		else
		{
			//OutputDebugString("Read completed on already closed http request!!!\n");
		}

		myReadSize = -1;

		myDataAvail->open();

		myCanDestroy->open();
	}
}