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

#include <curl/curl.h>
#include "EmmaHttp.h"
#include "FusionBasic.h"
#include "FusionDataStream.h"

using namespace Emma;
using namespace Fusion;

Http::Http() : 
myReadBuf(NULL),
myReadSize(0),
myURL(NULL),
myProxy(NULL),
mySize(0)
{
	myErrorBuffer = new char[CURL_ERROR_SIZE];
	myCurl = curl_easy_init();
}

Http::~Http()
{
	close();
	delete [] myErrorBuffer;
}

void
Http::finalize()
{
	curl_global_cleanup();
}

ResultType
Http::execute()
{
	CURLcode err = curl_easy_perform(myCurl);

	// CURLE_WRITE_ERROR indicates we've terminated, return without error
	if (err != CURLE_WRITE_ERROR)
		error(err);

	// Finished, send an avail message with -1 size (EOF)
	myReadBuf = NULL;
	myReadSize = -1;
	myDataAvail.open();
	return OK;
}		

size_t
Http::curlWriteFunction(void* buf, size_t size, size_t nmemb, void* data)
{
	Http* self = (Http*) data;
	
	// On entry, we know the previous data has been read because we
	// do not return until it has. So we can add the data, open the
	// avail gate and wait on the ack gate for it to be read.
	self->myDataAck.close();
	
	// see if we need to terminate
	if (self->isTermRequested()) {
		self->myReadBuf = NULL;
		self->myReadSize = -1;
		self->myDataAvail.open();
		return 0;
	}
	
	self->myReadBuf = (uint8_t*) buf;
	self->myReadSize = (int32_t) (size*nmemb);
	self->myDataAvail.open();
	self->myDataAck.wait();

	return size*nmemb;
}

char*
Http::open(const char* filename)
{
	String mimetype;

	if (myCurl == NULL)
		return NULL;
	
	if (myURL != NULL)
		delete myURL;

	if (myProxy != NULL)
		delete myProxy;

	String url = filename;
	myURL = new char[url.getLength()+1];
	strcpy(myURL, url.getString());

	String proxy = Basic::getHTTPProxy(url);
	myProxy = new char[proxy.getLength()+1];
	strcpy(myProxy, proxy.getString());

	if (!error(curl_easy_setopt(myCurl, CURLOPT_URL, myURL)))
		return NULL;

	if ( !error(curl_easy_setopt(myCurl,CURLOPT_SSL_VERIFYPEER,0)))
		return NULL;

	if ( !error(curl_easy_setopt(myCurl,CURLOPT_SSL_VERIFYHOST,1)))
		return NULL;

	if ( !error(curl_easy_setopt(myCurl,CURLOPT_FTP_SSL,CURLFTPSSL_ALL)))
		return NULL;

	if (!error(curl_easy_setopt(myCurl, CURLOPT_ENCODING, "gzip")))
		return NULL;

	if (!error(curl_easy_setopt(myCurl, CURLOPT_PROXY, myProxy)))
		return NULL;

	if (!error(curl_easy_setopt(myCurl, CURLOPT_ERRORBUFFER, myErrorBuffer)))
		return NULL;

	if (!error(curl_easy_setopt(myCurl, CURLOPT_WRITEDATA, this)))
		return NULL;
		
	if (!error(curl_easy_setopt(myCurl, CURLOPT_WRITEFUNCTION, Http::curlWriteFunction)))
		return NULL;
		
	if (!error(curl_easy_setopt(myCurl, CURLOPT_FAILONERROR, 1)))
		return NULL;

	// Follow "Location:" redirect
	if (!error(curl_easy_setopt(myCurl, CURLOPT_FOLLOWLOCATION, 1)))
		return NULL;

	// Get the header first so we can get the mime-type
	if (!error(curl_easy_setopt(myCurl, CURLOPT_NOBODY, 1)))
		return NULL;
	
	CURLcode err = curl_easy_perform(myCurl);

	bool waitForMimeType = false;

	if (err == CURLE_HTTP_RETURNED_ERROR) {
		long code;
		err = curl_easy_getinfo(myCurl, CURLINFO_RESPONSE_CODE, &code);
		if (code != 501) {
			error(CURLE_HTTP_RETURNED_ERROR);
			return NULL;
		}

		waitForMimeType = true;
	}
	else if (!error(err))
		return NULL;
	else {
		// Header is valid, extract the mime-type
		char* mt;
		CURLcode err = curl_easy_getinfo(myCurl, CURLINFO_CONTENT_TYPE, &mt);
		if (err == CURLE_OK && mt != NULL)
			mimetype = mt;
	}

	// Now setup to get the file
	if (!error(curl_easy_setopt(myCurl, CURLOPT_NOBODY, 0)))
		return NULL;
	if (!error(curl_easy_setopt(myCurl, CURLOPT_HTTPGET, 1)))
		return NULL;

	// spawn the thread
	myDataAvail.close();
	myDataAck.close();
	start();

	if (waitForMimeType) {
		// We could not get the mimetype because the header could not
		// be read, most likely because the http server did not support
		// the HEAD command. So wait for the first buffer to come in, 
		// then look for the mimetype.
		myDataAvail.wait();

		char* mt;
		CURLcode err = curl_easy_getinfo(myCurl, CURLINFO_CONTENT_TYPE, &mt);
		if (err == CURLE_OK && mt != NULL)
			mimetype = mt;
	}

	// get the size of the file if we can using
	// CURLINFO_CONTENT_LENGTH_UPLOAD
	// http://curl.haxx.se/mail/lib-2001-03/0003.html
	double size;
	curl_easy_getinfo(myCurl, CURLINFO_CONTENT_LENGTH_UPLOAD, &size);
	mySize = (int32_t) size;
	myDataAck.open();

	if ( mimetype.getLength() > 0 )
	{
		char* mt = new char[mimetype.getLength() + 1];
		strcpy(mt, mimetype.getString());
		return mt;
	}
	return NULL;
}

