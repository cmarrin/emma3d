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


#include <windows.h>
#include <sys/stat.h>
#include <Msiquery.h>

#define MAXPATH 1024

void _trace(char*s, char*t)
{
	//MessageBox(NULL,s,t,MB_OK);
}

void _readRegistryKey(const char* regKey, const char* regName, char* value, int sizeIn)
{
	DWORD ret;
	DWORD size = sizeIn;
	HKEY hKey = NULL;

	//HKEY_CURRENT_USER\Software\emma3d.org\Emma
	ret = RegOpenKeyEx(HKEY_CURRENT_USER, regKey, 0, KEY_READ, &hKey);

	if ( hKey )
	{
		ret = RegQueryValueEx(hKey, regName, NULL, NULL, (LPBYTE)value, &size);
		value[size-1] = 0;
	}
}

void _getAllInstallLocations(char* szEmmaInstallLocation,
							 char* szFirefoxPluginsLocation,
							 char* szManyonePluginsLocation)
{
	// get Emma Install Location
	_readRegistryKey("Software\\emma3d.org\\Emma", "Install Directory",szEmmaInstallLocation, MAXPATH);

	// get Firefox plugins directory
	{
		char szRegPath[MAXPATH];
		strcpy(szRegPath,"Software\\Mozilla\\Mozilla Firefox");
		char szVersion[MAXPATH];
		_readRegistryKey(szRegPath, "CurrentVersion",szVersion, MAXPATH);
		if ( strlen(szVersion) > 0 )
		{
			strcat(szRegPath,"\\");
			strcat(szRegPath,szVersion);
			strcat(szRegPath,"\\Main");
			_readRegistryKey(szRegPath, "Install Directory", szFirefoxPluginsLocation, MAXPATH);
			if ( strlen(szFirefoxPluginsLocation) > 0 )
			{
				strcat(szFirefoxPluginsLocation,"plugins");
			}
		}
	}

	// get Manyone plugins directory
	{
		char szRegPath[MAXPATH];
		strcpy(szRegPath,"Software\\Manyone\\Manyone");
		char szVersion[MAXPATH];
		_readRegistryKey(szRegPath, "CurrentVersion",szVersion, MAXPATH);
		if ( strlen(szVersion) > 0 )
		{
			strcat(szRegPath,"\\");
			strcat(szRegPath,szVersion);
			strcat(szRegPath,"\\Main");
			_readRegistryKey(szRegPath, "Install Directory", szManyonePluginsLocation, MAXPATH);
			if ( strlen(szManyonePluginsLocation) > 0 )
			{
				strcat(szManyonePluginsLocation,"ApplicationFiles\\plugins");
			}
		}
	}
}

void _removeFile(char* file)
{
	SHFILEOPSTRUCT f;
	memset(&f,0,sizeof(SHFILEOPSTRUCT));

	f.hwnd = NULL;
	f.wFunc = FO_DELETE;
	// pFrom : Address of a buffer to specify one or more source file names. These names must be fully qualified paths. Standard Microsoft MS-DOS wild cards, such as "*", are permitted in the file-name position. Although this member is declared as a null-terminated string, it is used as a buffer to hold multiple file names. Each file name must be terminated by a single NULL character. An additional NULL character must be appended to the end of the final name to indicate the end of pFrom.
	file[ strlen(file)+1 ] = 0;
	f.pFrom = file;
	f.pTo = NULL;
	f.fFlags = FOF_NOCONFIRMATION | FOF_SILENT;

	int ret = SHFileOperation(&f);
	DWORD err = GetLastError();
}

void _copyFileToLocation(char* file, char* location)
{
	SHFILEOPSTRUCT f;
	memset(&f,0,sizeof(SHFILEOPSTRUCT));

	f.hwnd = NULL;
	f.wFunc = FO_COPY;
	file[ strlen(file)+1 ] = 0;
	f.pFrom = file;
	location[ strlen(location)+1 ] = 0;
	f.pTo   = location;
	f.fFlags = FOF_NOCONFIRMATION | FOF_SILENT;

	int ret = SHFileOperation(&f);
	DWORD err = GetLastError();
}

int InstallEmmaPlugin()
{
	char szEmmaInstallLocation[MAXPATH] = "";
	char szFirefoxPluginsLocation[MAXPATH] = "";
	char szManyonePluginsLocation[MAXPATH] = "";

	_getAllInstallLocations(szEmmaInstallLocation,szFirefoxPluginsLocation,szManyonePluginsLocation);

	if ( strlen(szEmmaInstallLocation) > 0 )
	{
		_trace(szEmmaInstallLocation,"emma install location");

		// if there is no backslash at the end, add it
		if ( szEmmaInstallLocation[ strlen(szEmmaInstallLocation) - 1 ] != '\\' )
		{
			strcat(szEmmaInstallLocation,"\\");
		}
		strcat(szEmmaInstallLocation,"npemma.dll");

		if ( strlen(szFirefoxPluginsLocation) > 0 )
		{
			_trace(szFirefoxPluginsLocation,"firefox plugins location");
			_copyFileToLocation(szEmmaInstallLocation,szFirefoxPluginsLocation);
		}

		if ( strlen(szManyonePluginsLocation) > 0 )
		{
			_trace(szManyonePluginsLocation,"manyone plugins location");
			_copyFileToLocation(szEmmaInstallLocation,szManyonePluginsLocation);
		}
	}

	return ERROR_SUCCESS;
}

int UninstallEmmaPlugin()
{
	char szEmmaInstallLocation[MAXPATH] = "";
	char szFirefoxPluginsLocation[MAXPATH] = "";
	char szManyonePluginsLocation[MAXPATH] = "";

	_getAllInstallLocations(szEmmaInstallLocation,szFirefoxPluginsLocation,szManyonePluginsLocation);

	if ( strlen(szEmmaInstallLocation) > 0 )
	{
		_trace(szEmmaInstallLocation,"emma install location");

		if ( strlen(szFirefoxPluginsLocation) > 0 )
		{
			// if there is no backslash at the end, add it
			if ( szFirefoxPluginsLocation[ strlen(szFirefoxPluginsLocation) - 1 ] != '\\' )
			{
				strcat(szFirefoxPluginsLocation,"\\");
			}
			strcat(szFirefoxPluginsLocation,"npemma.dll");
			_trace(szFirefoxPluginsLocation,"firefox plugins location");
			_removeFile(szFirefoxPluginsLocation);
		}

		if ( strlen(szManyonePluginsLocation) > 0 )
		{
			// if there is no backslash at the end, add it
			if ( szManyonePluginsLocation[ strlen(szManyonePluginsLocation) - 1 ] != '\\' )
			{
				strcat(szManyonePluginsLocation,"\\");
			}
			strcat(szManyonePluginsLocation,"npemma.dll");
			_trace(szManyonePluginsLocation,"manyone plugins location");
			_removeFile(szManyonePluginsLocation);
		}
	}

	return ERROR_SUCCESS;
}
