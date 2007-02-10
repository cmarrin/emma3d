/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)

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

#include "FusionDataStream.h"
#include "FusionIDataStreamHandler.h"

using namespace Fusion;

OrderedArray<String, IDataStreamHandlerFactory*> DataStream::mygProtocolHandlers;
OrderedArray<String, IDataStreamHandlerFactory*> DataStream::mygDeviceHandlers;

void DataStream::addProtocolHandler(const String& protocol, IDataStreamHandlerFactory* h)
{ mygProtocolHandlers.insert(protocol, h); }

void DataStream::removeProtocolHandler(const String& protocol)
{
	mygProtocolHandlers.removeKey(protocol);
	if (mygProtocolHandlers.getNum() == 0) {
		mygProtocolHandlers.clear();
	}
}

void DataStream::addDeviceHandler(const String& protocol, IDataStreamHandlerFactory* h)
{ mygDeviceHandlers.insert(protocol, h); }

void DataStream::removeDeviceHandler(const String& protocol)
{
	mygDeviceHandlers.removeKey(protocol);
	if (mygDeviceHandlers.getNum() == 0) {
		mygDeviceHandlers.clear();
	}
}

bool
DataStream::open(const String& fileName, const char* mode)
{
	close();

	myFileName = fileName;

	String path = getResolvedFileName();

	// check protocols
	if (path.getSubString(0, 6) == "device:") {
		// device: protocol. Format is:
		//
		//     device:[<mimetype>]<device string>
		//
		// lookup the device handler using mimetype. If not
		// found return an error.
		// there are 3 special devices: "@stdin", "@stdout" and "@stderr"
		// which simply associate this File object with one of the 3
		// stdio streams
		if (path.getSubString(7) == "@stdin") {
			myFile = stdin;
			return true;
		}
		else if (path.getSubString(7) == "@stdout") {
			myFile = stdout;
			return true;
		}
		else if (path.getSubString(7) == "@stderr") {
			myFile = stderr;
			return true;
		}

		if (path[7] != '[') {
			myErrorCode = BADDEV;
			return false;
		}

		int32_t end = path.last(']');
		if (end < 0) {
			myErrorCode = BADDEV;
			return false;
		}

		myMimeType = path.getSubString(8, end-1);

		int32_t dev = mygDeviceHandlers.find(myMimeType);
		if (dev < 0) {
			myErrorCode = DEVNOTSUP;
			myMimeType = "";
			return false;
		}

		myDeviceString = path.getSubString(end+1);
		myHandlerFactory = mygDeviceHandlers[dev];
		myHandler = myHandlerFactory->create();
		myIsHandlerAllocated = true;
		myIsDevice = true;
		char* mimetype = myHandler->open(getResolvedFileName().getString());
		if (mimetype != NULL) {
			setMimeType(mimetype);
			delete mimetype;
		}
		return mimetype != NULL;
	}

	// check for protocols
	int32_t prot = path.first(':');
	if (prot >= 0) {
		String protocol = path.getSubString(0, prot-1);
		prot = mygProtocolHandlers.find(protocol);
		if (prot >= 0) {
			myProtocol = protocol;
			myHandlerFactory = mygProtocolHandlers[prot];
			myHandler = myHandlerFactory->create();
			myIsHandlerAllocated = true;
			char* mimetype = myHandler->open(getResolvedFileName().getString());
			if (mimetype != NULL ) {
				myErrorCode = OK;
				setMimeType(mimetype);
				if ( strlen(mimetype) > 0 )
				{
					delete mimetype;
				}
				return true;
			}
			else {
				myErrorCode = NOENT;
				return false;
			}
		}
	}

	errno = 0;
	if (getFileName().isEmpty()) {
		myFile = tmpfile();
	}
	else {
		myFile = fopen(String(getFileName()).getString(), mode);
	}

	myErrorCode = (ResultType) errno;

	if (myFile != NULL) {
		int32_t ext = fileName.last('.');
		if (ext >= 0)
			myExt = fileName.getSubString(ext+1);
		return true;
	}

	return false;
}

bool
DataStream::openString(const String& s)
{
	close();
	myStringSize = s.getLength();
	myString = new char[myStringSize+1];
	myStringAlloc = myStringSize;
	strcpy(myString, String(s).getString());
	myStringPtr = myString;
	return true;
}

bool
DataStream::openString()
{
	close();
	
	// start with a reasonable buffer
	myStringAlloc = STRING_WRITE_SIZE;
	myString = new char[myStringAlloc+1];
	myStringSize = 0;
	myStringPtr = myString;
	return true;
}

