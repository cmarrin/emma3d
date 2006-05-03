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

#include <windows.h>
#include <direct.h>
#include <shlobj.h>
#include <wininet.h>
#include <sys/stat.h>
#include <cfloat>
#include <ctime>

#include "FusionBasic.h"

using namespace Fusion;

#include <string>
#include <vector>
#include <iostream>

#include <conio.h>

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
Basic::searchDirectory(Vector<UTF8String> &files,
					   const UTF8String        &rootDirectory,
					   const UTF8String        &extension,
					   bool                     searchSubdirectories)
{
	UTF8String     strFilePath;             // Filepath
	UTF8String     strPattern;              // Pattern
	UTF8String     strExtension;            // Extension
	HANDLE          hFile;                   // Handle to file
	WIN32_FIND_DATA FileInformation;         // File information

	//strPattern = UTF8String( refcstrRootDirectory + UTF8String("\\*.*") );
	strPattern = rootDirectory + "\\*.*";

	hFile = ::FindFirstFile(strPattern.c_str(), &FileInformation);
	if(hFile != INVALID_HANDLE_VALUE)
	{
		do
		{
			if(FileInformation.cFileName[0] != '.')
			{
				strFilePath.erase();
				strFilePath = rootDirectory + "\\" + FileInformation.cFileName;

				if(FileInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					if(searchSubdirectories)
					{
						// Search subdirectory
						int iRC = searchDirectory(files, strFilePath,
							extension,
							searchSubdirectories);
						if(iRC)
							return iRC;
					}
				}
				else
				{
					// Check extension
					strExtension = FileInformation.cFileName;
					strExtension = strExtension.substr(strExtension.rfind(".") + 1);

					if(strExtension == extension)
					{
						// Save filename
						files.append(strFilePath);
					}
				}
			}
		} while(::FindNextFile(hFile, &FileInformation) == TRUE);

		// Close handle
		::FindClose(hFile);

		DWORD dwError = ::GetLastError();
		if(dwError != ERROR_NO_MORE_FILES)
			return dwError;
	}

	return 0;
}

bool
Basic::openFileDialog(UTF8String& name, const char** filter)
{
    char szFile[MAX_PATH] = "\0";

	uint32_t i;
	uint32_t size = 0;
	for (i = 0; ; ++i) {
		if (filter[i][0] == '\0')
			break;
		size += (uint32_t) strlen(filter[i])+1;
	}

	char* cs = new char[size+2];

	char* p = cs;
	for (i = 0; ; ++i) {
		if (filter[i][0] == '\0')
			break;
		strcpy(p, filter[i]);
		p += strlen(filter[i]);
		*p++ = '\0';
	}

	*p++ = '\0';

    OPENFILENAME ofn;
    
    ofn.lStructSize       = sizeof(OPENFILENAME);
    ofn.hwndOwner         = NULL;
    ofn.hInstance         = NULL;
    ofn.lpstrFilter       = cs;
    ofn.lpstrCustomFilter = NULL;
    ofn.nMaxCustFilter    = 0;
    ofn.nFilterIndex      = 0;
    ofn.lpstrFile         = szFile;
    ofn.nMaxFile          = sizeof(szFile);
    ofn.lpstrFileTitle    = NULL;
    ofn.nMaxFileTitle     = 0;
    ofn.lpstrInitialDir   = NULL;
    ofn.lpstrTitle        = "Open File";
    ofn.nFileOffset       = 0;
    ofn.nFileExtension    = 0;
    ofn.lpstrDefExt       = NULL;
    ofn.lCustData         = NULL;
    ofn.lpfnHook 		  = NULL;
    ofn.lpTemplateName    = NULL;
    ofn.Flags             = OFN_SHOWHELP | OFN_EXPLORER;
	
	// prevent cwd from getting overwritten
	UTF8String cwd = Basic::getcwd();
    if (GetOpenFileName(&ofn)) {
		Basic::setcwd(cwd);
		name = UTF8String(szFile);
		delete cs;
		return true;
    }

	Basic::setcwd(cwd);
	delete cs;
    return false;
}

void
Basic::setenv(const UTF8String& var, const UTF8String& str)
{
	UTF8String env = var;
	env += "=";
	env += str;
	::putenv(env.getString());
}

UTF8String
Basic::getenv(const UTF8String& var)
{
	return ::getenv(var.getString());
}

bool
Basic::isenv(const UTF8String& var)
{
	return !getenv(var).isEmpty();
}

UTF8String
Basic::getcwd()
{
	char buf[_MAX_PATH+1];
	return UTF8String(::getcwd(buf, _MAX_PATH));
}

