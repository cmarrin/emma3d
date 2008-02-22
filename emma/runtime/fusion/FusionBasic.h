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
		static bool					showFileDialog(String& name, const char** filter);
		static int					showMessageDialog(bool alert, const String& title, const String& message);
		
		static String				getLuaPath();
		static String				getLuaNativePath();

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
		static String				getAppResourcesPath();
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
