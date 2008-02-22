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

#include <sys/param.h>
#include <sys/time.h>
#include <cfloat>
#include <ctime>

#include "FusionBasic.h"
#include "Carbon/Carbon.h"

using namespace Fusion;

#include <string>
#include <vector>
#include <iostream>

// From http://www.codeguru.com/forum/showthread.php?t=312461
// Sample use:
//
//  int                      iRC         = 0;
//  std::vector<std::string> vecAviFiles;
//  std::vector<std::string> vecTxtFiles;
// Search 'c:' for '.avi' files including subdirectories
//  iRC = SearchDirectory(vecAviFiles, "c:", "avi");
//  if(iRC)
//  {
//    std::cout << "Error " << iRC << std::endl;
//    return -1;
//  }
//
//  // Print results
//  for(std::vector<std::string>::iterator iterAvi = vecAviFiles.begin();
//      iterAvi != vecAviFiles.end();
//      ++iterAvi)
//    std::cout << *iterAvi << std::endl;
//
/*
int 
Basic::searchDirectory(std::vector<std::string> &refvecFiles,
                    const std::string        &refcstrRootDirectory,
                    const std::string        &refcstrExtension,
                    bool                     bSearchSubdirectories = true)
*/
int32_t 
Basic::searchDirectory(Vector<String> &files,
					   const String        &rootDirectory,
					   const String        &extension,
					   bool                searchSubdirectories)
{
	return 0;
}

static Handle NewOpenHandle(OSType applicationSignature, short numTypes, OSType typeList[])
{
	Handle hdl = NULL;
	
	if ( numTypes > 0 )
	{
	
		hdl = NewHandle(sizeof(NavTypeList) + numTypes * sizeof(OSType));
	
		if ( hdl != NULL )
		{
			NavTypeListHandle open		= (NavTypeListHandle)hdl;
			
			(*open)->componentSignature = applicationSignature;
			(*open)->osTypeCount		= numTypes;
			BlockMoveData(typeList, (*open)->osType, numTypes * sizeof(OSType));
		}
	}
	
	return hdl;
}

bool
Basic::showFileDialog(String& name, const char** filter)
{
	OSStatus err;
	
ProcessSerialNumber psn = {0, kCurrentProcess};

err = TransformProcessType( &psn, kProcessTransformToForegroundApplication );
err = SetFrontProcess( &psn );

	NavDialogCreationOptions dialogOptions;
	err = ::NavGetDefaultDialogCreationOptions( &dialogOptions );
	if( err != noErr)
		return	false;
	
	///dialogOptions.optionFlags = kNavNoTypePopup + kNavSupportPackages + kNavAllowOpenPackages;
	dialogOptions.modality = kWindowModalityWindowModal;

	bool outOK = false;

	//OSType* typeList;
	///short numTypes;
	//NavTypeListHandle openList = (NavTypeListHandle) NewOpenHandle( 'fusn', numTypes, typeList );
	
	NavDialogRef	dialogRef = NULL;
	err = NavCreateGetFileDialog(&dialogOptions, NULL, NULL, NULL, NULL, NULL, &dialogRef);

	if( (err == noErr) && (dialogRef != NULL) )
	{
		err = NavDialogRun( dialogRef );
		if( err == noErr )
		{
			NavUserAction theAction = NavDialogGetUserAction( dialogRef );
			if( (theAction != kNavUserActionCancel) && (theAction != kNavUserActionNone) )
			{
				NavReplyRecord		reply;
				err = NavDialogGetReply(dialogRef, &reply);
				if(err == noErr)
				{
					FSRef fileAsFSRef;
					err = AEGetNthPtr(&(reply.selection), 1, typeFSRef, NULL, NULL, &fileAsFSRef, sizeof(FSRef), NULL);
					uint8_t path[128];
					err = FSRefMakePath(&fileAsFSRef, path, 127);
					NavDisposeReply( &reply );
					name = (char*) path;
					outOK = true;
				}
			}
		}
		
		 NavDialogDispose( dialogRef );
	}

	return outOK;
}

int
Basic::showMessageDialog(bool alert, const String& title, const String& message)
{
	DialogRef dialog;
	CFStringRef titleRef = CFStringCreateWithCString(kCFAllocatorDefault, title.getString(), kCFStringEncodingUTF8);
	CFStringRef messageRef = CFStringCreateWithCString(kCFAllocatorDefault, message.getString(), kCFStringEncodingUTF8);

	CreateStandardAlert(alert ? kAlertCautionAlert : kAlertNoteAlert, titleRef, messageRef, NULL, &dialog);
	
	DialogItemIndex item;
	RunStandardAlert(dialog, NULL, &item);
	return (int) item;
}