void
DataStream::close()
{
	flush();

	if (myHandler != NULL) {
		assert(myFile == NULL);
		assert(myString == NULL);

		myHandler->close();
		if ( myIsHandlerAllocated && 
			// on shut down, this may be called after the protocol handlers are removed
			0 != mygProtocolHandlers.getNum() )
		{
			myHandlerFactory->destroy(myHandler);
			myHandler = NULL;
			myHandlerFactory = NULL;
		}
	}

	if (myFile != NULL) {
		assert(myString == NULL);
		assert(!myIsDevice);

		if (myFile != stdin && myFile != stdout && myFile != stderr) {
			fclose(myFile);
		}
		myFile = NULL;
	}

	if (myString != NULL) {
		assert(!myIsDevice);

		delete [] myString;
		myString = NULL;
	}

	myExt = "";
	myMimeType = "";
	myFileName = "";
	myOpenMode = "";
	myErrorCode = OK;
	myDeviceString = "";
	myIsDevice = false;
	myProtocol = "";
}

void
DataStream::flush()
{
	if (myFile != NULL) {
		fflush(myFile);
	}
}

bool
DataStream::read(double& v)
{
	// format is:
	//    [whitespace][+|-][0-9]*[.]{0-9}*[e|E[+|-]{0-9}*]
	String s;

	uint8_t c = getchar();

	while (isspace(c)) {
		c = getchar();
	}

	if (c == '-' || c == '+') {
		s.append(c);
		c = getchar();
	}

	while (isdigit(c)) {
		s.append(c);
		c = getchar();
	}

	if (c == '.') {
		s.append(c);
		c = getchar();
	}

	while (isdigit(c)) {
		s.append(c);
		c = getchar();
	}

	if (c == 'e' || c == 'E') {
		s.append(c);
		c = getchar();
	}

	if (c == '-' || c == '+') {
		s.append(c);
		c = getchar();
	}

	while (isdigit(c)) {
		s.append(c);
		c = getchar();
	}

	ungetchar(c);

	if (s.getLength() == 0)
		return false;

	uint32_t next;
	v = s.toDouble(next);
	return next == s.getLength();
}

bool
DataStream::readline(String& s, int32_t n)
{
	// Return a string that terminates either when BUFSIZ characters are read,
	// when a line feed is read, or when eof is reached. If line feed is seen,
	// it is returned with the string. Return true if the read 
	// is successful. Return false on error. If eof the return value will be
	// true and the string will be empty. 
	s = "";

	if (myLookahead >= 0) {
		s.append(myLookahead);
		myLookahead = -1;
		if (s[0] == '\n') {
			return true;
		}
	}

	if (myHandler != NULL) {
		char c;
		int32_t totalRead = 0;
		while ( totalRead < n )
		{
			if ( !myHandler->read(&c, 1) )
			{
				break;
			}

			s.append(c);
			totalRead++;
			if ( '\n' == c || totalRead >= BUFSIZ )
			{
				break;
			}
		}
		return ( totalRead > 0 );
	}

	if (myString != NULL) {
		myErrorCode = NOTIMPLEMENTEDYET;
		return false;
	}

	if (myFile == NULL) {
		myErrorCode = BADF;
		return false;
	}

	if (n <= 0)
		n = BUFSIZ;

	if (n <= BUFSIZ) {
		char buf[BUFSIZ];
		if (fgets(buf, n, myFile) != NULL)
			s += buf;
	}
	else {
		char* buf = new char[n];
		if (fgets(buf, n, myFile) != NULL)
			s += buf;
		delete [ ] buf;
	}

	myErrorCode = (ResultType) ferror(myFile);
	clearerr(myFile);
	return myErrorCode == OK;
}

int32_t
DataStream::read(void* buf, uint32_t size)
{
	if (size == 0) {
		return 0;
	}

	if (myLookahead >= 0) {
		((char*) buf)[0] = myLookahead;
		size--;
		buf = ((char*) buf) + 1;
	}

	if (myHandler != NULL) {
		size = myHandler->read(buf, size);
	}
	else if (myString != NULL) {
		uint32_t remain = myStringSize-(myStringPtr-myString);
		if (size > remain)
			size = remain;
		if (size > 0) {
			memcpy(buf, myStringPtr, size);
			myStringPtr += size;
		}
	}
	else if (myFile != NULL) {
		errno = 0;
		size = (int32_t) fread(buf, 1, size, myFile);
		myErrorCode = (ResultType) errno;
		if (myErrorCode != 0) {
			return -1;
		}
	}
	else {
		myErrorCode = BADF;
		return -1;
	}

	if (myLookahead >= 0) {
		size++;
		myLookahead = -1;
	}

	return size;
}

