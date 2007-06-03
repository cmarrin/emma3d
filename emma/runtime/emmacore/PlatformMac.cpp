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

#include "Platform.h"

using namespace Fusion;

void
Platform::getFontNames(Vector<String> names)
{
	ATSFontIterator it;
	ATSFontIteratorCreate(kATSFontContextGlobal, NULL, NULL, kATSOptionFlagsUnRestrictedScope, &it);
	ATSFontRef fontRef;
	
	while (ATSFontIteratorNext(it, &fontRef) == noErr) {
		CFStringRef stringRef;
		ATSFontGetName(fontRef, kATSOptionFlagsDefault, &stringRef);
		char str[256];
		CFStringGetCString(stringRef, str, 255, kCFStringEncodingUTF8);
		names.append(str);
		CFRelease(stringRef);
	}
	
	ATSFontIteratorRelease(&it);
}

void
Platform::getPathsFromFontName(const Fusion::String& name, Fusion::Vector<Fusion::String>& paths)
{
    CFStringRef cf_fontName = CFStringCreateWithCString( NULL, name.getString(), kCFStringEncodingMacRoman );
    ATSFontRef ats_font_id = ATSFontFindFromName(cf_fontName, kATSOptionFlagsUnRestrictedScope );
									   
	FSSpec fsspec;
	ATSFontGetFileSpecification(ats_font_id, &fsspec );
	FSRef fsref;
	FSpMakeFSRef(&fsspec, &fsref);
	UInt8 path[256];
	FSRefMakePath(&fsref, path, 255);
	paths.append((char*) path);
}

