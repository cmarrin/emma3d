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

// Portions of this code are from ltdl.c with the following license:

/* ltdl.c -- system independent dlopen wrapper
Copyright (C) 1998, 1999, 2000, 2004  Free Software Foundation, Inc.
Originally by Thomas Tanner <tanner@ffii.org>
This file is part of GNU Libtool.

This library is free software; you can redistribute it and/or
modify it under the terms of the GNU Lesser General Public
License as published by the Free Software Foundation; either
version 2 of the License, or (at your option) any later version.

As a special exception to the GNU Lesser General Public License,
if you distribute this file as part of a program or library that
is built using GNU libtool, you may include it under the same
distribution terms that you use for the rest of that program.

This library is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with this library; if not, write to the Free Software
Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
02111-1307  USA

*/
// To use SetDllDirectory 
// http://msdn.microsoft.com/library/default.asp?url=/library/en-us/dllproc/base/setdlldirectory.asp
#define _WIN32_WINNT 0x0502 

#include <windows.h>
#include <sys/stat.h>

typedef void (CALLBACK* LPFNSETDLLDIRECTORY)(LPCTSTR);
static LPFNSETDLLDIRECTORY gSetDllDirectory = NULL;


#include "FusionLoader.h"
#include "FusionString.h"
#include "FusionBasic.h"

using namespace Fusion;

Loader::Loader() : myData(NULL)
{
}

Loader::~Loader()
{
	if ( myData )
	{
		close();
	}
}

void _callSetDllDirectory(LPCTSTR lpPathName)
{
	HMODULE hmod;

	if ( NULL == gSetDllDirectory )
	{
		if((hmod=GetModuleHandle("kernel32.dll"))) 
		{
			gSetDllDirectory = (LPFNSETDLLDIRECTORY)GetProcAddress(hmod, "SetDllDirectoryA");
		}
	}

	if(gSetDllDirectory) 
	{
		gSetDllDirectory(lpPathName);
	}
}


bool
Loader::open(const String& filename)
{
	String searchname;
	String appPath = Basic::getenv("$SYS_DIR");

	_callSetDllDirectory(appPath.getString());

	if (filename.isEmpty()) {
		/* Get the name of main module */
		searchname = appPath;
	}
	else {
		searchname = filename;
	}

	// add media extensions to the dll path
	{
		String	ext = appPath;
		ext += "media\\extensions";

		// if this directory exists, then add it to the list of possible places for this dll to exist
		// http://msdn.microsoft.com/library/default.asp?url=/library/en-us/vccore98/html/_crt__stat.2c_._wstat.2c_._stati64.2c_._wstati64.asp
		struct _stat buf;
		if ( 0 == _stat( ext.getString(), &buf ) )
		{
			// if directory exists
			_callSetDllDirectory(ext.getString());
		}
	}

	if ( NULL == gSetDllDirectory )
	{
		// we're not on Win XP
		// do the hoopla to load the DLL from another directory
		String cpath;
		cpath = Fusion::Basic::getcwd();
		
		String dpath = searchname;
		int32_t i = dpath.last('/');
		if (i >= 0) {
			dpath = dpath.getSubString(0,i-1);
		}
		struct _stat buf;
		if ( 0 == _stat( dpath.getString(), &buf ) )
		{
			// if directory exists
			Fusion::Basic::setcwd(dpath);
		}
		//TODO also fix Ogre's DLL loading
		myData = (void*) LoadLibraryEx(searchname,NULL, LOAD_WITH_ALTERED_SEARCH_PATH);

		Fusion::Basic::setcwd(cpath);
	}
	else
	{
		myData = (void*) LoadLibrary(searchname);
	}

	return myData != NULL;
}

bool
Loader::close()
{
	return FreeLibrary((HMODULE) myData) != 0;
}

void*
Loader::getSymbol(const String& name)
{
	return GetProcAddress((HMODULE) myData, name);
}