int32_t
DataStream::write(const void* buf, uint32_t size)
{
	assert(myLookahead == -1);

	if (myHandler != NULL)
		return myHandler->write(buf, size);

	if (myString != NULL) {
		// for now we can only append to the string
		size_t curlen = myStringPtr - myString;
		uint32_t remain = myStringAlloc - curlen;
		if (size > remain) {
			// alloc some more
			uint32_t needed = STRING_WRITE_SIZE;
			if (size > remain+needed)
				needed = size-remain;
			
			myStringAlloc += needed;
			char* newstr = new char[myStringAlloc+1];
			memcpy(newstr, myString, curlen);
			myStringSize = (uint32_t) curlen;
			delete [ ] myString;
			myString = newstr;
			myStringPtr = myString + curlen;
		}
		
		memcpy(myStringPtr, (char*) buf, size);
		myStringPtr += size;
		*myStringPtr = '\0';
		myStringSize += size;
		myErrorCode = (ResultType) OK;
		return size;
	}

	if (myFile == NULL) {
		myErrorCode = BADF;
		return -1;
	}

	errno = 0;
	int32_t r = (int32_t) fwrite(buf, 1, size, myFile);
	myErrorCode = (ResultType) errno;
	return (myErrorCode != 0) ? -1 : r;
}

int32_t
DataStream::write(double d)
{
	char buf[50];
	return write(buf, sprintf(buf, "%f", d));
}

int32_t
DataStream::write(int32_t i)
{
	char buf[20];
	return write(buf, sprintf(buf, "%d", (int) i));
}

double
DataStream::seek(double n, SeekType t)
{
	// deal with lookahead
	if (myLookahead >= 0) {
		if (t == ST_CUR) {
			n--;
		}
		myLookahead = -1;
	}

	if (myHandler != NULL)
		return myHandler->seek(n, t);

	if (myString != NULL) {
		switch(t) {
			case ST_SET:
				if (n > (int32_t) myStringSize)
					n = myStringSize;
				myStringPtr = myString + (int32_t) n;
				break;
			case ST_END:
				if ((int32_t) n > (int32_t) myStringSize)
					n = (double) myStringSize;
				myStringPtr = myString + (myStringSize - (int32_t) n);
				break;
			case ST_CUR:
				{
					uint32_t remain = myStringSize-(myStringPtr-myString);
					if ((int32_t) n > (int32_t) remain)
						n = (double) remain;
					myStringPtr += (int32_t) n;
				}
				break;
		}
		return (double) (myStringPtr-myString);
	}

	if (myFile == NULL) {
		myErrorCode = BADF;
		return -1;
	}

	int origin = SEEK_CUR;
	switch(t) {
		case ST_SET: origin = SEEK_SET; break;
		case ST_END: origin = SEEK_END; break;
		case ST_CUR: origin = SEEK_CUR; break;
	}
	
	errno = 0;
	bool r = fseek(myFile, (long) n, origin) == 0;
	myErrorCode = (ResultType) (r ? 0 : errno);
	long pos = ftell(myFile);
	return (myErrorCode != 0) ? -1 : (double) pos;
}

String
DataStream::getErrorString(ResultType code)
{
	if (code == OK) {
		return "no error";
	}

	if (code < FAILED)
		return strerror(code);

	switch(code) {
		case FAILED:				return "failed";
		case BADPOINTER:			return "bad pointer";
		case BADARGUMENT:			return "bad argument";
		case NOTPROCESSED:			return "not processed";
		case NOTFOUND:				return "not found";
		case NOTENOUGHDATA:			return "not enough data";
		case FINISHED:				return "finished";
		case NOTIMPLEMENTEDYET:		return "not implemented yet";
		case NOTIMPLEMENTED:		return "not implemented";
		case NOCHANGE:				return "no change";
		case BADDEV:				return "device string syntax is invalid";
		case DEVNOTSUP:				return "mimetype for device not in list";
		case PROTNOTSUP:			return "protocol not in list";
		case BADFILENAME:			return "invalid filename";
		case MUSTBEWRITESTRING:		return "file must be a write string";
	}

	String s("unknown error code(");
	s += code;
	s += ")";
	return s;
}
