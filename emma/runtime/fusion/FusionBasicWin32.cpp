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
// TODO setdlldirectory only works in XP...
#define _WIN32_WINNT 0x0502
#define __MSVCRT_VERSION__ 0x0610
#define _WIN32_IE 0x0500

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

// NEED THIS TO GET _time64()
#include <time.h>

// NEED THIS TO GET SHGFP_TYPE_DEFAULT
#include <shlobj.h>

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
					   bool                     searchSubdirectories)
{
	String     strFilePath;             // Filepath
	String     strPattern;              // Pattern
	String     strExtension;            // Extension
	HANDLE          hFile;                   // Handle to file
	WIN32_FIND_DATA FileInformation;         // File information

	//strPattern = String( refcstrRootDirectory + String("\\*.*") );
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

UINT_PTR CALLBACK hookProc(HWND hdlg, UINT uiMsg, WPARAM wParam, LPARAM lParam)
{
	if (uiMsg == WM_INITDIALOG) {
		OPENFILENAME* ofn = (OPENFILENAME*) LongToPtr(GetWindowLong(hdlg, GWL_USERDATA));
		if (ofn == NULL) {
			LRESULT result = SetWindowLong(hdlg, GWL_USERDATA, (LONG) lParam);
			int a = 0;
		}
	}
	else if (uiMsg == WM_NOTIFY) {
		// The resultant filename has the path of the current folder prepended
		// even if you typed in an absolute path. If this is the case, strip it
		OPENFILENAME* ofn = (OPENFILENAME*) LongToPtr(GetWindowLong(hdlg, GWL_USERDATA));
		NMHDR* nmhdr = (NMHDR*) lParam;
		if (nmhdr->code == CDN_FILEOK) {
			char szFile[MAX_PATH] = "\0";
			LRESULT result = SendMessage(nmhdr->hwndFrom, CDM_GETFOLDERPATH, (WPARAM) sizeof(szFile), (LPARAM) szFile);
			if (result > 0) {
				String s = String(ofn->lpstrFile).getSubString((int32_t) result);

				// if the path is absolute, use it, otherwise, leave it alone.
				if (s[1] == ':' || s[0] == '/' || s[0] == '\\' ||
						s.getSubString(0, 4) == "http:" || s.getSubString(0, 5) == "https:") {
					strcpy(ofn->lpstrFile, s.getString());
				}
			}
			return 0;
		}
	}
	return 0;
}

bool
Basic::openFileDialog(String& name, const char** filter)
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
    ofn.lCustData         = 0;
    ofn.lpfnHook 		  = hookProc;
    ofn.lpTemplateName    = NULL;
    ofn.Flags             = OFN_SHOWHELP | OFN_EXPLORER | OFN_NOVALIDATE | OFN_ENABLEHOOK;

	// prevent cwd from getting overwritten
	String cwd = Basic::getcwd();
    if (::GetOpenFileName(&ofn)) {
		Basic::setcwd(cwd);
		name = String(szFile);
		delete cs;
		return true;
    }

	Basic::setcwd(cwd);
	delete cs;
    return false;
}

void
Basic::setenv(const String& var, const String& str)
{
	String env = var;
	env += "=";
	env += str;
	::_putenv(env.getString());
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
	char buf[_MAX_PATH+1];
	return String(::_getcwd(buf, _MAX_PATH));
}

bool
Basic::setcwd(const String& path)
{
	if ( path.getSubString(0,3) == "http" )
	{
		// meaningless for http, ignore and return
		return true;
	}

	// 1=A, 2=B, 3=C, ...
	String s = path;
	char* temp = (char*)(s.getString());
	temp = _strupr(temp);
	int drive = temp[0] - 'A' + 1;

	if ( (drive>0) && (drive<32) )
	{
		if ( -1 == _chdrive(drive) )
		{
			return false;
		}
	}

	// chdir only changes the default directory
	if ( -1 == _chdir(path.getString()) )
	{
		return false;
	}
	return true;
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

String
Basic::getUserPath()
{
	char szPath[MAX_PATH] = "";
	SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_DEFAULT, szPath);
	String path = szPath;

	if (path.isEmpty()) {
		path = getenv("APPDATA");
		if (path.isEmpty()) {
			path = getenv("USERPROFILE");
		}
	}

	return path.resolveFileName("");
}

String
Basic::getSystemFontPath()
{
	char szPath[MAX_PATH] = "";
	SHGetFolderPath(NULL, CSIDL_FONTS, NULL, SHGFP_TYPE_DEFAULT, szPath);
	String path = szPath;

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

String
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

	return String(name); //.resolveFileName("");
}

threadid_t
Basic::getCurrentThreadId()
{
	return (threadid_t) ::GetCurrentThreadId();
}

String
Basic::getHTTPProxy(const String& url)
{
	char szBuf[4096] = { 0 };
	INTERNET_PROXY_INFO* info = (INTERNET_PROXY_INFO*) szBuf;
	DWORD size = 4096;
	BOOL result = InternetQueryOption(NULL, INTERNET_OPTION_PROXY, info, &size);
	if (!result)
		return String();

	Vector<String> array;

	if (info->lpszProxy == NULL)
		return String();

	String(info->lpszProxy).split(" ", array);
	if (array[0].first("=") < 0) {
		// this is the simple case, just return it
		return array[0];
	}

	// find the http or https proxy
	String protocol = (url.getSubString(0, 5) == "https:") ? "https" : "http";
	for (uint32_t i = 0; i < array.getNum(); ++i) {
		Vector<String> array2;
		array[i].split("=", array2);
		if (array2.getNum() == 2 && array2[0] == protocol)
			return array2[1];
	}

	return String();
}

void
Basic::print(const char* str)
{
	OutputDebugString(str);
}

// This will set the dll search path properly depending on if emma is running
// inside an app, IE or Mozilla, etc.

String
Basic::getSharedLibrarySuffix()
{
	return ".dll";
}

String
Basic::getRegistryValue(const String& key, const String& name)
{
	// for directx version
	// key "HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\DirectX\"
	// string Version	REG_SZ	A string value that represents the currently installed DirectX version, in the following format:
	// x.xx.xx.xxxx

    DWORD ret;
	HKEY hKey = NULL;
	char value[512] = "";
    DWORD size = 512;
	
	ret = RegOpenKeyEx(HKEY_LOCAL_MACHINE, key.getString(), 0, KEY_READ, &hKey);
	
	if ( hKey )
	{
		ret = RegQueryValueEx(hKey, name.getString(), NULL, NULL, (LPBYTE)value, &size);
		value[size-1] = 0;

		ret = RegCloseKey(hKey);
		assert(ERROR_SUCCESS==ret);
	}

	return String(value);
}
