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
#pragma once

#include "Fusion.h"
#include "FusionString.h"

// This file should be included only by files that will use 
// Fusion::Basic module's services

extern "C" {
extern size_t b64_pton(const char* src, unsigned char* target, size_t targsize);
}

namespace Fusion {
	class FUSION_EXPORT Basic {
	public:
		static void					finalize();
		static bool					openFileDialog(String& name, const char** filter);

		static void print(const char* str);

		// some system interface functions
		static void					setenv(const String& var, const String& str);
		static String				getenv(const String& var);
		static bool					isenv(const String& var);
		static String				getcwd();
		static bool					setcwd(const String& path);
		static void					sleep(int ms); // allow 0 (short) to 4000 (4 sec)
		static double				getTime();

		static String				getUserPath();
		static String				getSystemFontPath();
		static String				getAppPath();
		static String				getSharedLibrarySuffix();
		
		static String				getResourcePath(const String& key, const String& name);

		static String				getHTTPProxy(const String& url);

		static int32_t				searchDirectory(Vector<String> &files,
											const String        &rootDirectory,
											const String        &extension,
											bool                    searchSubdirectories = true);

		// read a registry value
		static String				getRegistryValue(const String& key, const String& name);
		
		static int32_t				decodeBase64(const char* s, uint8_t* buf, size_t bufsize)
		{
			return (int32_t) b64_pton(s, buf, bufsize);
		}
	};

} // end namespace Emma