void
Basic::setcwd(const UTF8String& path)
{
	if ( path.getSubString(0,3) == "http" )
	{
		// meaningless for http, ignore and return
		return;
	}

	// 1=A, 2=B, 3=C, ...
	UTF8String s = path;
	char* temp = (char*)(s.getString());
	temp = strupr(temp);
	int drive = temp[0] - 'A' + 1;

	if ( (drive>0) && (drive<32) )
	{
		if ( -1 == _chdrive(drive) )
		{
			assert(false);
		}
	}

	// chdir only changes the default directory
	if ( -1 == chdir(path.getString()) )
	{
		assert(false);
	}
}

void
Basic::sleep(int ms)
{
	if (ms <= 0)
		ms = 1;
	else if (ms > 4000)
		ms = 4000;

	Sleep((DWORD) ms);
}

static double _getRealTime()
{
	__time64_t t;
	_time64(&t);
	return (double) (int64_t) t;
}

double
Basic::getTime()
{
	static double _realTime = _getRealTime();
	static uint64_t _baseTime = 0;

	LARGE_INTEGER count, freq;
	if (QueryPerformanceCounter(&count) && QueryPerformanceFrequency(&freq)) {
		if (_baseTime == 0) {
			_baseTime = count.QuadPart;
			return _realTime;
		}

		double _count = (double) (count.QuadPart - _baseTime);
		double _freq = (double) freq.QuadPart;
		return _count/_freq + _realTime;
	}

	if (_baseTime == 0) {
		_baseTime = timeGetTime();
	}

	return (double) (_baseTime-timeGetTime()) / (double) 1000 + _realTime;
}

UTF8String
Basic::getUserPath()
{
	char szPath[MAX_PATH] = "";
	SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_DEFAULT, szPath);
	UTF8String path = szPath;

	if (path.isEmpty()) {
		path = getenv("APPDATA");
		if (path.isEmpty()) {
			path = getenv("USERPROFILE");
		}
	}

	return path.resolveFileName("");
}

UTF8String
Basic::getSystemFontPath()
{
	char szPath[MAX_PATH] = "";
	SHGetFolderPath(NULL, CSIDL_FONTS, NULL, SHGFP_TYPE_DEFAULT, szPath);
	UTF8String path = szPath;

	if (path.isEmpty()) {
		SHGetFolderPath(NULL, CSIDL_WINDOWS, NULL, SHGFP_TYPE_DEFAULT, szPath);
		path = szPath;
		if (path.isEmpty()) {
			path = getenv("WINDIR");
		}

		path += "/Fonts/";
	}

	return path.resolveFileName("");
}

UTF8String 
Basic::getAppPath()
{
	char name[1024];
	int len = GetModuleFileName(NULL,name,1024);

	assert(len>0);
	for ( int i=len-1;  i>=0; i--)
	{
		if ( '\\' == name[i] )
		{
			name[i+1]=0;
			break;
		}
	}

	return UTF8String(name); //.resolveFileName("");
}

threadid_t
Basic::getCurrentThreadId()
{
	return (threadid_t) ::GetCurrentThreadId();
}

UTF8String
Basic::getHTTPProxy(const UTF8String& url)
{
	char szBuf[4096] = { 0 };
	INTERNET_PROXY_INFO* info = (INTERNET_PROXY_INFO*) szBuf;
	uint32_t size = 4096;
	BOOL result = InternetQueryOption(NULL, INTERNET_OPTION_PROXY, info, &size);
	if (!result)
		return UTF8String();

	Vector<UTF8String> array;

	if (info->lpszProxy == NULL)
		return UTF8String();

	UTF8String(info->lpszProxy).split(" ", array);
	if (array[0].first("=") < 0) {
		// this is the simple case, just return it
		return array[0];
	}

	// find the http or https proxy
	UTF8String protocol = (url.getSubString(0, 5) == "https:") ? "https" : "http";
	for (uint32_t i = 0; i < array.getNum(); ++i) {
		Vector<UTF8String> array2;
		array[i].split("=", array2);
		if (array2.getNum() == 2 && array2[0] == protocol)
			return array2[1];
	}

	return UTF8String();
}

void 
Basic::print(const char* str)
{
	UTF8String s(str);
	printf(s.getString());
	OutputDebugString(str);
}

// This will set the dll search path properly depending on if emma is running
// inside an app, IE or Mozilla, etc.

UTF8String
Basic::getSharedLibrarySuffix()
{
	return ".dll";
}
