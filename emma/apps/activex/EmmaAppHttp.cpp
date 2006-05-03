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

#include "EmmaAppHttp.h"
#include "FusionDataStream.h"
//#include "EmmaActiveXControl.h"

using namespace Emma;

AppHttp::AppHttp(void* p): 
myActiveXInstance(p),
myReadSize(0),
myURL(NULL),
mySize(0)
{
	myReadBufReadPosition = &myReadBuf[0];
}

AppHttp::~AppHttp()
{
	close();
}

void
AppHttp::finalize()
{
}

void
AppHttp::writeCallback(void* buf, size_t size)
{
	// On entry, we know the previous data has been read because we
	// do not return until it has. So we can add the data, open the
	// avail gate and wait on the ack gate for it to be read.
	myDataAck.close();
	
	assert(0==myReadSize);
	assert(myReadBufReadPosition == &myReadBuf[0]);

	memcpy(myReadBuf,(uint8_t*)buf,size);

	myReadSize = (int32_t) size;

	// tell the emma thread there is more data now in the read buffer
	myDataAvail.open();

	// wait until emma consumes all the data
	myDataAck.wait();
}

char*
AppHttp::open(const char* filename)
{
	Fusion::String url = filename;
	myURL = new char[url.getLength()+1];
	strcpy(myURL, url.getString());

	myDataAvail.close();
	myDataAck.close();

	//CEmmaActiveXControl* p = (CEmmaActiveXControl*)myActiveXInstance;
	//assert(p);
	//p->openStream(myURL,this);

	myDataAck.open();

	char* mt = new char[1];
	mt[0] = '\0';
	return mt;
}

bool
AppHttp::close()
{
	if (myURL != NULL)
	{
		{
			//nsPluginInstance* p = (nsPluginInstance*)myPluginInstance;
			//p->getEmmaInstance()->log(Emma::L_ERROR,"plugin", "Closing \"%s\"", myURL);
		}

		delete [] myURL;
		myURL = NULL;

		// do we need to do this ?
		myDataAck.open();

		// this will tell the emma thread that eof is reached
		//myReadBuf = NULL;
		myReadSize = -1;
		myDataAvail.open();
	}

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
		myDataAvail.wait();
		
		// now mozilla has more data for us

		// check for eof
		if (myReadSize <= 0) {
			return totalBytesCopied;
		}

		int32_t numBytesToRead = ( (int32_t)size > myReadSize ) ? myReadSize : size;
		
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
			myDataAvail.close();
			myDataAck.open();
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
