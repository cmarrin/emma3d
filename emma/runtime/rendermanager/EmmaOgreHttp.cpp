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

#include "Emma.h"
#include "EmmaIInstance.h"
#include "EmmaIRenderManager.h"
#include "EmmaOgreHttp.h"
#include "FusionDataStream.h"

#include "OgreLogManager.h"
#include "OgreException.h"
#include "OgreStringVector.h"
#include "OgreRoot.h"

using namespace Ogre;

//-----------------------------------------------------------------------
HttpArchive::HttpArchive(const String& name, const String& archType )
: Archive(name, archType)
{
}
//-----------------------------------------------------------------------
bool HttpArchive::isCaseSensitive(void) const
{
	// http is case-sensitive depending on the server... so assume it is always case-sensitive
	return true;
}
//-----------------------------------------------------------------------
void HttpArchive::findFiles(const String& pattern, bool recursive, 
								  StringVector* simpleList, FileInfoList* detailList, 
								  const String& currentDir)
{
	// we cannot get directory listings from webservers
}
//-----------------------------------------------------------------------
void HttpArchive::changeDirectory(const String& dir) const
{
	// nothing to do
}
//-----------------------------------------------------------------------
void HttpArchive::pushDirectory(const String& dir) const
{
	// nothing to do
}
//-----------------------------------------------------------------------
void HttpArchive::popDirectory(void) const
{
	// nothing to do
}
//-----------------------------------------------------------------------
HttpArchive::~HttpArchive()
{
	// nothing to do
}
//-----------------------------------------------------------------------
void HttpArchive::load()
{
	// nothing to do
	// We cannot do directory-listings on http servers to get all the resources and load them
}
//-----------------------------------------------------------------------
void HttpArchive::unload()
{
	// nothing to do
}
//-----------------------------------------------------------------------
DataStreamPtr HttpArchive::open(const String& filename) const
{
	/// Construct return stream, tell it to delete on destroy
	HttpDataStream* stream = new HttpDataStream(filename, true);

	return DataStreamPtr(stream);
}
//-----------------------------------------------------------------------
StringVectorPtr HttpArchive::list(bool recursive)
{
	// nothing to do
	StringVectorPtr ret(new StringVector());
	return ret;
}
//-----------------------------------------------------------------------
FileInfoListPtr HttpArchive::listFileInfo(bool recursive)
{
	// we cannot get directory listings from webservers
	FileInfoListPtr ret(new FileInfoList());
	return ret;
}
//-----------------------------------------------------------------------
StringVectorPtr HttpArchive::find(const String& pattern, bool recursive)
{
	// we cannot get directory listings from webservers
	StringVectorPtr ret(new StringVector());
	return ret;
}
//-----------------------------------------------------------------------
FileInfoListPtr HttpArchive::findFileInfo(const String& pattern, 
												bool recursive)
{
	FileInfoListPtr ret(new FileInfoList());
	return ret;
}
//-----------------------------------------------------------------------
bool HttpArchive::exists(const String& filename)
{
	//TODO - can we ping to see if this resource exists ?
	// for now, return true
	return true;

}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
HttpDataStream::HttpDataStream(const String& name,  bool freeOnClose)
    : DataStream(), 