bool
Http::close()
{
	requestTermination();
	myDataAck.open();
	terminate();
	
	{
		curl_easy_cleanup(myCurl);
		myCurl = NULL;
	}
	
	if (myURL != NULL)
	{
		delete [] myURL;
		myURL = NULL;
	}

	if (myProxy != NULL)
	{
		delete [] myProxy;
		myProxy = NULL;
	}

	return true;
}

double
Http::seek(double n, SeekType t)
{
	return -1;
}

int32_t
Http::read(void* buf, uint32_t size)
{
	if (myCurl == NULL)
		return 0;
	
	int32_t tot = 0;
	
	while(size > 0) {
		myDataAvail.wait();
		
		// check for eof
		if (myReadSize < 0) {
			return tot;
		}

		int32_t n = size;
		if ((int32_t) size > myReadSize)
			n = myReadSize;
		
		memcpy(((uint8_t*) buf)+tot, myReadBuf, n);
		myReadSize -= n;
		myReadBuf += n;
		size -= n;
		tot += n;
		
		assert(myReadSize >= 0);
		if (myReadSize <= 0) {
			// no more data, wait for more
			myDataAvail.close();
			myDataAck.open();
		}
	}

	return tot;
}

int32_t
Http::write(const void* buf, uint32_t size)
{
	return -1;
}

bool
Http::error(int err)
{
	if (err == CURLE_OK)
		return true;

	if (err == CURLE_HTTP_RETURNED_ERROR) {
		long code;
		err = curl_easy_getinfo(myCurl, CURLINFO_RESPONSE_CODE, &code);
		if (code != 404) { // file not found
			String s;
			switch(code) {
			case 400: s = "Bad request";						break;
			case 401: s = "Unauthorized";						break;
			case 402: s = "PaymentRequired";					break;
			case 403: s = "Forbidden";							break;
			case 408: s = "Request Timeout";					break;
			case 500: s = "Internal Error";						break;
			case 501: s = "Not implemented";					break;
			case 502: s = "Service temporarily overloaded";		break;
			case 503: s = "Gateway timeout";					break;
			default:
				s = "Unknown http error code - ";
				s += code;
				break;
			}

			printf("http error: %ls\n", s.getString());
		}
	}
	else
		printf("curl error: %s\n", myErrorBuffer);

	return false;
}