String
Basic::getLuaPath()
{
	String luaPath = Basic::getAppResourcesPath();
	luaPath += "/lua/?";
	return luaPath;
}

String
Basic::getLuaNativePath()
{
	String nativePath = Basic::getAppResourcesPath();
	nativePath += "/plugins/?.bundle/Contents/MacOS/?";
	return nativePath;
}

String
Basic::getResourcePath(const String& key, const String& name)
{
	CFStringRef keyRef = CFStringCreateWithCString(kCFAllocatorDefault, key.getString(), kCFStringEncodingUTF8);
	CFStringRef nameRef = CFStringCreateWithCString(kCFAllocatorDefault, name.getString(), kCFStringEncodingUTF8);

	CFBundleRef bundle = CFBundleGetBundleWithIdentifier(keyRef);
	CFURLRef url = CFBundleCopyResourceURL(bundle, nameRef, NULL, NULL);
	CFStringRef filepath = CFURLCopyFileSystemPath(url, kCFURLPOSIXPathStyle);
	char filename[PATH_MAX+1];
	CFStringGetCString(filepath, filename, PATH_MAX, kCFStringEncodingUTF8);		
	CFRelease(url);
	CFRelease(filepath);
	CFRelease(keyRef);
	CFRelease(nameRef);
	
	return filename;
}

void
Basic::setenv(const String& var, const String& str)
{
	::setenv(var.getString(), str.getString(), 1);
}

String
Basic::getenv(const String& var)
{
	return ::getenv(var.getString());
}

bool
Basic::isenv(const String& var)
{
	return !getenv(var).isEmpty();
}

String
Basic::getcwd()
{
	char buf[MAXPATHLEN+1];
	return String(::getcwd(buf, MAXPATHLEN));
}

bool
Basic::setcwd(const String& path)
{
	if ( path.getSubString(0,3) == "http" )
	{
		// meaningless for http, ignore and return
		return true;
	}

	// chdir only changes the default directory
	if ( -1 == ::chdir(path.getString()) )
	{
		assert(false);
		return false;
	}
	return true;
}

void
Basic::sleep(int ms)
{
	useconds_t us = (useconds_t) ms * (useconds_t) 1000;
	if (us <= (useconds_t) 0)
		us = (useconds_t) 1;

	::usleep(us);
}

double
Basic::getTime()
{
	struct timeval tv;
	if (gettimeofday(&tv, NULL) != 0)
		return 0;

	return (double) tv.tv_sec + ((double) tv.tv_usec / 1000000);
}

String
Basic::getUserPath()
{
	return getenv("HOME");
}

String
Basic::getSystemFontPath()
{
	return String();
}

String 
Basic::getAppResourcesPath()
{
	CFStringRef keyRef = CFStringCreateWithCString(kCFAllocatorDefault, "org.emma3d.emma", kCFStringEncodingUTF8);
	CFBundleRef bundle = CFBundleGetBundleWithIdentifier(keyRef);
	CFURLRef url = CFBundleCopyBundleURL(bundle);
	CFStringRef filepath = CFURLCopyFileSystemPath(url, kCFURLPOSIXPathStyle);
	char filename[PATH_MAX+1];
	CFStringGetCString(filepath, filename, PATH_MAX, kCFStringEncodingUTF8);
	CFRelease(url);
	CFRelease(filepath);
	
	String s = filename;
	s += "/";

	url = CFBundleCopyResourcesDirectoryURL(bundle);
	filepath = CFURLCopyFileSystemPath(url, kCFURLPOSIXPathStyle);
	CFStringGetCString(filepath, filename, PATH_MAX, kCFStringEncodingUTF8);
	CFRelease(url);
	CFRelease(filepath);
	
	s += filename;
	return s;
}

String
Basic::getHTTPProxy(const String& url)
{
	return String();
}

void 
Basic::print(const char* str)
{
	String s(str);
	printf(s.getString());
}

// This will set the dll search path properly depending on if emma is running
// inside an app, IE or Mozilla, etc.

String
Basic::getSharedLibrarySuffix()
{
	return ".dylib";
}
