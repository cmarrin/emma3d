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
#include "EmmaHttp.h"
#include "EmmaIInstance.h"

#include "OgreArchive.h"
#include "OgreArchiveFactory.h"

//  CM I would like to find a way to get Ogre to use a common
// stream loader. We are already able to load HTTP URL's from
// inside Emma, using the DataStream class. And that class allows
// us to specialize that HTTP support so we can use the streaming
// and caching support of Mozilla and ActiveX. If we had a common
// way for Ogre to use DataStream, we could have it take advantage
// of the same things.

namespace Ogre {

    /** This is just a proxy from Ogre to the Emma http fetching 
		classes.
		Ogre calls this class when an asset has the type "http"
		and this calls the emma http classes to get the data
	*/
	class /*_OgreExport*/ HttpDataStream : public DataStream
	{
	protected:

		Fusion::DataStream*	mypLocalDataStream;

        bool mFreeOnClose;			

	public:
		/** Construct stream from an STL stream
        @param s Pointer to source stream
        @param freeOnClose Whether to delete the underlying stream on 
            destruction of this class
        */
		HttpDataStream(const String& name,bool freeOnClose = true);
		/** Construct named stream from an STL stream
        @param name The name to give this stream
        @param s Pointer to source stream
        @param freeOnClose Whether to delete the underlying stream on 
            destruction of this class
        */
		//HttpDataStream(const String& name, 
        //    std::ifstream* s, 
        //    bool freeOnClose = true);

		/** Construct named stream from an STL stream, and tell it the size
        @remarks
            This variant tells the class the size of the stream too, which 
            means this class does not need to seek to the end of the stream 
            to determine the size up-front. This can be beneficial if you have
            metadata about the contents of the stream already.
        @param name The name to give this stream
        @param s Pointer to source stream
        @param size Size of the stream contents in bytes
        @param freeOnClose Whether to delete the underlying stream on 
            destruction of this class
        */
		//HttpDataStream(const String& name, 
        //    std::ifstream* s, 
        //    size_t size, 
        //    bool freeOnClose = true);

        ~HttpDataStream();
		size_t read(void* buf, size_t count);
        size_t readLine(char* buf, size_t maxCount, const String& delim = "\n");
		size_t skipLine(const String& delim = "\n");
		void skip(long count);
	    void seek( size_t pos );
		size_t tell(void)const;
	    bool eof(void) const;
        void close(void);

	private:
		void		_advance(size_t);

		size_t		mTotalRead;
		String		mName;
	};

	
	/** Specialisation of the Archive class to allow reading of files from 
        http servers.
    */
    class HttpArchive : public Archive 
    {
	public:
		OGRE_AUTO_MUTEX
    protected:
        /// Base path; actually the same as mName, but for clarity
        String mBasePath;

        /// Directory stack of previous directories
        typedef std::deque<String> DirectoryStack;
        mutable DirectoryStack mDirectoryStack;

        #define OGRE_MAX_PATH 256
        /// temporary C-string to retrieve paths
        mutable char mTmpPath[OGRE_MAX_PATH];

        /** Utility method to retrieve all files in a directory matching pattern.
        @param pattern File pattern
        @param recursive Whether to cascade down directories
        @param simpleList Populated if retrieving a simple list
        @param detailList Populated if retrieving a detailed list
        @param currentDir The current directory relative to the base of the 
            archive, for file naming
        */
        void findFiles(const String& pattern, bool recursive, StringVector* simpleList,
            FileInfoList* detailList, const String& currentDir = "");

        /// Utility method to change the current directory
        void changeDirectory(const String& dir) const;
        /// Utility method to change directory and push the current directory onto a stack
        void pushDirectory(const String& dir) const;
        /// Utility method to pop a previous directory off the stack and change to it
        void popDirectory(void) const;

    public:
		HttpArchive(const String& name, const String& archType );
        ~HttpArchive();

        bool isCaseSensitive(void) const;

        void load();
        void unload();

        DataStreamPtr open(const String& filename) const;

        StringVectorPtr list(bool recursive = true );

        FileInfoListPtr listFileInfo(bool recursive = true );

        StringVectorPtr find(const String& pattern, bool recursive = true);

        FileInfoListPtr findFileInfo(const String& pattern, bool recursive = true);

		bool exists(const String& filename);
    };

    /** Specialisation of ArchiveFactory for Http files. */
    class HttpArchiveFactory : public ArchiveFactory
    {
    public:
        virtual ~HttpArchiveFactory() {}
		const String& getType(void) const {
			static String name = "Http";
			return name;
		}
        Archive *createInstance( const String& name ) 
        {
			Emma::IInstance::log(Fusion::L_DEBUG,M_RENDERMANAGER,"Created new HttpArchive for Ogre");

            return new HttpArchive(name, "Http");
        }
        void destroyInstance( Archive* arch) 
		{ 
			delete arch; 
		}
    };

    /** Specialisation of ArchiveFactory for Https files. */
    class HttpsArchiveFactory : public ArchiveFactory
    {
    public:
        virtual ~HttpsArchiveFactory() {}
		const String& getType(void) const 
		{ 
			static String name ="Https"; 
			return name; 
		}
        Archive *createInstance( const String& name ) 
        {
			Emma::IInstance::log(Fusion::L_DEBUG,M_RENDERMANAGER,"Created new HttpsArchive for Ogre");

            return new HttpArchive(name, "Https");
        }
        void destroyInstance( Archive* arch) 
		{ 
			delete arch; 
		}
    };

}