mFreeOnClose(freeOnClose),
mTotalRead(0),
mypLocalDataStream(NULL)
{
	// if a request came from Ogre with a full http path for an asset that can contain references to other assets,
	// remember its root
	// because after this, Ogre can make relative requests to this full path request
	// for example :	"http://bla.org/a.mesh"
	//		and then	"a.skeleton"
	// or				"http://bla.org/a.material
	//		and then	"a.jpg", etc.

	if ( !name.compare(0,4,"http") )
	{
		if ( (name.length()>5 && !name.compare( name.length()-5,5,".mesh" )) ||
			 (name.length()>9 && !name.compare( name.length()-9,9,".material" )) ||
			 (name.length()>9 && !name.compare( name.length()-9,9,".particle")) ||
			 (name.length()>3 && !name.compare( name.length()-3,3,".cg" ))  ||
			 (name.length()>8 && !name.compare( name.length()-8,8,".program")) ) 
		{
			// don't do this if the http request is for a .jpg or .gif, etc.
			// only for assets that can contain references to other assets

			//get the path
			size_t i = name.find_last_of("/");

			// remember this path if another relative request comes in on this same thread
			Emma::IInstance::getIInstance()->getRenderManager()->setLatestResourcePath( Fusion::String(name.substr(0, i+1).c_str()) );
		}
		mName = name;

	}
	else
	{
		// resolve the asset name if it is relative without an http at the beginning
		if ( (name.length()>5 && !name.compare( name.length()-5,5,".mesh" )) ||
			 (name.length()>9 && !name.compare( name.length()-9,9,".material")) || 
			 (name.length()>9 && !name.compare( name.length()-9,9,".particle")) ) 
		{
			Fusion::String resolved = Emma::IInstance::getIInstance()->resolveFileName( Fusion::String(name.c_str()), Emma::IInstance::getIInstance()->getRootFileBase(), 0);
			mName = Ogre::String(resolved);
		}
		else
		{
			// get the last full path
			String lastPath = Ogre::String(Emma::IInstance::getIInstance()->getRenderManager()->getLatestResourcePath());

			// prepend it to the passed-in name
			mName = lastPath + name;
		}
	}
	
	assert(NULL==mypLocalDataStream);

	// see if the file exists
	Fusion::DataStream dsTemp;
	if ( !dsTemp.open(Fusion::String( mName.c_str() ) ) )
	{
		Emma::IInstance::log(Fusion::L_ERROR,M_RENDERMANAGER, "Cannot open \"%s\"!", mName.c_str());
		dsTemp.close();
	}
	else
	{
		// we have to set 'mSize' here
		// THIS IS REQUIRED BECAUSE OGRE NEEDS THE EXACT SIZE OF THE FILE FOR ITS MEMORY BUFFER
		// we cannot tell the size of the file
		// it maybe coming from a cgi script or database
		// Use Http to determine size if possible ? it doesn't work

		// DOWNLOAD THE FILE and cache it as a local file
		// ogre does a lot of backwards seeking when parsing these files
		// http is deadly slow since it has to close the stream and reopen it and move forward to the new position

		// this data stream will point to the local cached file
		// and will be used from now on
		mypLocalDataStream = new Fusion::DataStream();
		assert(mypLocalDataStream);

		if ( mypLocalDataStream->open("", "w+b") )
		{

			size_t bufsize = 8192;
			mSize = 0;
			size_t ret = 0;
			uint8_t buf[8192];
			do 
			{
				// read from the http connection
				ret = (size_t)dsTemp.read(buf, (uint32_t)bufsize);

				// write it to the local file
				mypLocalDataStream->write(buf,(uint32_t)ret);
				mSize += ret;
			}
			while ( ret == bufsize );

			mypLocalDataStream->seek(0,Fusion::ST_SET);
		}
		dsTemp.close();
	}
}


//-----------------------------------------------------------------------
HttpDataStream::~HttpDataStream()
{
	if ( mypLocalDataStream )
	{
		mypLocalDataStream->close();
		delete mypLocalDataStream;
		mypLocalDataStream = NULL;
	}
}
//-----------------------------------------------------------------------
size_t HttpDataStream::read(void* buf, size_t count)
{
	size_t ret = 0;
	if ( mypLocalDataStream )
	{
		ret = (size_t)mypLocalDataStream->read(buf, (uint32_t)count);
		mTotalRead += ret;
	}
	return ret;
}
//-----------------------------------------------------------------------
size_t HttpDataStream::readLine(char* buf, size_t maxCount, 
    const String& delim)
{
	size_t totReadSize = 0;
	if ( mypLocalDataStream )
	{
		if (delim.empty())
		{
			OGRE_EXCEPT(Exception::ERR_INVALIDPARAMS, "No delimiter provided",
				"HttpDataStream::readLine");
		}
		if (delim.size() > 1)
		{
			LogManager::getSingleton().logMessage(
				"WARNING: HttpDataStream::readLine - using only first delimeter");
		}

		// read into the buffer until we hit the delimiter character
		size_t readSize = 0;
		do 
		{
			readSize = (size_t)mypLocalDataStream->read(buf + totReadSize, (uint32_t)1 );
			totReadSize += readSize;
		}
		while ( readSize > 0  && *(buf + totReadSize-1) != delim.at(0) && totReadSize < maxCount );

		// put end of string character
		// do not include the delimiter character in the returned string
		* (buf + totReadSize -1 ) = 0;
		
		mTotalRead += totReadSize;
	}
	return totReadSize;

	/*

	// Deal with both Unix & Windows LFs
	bool trimCR = false;
	if (delim.at(0) == '\n') 
	{
		trimCR = true;
	}
    // maxCount + 1 since count excludes terminator in getline
    //myHttp.getline(buf, maxCount+1, delim.at(0));
    size_t ret = 0; //myHttp.gcount();

    //if (myHttp.fail())
    {
        // Did we fail because of maxCount hit?
        if (ret == maxCount)
        {
            // clear failbit for next time 
            myHttp.clear();
        }
        else if (myHttp.eof())
        {
            // that's ok too
        }
        else
        {
            OGRE_EXCEPT(Exception::ERR_INTERNAEmma::L_ERROR, 
                "Streaming error occurred", 
                "HttpDataStream::readLine");
        }
    }
	if (!ret)
    {
        buf[1] = '\0';
    }
    else
    {
        // trim off CR if we found CR/LF
		if (trimCR && buf[ret] == '\r')
		{
			--ret;
			buf[ret+1] = '\0';
		}
    }

    return ret;
	*/
}
//-----------------------------------------------------------------------
size_t HttpDataStream::skipLine(const String& delim)
{
	//Emma::IInstance::log(Emma::L_ERROR,M_RENDERMANAGER, "HttpDataStream::skipLine");
	assert(false);
	//TODO
	return 0;
    //size_t c = OGRE_STREAM_TEMP_SIZE-1;
    //size_t total = 0;
    //while (c == OGRE_STREAM_TEMP_SIZE-1)
    //{
    //    c = readLine(mTmpArea, OGRE_STREAM_TEMP_SIZE-1);
    //    total += c;
    //}
    //return total;
}
//-----------------------------------------------------------------------
void HttpDataStream::skip(long count)
{
	if ( mypLocalDataStream )
	{
		mypLocalDataStream->seek( count, Fusion::ST_CUR );
	}
}
//-----------------------------------------------------------------------

// pos is absolute position in the file
// i.e. 0 is beginning of file,etc.
void HttpDataStream::seek( size_t pos )
{
	if ( mypLocalDataStream )
	{
		mypLocalDataStream->seek((uint32_t)pos, Fusion::ST_SET);
		mTotalRead = pos;
		/*
		// close the stream and reopen again if pos is <0
		int delta = (int)pos - (int)mTotalRead;
		if ( delta >= 0 )
		{
			_advance( delta );
		}
		else
		{
			//size_t lastPos = mTotalRead;
			//size_t lastSize = mSize;

			close();

			mypDataStream->open(Emma::String( mName.c_str() ) );

			_advance(pos);
		}
		*/
	}
}
//-----------------------------------------------------------------------
size_t HttpDataStream::tell(void) const
{
	if ( mypLocalDataStream )
	{
		return mypLocalDataStream->seek();
	}
	return 0;
}
//-----------------------------------------------------------------------
bool HttpDataStream::eof(void) const
{
	if ( mypLocalDataStream )
	{
		return !( (size_t)(mypLocalDataStream->seek()) < mSize );
		//return !( mTotalRead < mSize );
	}
	// could not open the file, so just return eof
	return true;
}
//-----------------------------------------------------------------------
void HttpDataStream::close(void)
{
	if ( mypLocalDataStream )
	{
		mypLocalDataStream->close();
		mTotalRead = 0;
	}

    if (mFreeOnClose)
    {
        // delete the stream too
        //TODO delete this;
    }
}

//-----------------------------------------------------------------------

void HttpDataStream::_advance(size_t n)
{
/*	if ( 0 != n )
	{
		char temp[512];
		size_t toRead = 0;
		size_t ret = 0;
		do
		{
			toRead = ( n - ret < 512 ) ? n-ret : 512;
			ret += read(temp,toRead);	
		}
		while ( ret < n );
	}
*/
}
