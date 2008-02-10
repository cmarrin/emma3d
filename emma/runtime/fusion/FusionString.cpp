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


#include <errno.h>
#include <cstdarg>

#include "Fusion.h"
#include "FusionString.h"
#include "FusionVector.h"

using namespace Fusion;

extern bool _vformat(String& s, const char* fmt, va_list args);

// Adapted from Mozilla Javascript implementation
static int32_t
_getNumUnicodeChars(const char* str, int32_t size)
{
	int32_t len = 0;

	for (int32_t n = 0; *str != '\0'; ) {
		if ((uint8_t) *str <= 0x7f) {
			++str;
			n++;
			++len;
		}
		else if ((*str & 0xe0) == 0xc0) {
			// 2 byte sequence. Ignore first char if invalid
			if ((str[1] & 0xc0) == 0x80) {
				// this is a valid 2nd char
				++len;
				str += 2;
				n += 2;
			}
			else {
				str++;
				n++;
			}
		}
		else if ((*str & 0xf0) == 0xe0) {
			// 3 byte sequence. Ignore first char if invalid
			if ((str[1] & 0xc0) == 0x80 && (str[2] & 0xc0) == 0x80) {
				// this is a valid 2nd and 3rd char
				++len;
				str += 3;
				n += 3;
			}
			else {
				str++;
				n++;
			}
		}
		else if ((*str & 0xf8) == 0xf0) {
			// 4 byte sequence. Ignore first char if invalid
			if ((str[1] & 0xc0) == 0x80 && (str[2] & 0xc0) == 0x80 && (str[3] & 0xc0) == 0x80) {
				// valid 2nd, 3rd and 4th char
				++len;
				str += 4;
				n += 4;
			}
			else {
				str++;
				n++;
			}
		}
		else {
			// ignore, not a start sequence
			str++;
			n++;
		}

		if (size >= 0 && n >= size)
			break;
	}

	return len;
}

static int32_t
_getNumUTF8Chars(const wchar_t* str, int32_t size)
{
	int32_t len = 0;
	for (int32_t n =0; *str != 0; ++str, ++n) {
		if (*str < 0x80)
			len++;
		else if (*str < 0x800)
			len += 2;
		else
			len += 3;

		if (size >= 0 && n >= size)
			break;
	}

	return len;
}

static void
_utf8ToUnicode(wchar_t* unicodeBuffer, const char* utf8Buffer, int32_t size)
{
	// assumes the unicodeBuffer is big enough
    uint32_t ucs4Char;
	char nextChar;

	while (1) {
		ucs4Char = *utf8Buffer++;
		if (ucs4Char == 0 || (size >= 0 && --size <= 0))
			break;
		if (ucs4Char <= 0x7f)
			*unicodeBuffer++ = (wchar_t) ucs4Char;
		else if ((ucs4Char & 0xe0) == 0xc0) {
			// 2 byte sequence
			nextChar = *utf8Buffer++;
			if (ucs4Char == 0 || (size >= 0 && --size <= 0))
				break;
			if ((nextChar & 0xc0) == 0x80)
				*unicodeBuffer++ = (wchar_t) (((ucs4Char & 0x1f) << 6) | (nextChar & 0x3f));
		}
		else if ((ucs4Char & 0xf0) == 0xe0) {
			// 3 byte sequence
			nextChar = *utf8Buffer++;
			if (ucs4Char == 0 || (size >= 0 && --size <= 0))
				break;
			if ((nextChar & 0xc0) == 0x80)
				ucs4Char = (wchar_t) (((ucs4Char & 0x0f) << 12) | ((nextChar & 0x3f) << 6));
			nextChar = *utf8Buffer++;
			if (ucs4Char == 0 || (size >= 0 && --size <= 0))
				break;
			if ((nextChar & 0xc0) == 0x80)
				*unicodeBuffer++ |= nextChar & 0x3f;
		}
		else {
			// must be a 4 byte sequence
			// 3 byte sequence
			nextChar = *utf8Buffer++;
			if (ucs4Char == 0 || (size >= 0 && --size <= 0))
				break;
			if ((nextChar & 0xc0) == 0x80)
				ucs4Char = (wchar_t) (((ucs4Char & 0x07) << 18) | ((nextChar & 0x3f) << 12));
			nextChar = *utf8Buffer++;
			if (ucs4Char == 0 || (size >= 0 && --size <= 0))
				break;
			if ((nextChar & 0xc0) == 0x80)
				ucs4Char |= (nextChar & 0x3f) << 6;
			nextChar = *utf8Buffer++;
			if (ucs4Char == 0 || (size >= 0 && --size <= 0))
				break;
			if ((nextChar & 0xc0) == 0x80)
				*unicodeBuffer++ |= nextChar & 0x3f;
		}
	}

	*unicodeBuffer = 0;
}

static void
_unicodeToUTF8(char* utf8Buffer, const wchar_t* unicodeBuffer, int32_t size)
{
	// assumes the UTF8 buffer is big enough
	while (1) {
		uint32_t ucs4Char = *unicodeBuffer++;
		if (ucs4Char == 0 || (size >= 0 && --size <= 0))
			break;

		if (ucs4Char <= 0x7FFFFFFF) {
			if (ucs4Char < 0x80) {
				*utf8Buffer++ = (char) ucs4Char;
			} else {
				int i;
				uint32_t a = ucs4Char >> 11;
				int32_t utf8Length = 2;
				while (a) {
					a >>= 5;
					utf8Length++;
				}
				i = utf8Length;
				while (--i) {
					utf8Buffer[i] = (char) ((ucs4Char & 0x3F) | 0x80);
					ucs4Char >>= 6;
				}
				*utf8Buffer = (char) (0x100 - (1 << (8-utf8Length)) + ucs4Char);
				utf8Buffer += utf8Length;
			}
		}
	}

	*utf8Buffer = '\0';
}

String::String(const UString& str)
{
	// convert to utf8
	int32_t len = _getNumUTF8Chars(str.getString(), -1);
	char* s = new char[len+1];
	_unicodeToUTF8(s, str.getString(), -1);
	*this = s;
	delete s;
}

String::String(double num, const char *fmt)
{
	if (IS_NAN(num))
		*this = "NaN";
	else if (num == M_INF)
		*this = "Infinity";
	else if (num == -M_INF)
		*this = "-Infinity";
	else if (fmt == NULL)
		*this = format("%.12g", num);
	else 
		*this = format(fmt, num);
}

double
String::toDouble(uint32_t& next) const
{
	char* endptr;
	double num = strtod(getString(), &endptr);
	next = (uint32_t) (endptr-getString());
	if (errno == ERANGE || num == HUGE_VAL || num == -HUGE_VAL)
		num = M_NAN;

	return num;
}

int32_t
String::toInt32(uint32_t& next, uint32_t radix) const
{
	char* endptr;
	int32_t num = strtol(getString(), &endptr, radix);
	next = (uint32_t) (endptr-getString());
	return num;
}

uint32_t
String::toUInt32(uint32_t& next, uint32_t radix) const
{
	char* endptr;
	int32_t num = strtoul(getString(), &endptr, radix);
	next = (uint32_t) (endptr-getString());
	return num;
}

bool
String::toLegalNumber(const char* s, double& num)
{
	char* endptr;
	double _num = strtod(s, &endptr);
	while(*endptr != '\0') {
		if (!::isspace(*endptr++))
			return false;
	}
	num = _num;
	return true;
}

bool
String::toLegalInt32(const char* s, int32_t& num)
{
	char* endptr;
	int32_t _num = (int32_t) strtol(s, &endptr, 0);
	while(*endptr != '\0') {
		if (!::isspace(*endptr++))
			return false;
	}
	num = _num;
	return true;
}

String
String::getSubString(int start, int end) const
{
	// if params are negative, it means "from the end - 1".
	// The reason for the -1 is so that sending -1 means "the
	// last char".
	int		l = getLength();

	// negative numbers mean "from the end". Where -1 means the
	// end of the string (one past the last char)
	if (start < 0) {
		start += l+1;
		if (start < 0)
			start = 0;
	}
	else if (start > l)
		start = l;

	if (end < 0) {
		end += l;
		if (end < 0)
			end = -1;
	}
	else if (end > l)
		end = l;

	// At this point start should be less than or equal to end, positive and
	// indexing into the string for the substr call below.  If not, return the
	// empty string.
	if ( end < start ) {
		return String();
	}
	
	return String(substr(start, end-start+1).data());
}
//
// Deletes the specified characters from the string. If endChar is
// -1 (the default), all characters from startChar until the end
// are deleted.
//


String 
String::format(const char* fmt, ...)
{
	va_list args;
	va_start(args, fmt);
	String s = vformat(fmt, args);
	va_end(args);
	return s;
}

String
String::vformat(const char* fmt, va_list args)
{
	String s;
	_vformat(s, fmt, args);
	return s;
}

String
String::resolveFileName(const String& fileBase) const
{
	if (isEmpty() && fileBase.isEmpty())
		return String();

	String path, temp;

	if (first(':') == -1 && getString()[0] != '\\' && getString()[0] != '/') {
		// relative file name, prepend the fileBase
		path = fileBase;

		// add a slash if no filebase and not already one
		if (!fileBase.isEmpty() && fileBase.getSubString(-2) != "/" && fileBase.getSubString(-2) != "\\") {
			path += "/";
		}
		path += getString();
	}
	else {
		// absolute path
		path = getString();
	}

	// convert back slashes to slashes
	int32_t next = 0;

	for ( ; ; ) {
		int32_t i = path.getSubString(next).first('\\');
		if (i < 0)
			break;

		if ( 0 == i )
		{
			// first character was back slash
			path.at(0) = '/';
			next = 1;
			continue;
		}

		next += i;
		path.at(next) = '/';

		//temp = path.getSubString(0,next-1);
		//temp += L"/";
		//temp += path.getSubString(next+1);
		//path = temp;
	}

	// '/./' to '/'
	for ( ; ; ) {
		int32_t i = path.first("/./");
		if (i < 0)
			break;

		temp = path.getSubString(0,i);
		temp += path.getSubString(i+3);
		path = temp;
	}

	// '/???/../' to '/'
	// this breaks when the string has ../../ 
	for ( ; ; ) {
		int32_t i = path.first("/../");
		if (i < 0)
			break;

		if ( i>=2 && path[(int)(i-1)]=='.' && path[(int)(i-2)]=='.' )
		{
			// do not touch, it is ../..
			break;
		}

		// find previous directory and delete it, too
		int32_t prev = path.getSubString(0, i-2).last('/');
		if (prev >= 0)
			temp = path.getSubString(0,prev);
		temp += path.getSubString(i+4);
		path = temp;
	}
	return path;
}

String
String::getFileBase() const
{
	int32_t i = last('/');
	if (i < 0)
		return "";
	return getSubString(0, i);
}

String
String::getFileTail() const
{
	int32_t i = last('/');
	if (i < 0)
		return "";
	return getSubString(i+1);
}

bool
String::isspace(uint32_t index) const
{
	return ::isspace((*this)[index]) != 0;
}

String
String::tolower() const
{
	char* s = _strdup(getString());
	for (char* p = s; *p != 0; ++p)
		*p = ::tolower(*p);

	String us(s);
	free(s);
	return us;
}

String
String::toupper() const
{
	char* s = _strdup(getString());
	for (char* p = s; *p != 0; ++p)
		*p = ::toupper(*p);

	String us(s);
	free(s);
	return us;
}

int32_t
String::first(const String& str) const
{
	const char* found = ::strstr(getString(), str.getString());
	return found ? ((int32_t) (found-getString())) : -1;
}

int32_t
String::first(int c) const
{
	if (c == 0)
		return -1;

	// c is a unicode char. Convert it to UTF8. If it 
	// is a single byte, use strchr, otherwise use strstr
	wchar_t s[2];
	s[0] = c;
	s[1] = '\0';
	String us(UString(s).getString());

	if (us.getString()[1] == '\0') {
		const char* found = strchr(getString(), c);
		return found ? ((int32_t) (found-getString())) : -1;
	}

	const char* found = strstr(getString(), us.getString());
	return found ? ((int32_t) (found-getString())) : -1;
}

int32_t
String::last(int c) const
{
	if (c == 0)
		return -1;

	// c is a unicode char. Convert it to a UTF8 sequence. If it is 
	// a single byte, use the fast strrchr, otherwise search from
	// the start of the string until you find the last occurance.
	wchar_t s[2];
	s[0] = c;
	s[1] = '\0';
	String us(UString(s).getString());

	if (us.getString()[1] == '\0') {
		// do it the fast way
		const char* found = strrchr(getString(), c);
		return found ? ((int32_t) (found-getString())) : -1;
	}

	// do it the slow way
	const char* last = NULL;

	while(true) {
		const char* next = strstr(getString(), us.getString());
		if (next == NULL) {
			return last ? ((int32_t) (last-getString())) : -1;
		}

		last = next;
	}
}

String
String::join(const Vector<String>& array, const String& sep)
{
	// create a new string which is each element of array separated by sep
	if (array.getNum() == 0)
		return String();

	String s = array[0];
	for (uint32_t i = 1; i < array.getNum(); ++i) {
		s += sep;
		s += array[i];
	}

	return s;
}

const Vector<String>&
String::split(const String& sep, Vector<String>& array) const
{
	// split this by sep and place elements into array
	String rem(*this);
	for ( ; ; ) {
		int32_t next = rem.first(sep);
		if (next < 0) {
			array.append(rem);
			return array;
		}

		if (next == 0)
			array.append(String());
		else
			array.append(rem.getSubString(0, next-1));
		rem = rem.getSubString(next+sep.getLength());
	}

	return array;
}

String
String::replace(const String& from, const String& to, int32_t first, int32_t last)
{
	if (first < 0)
		first = 0;

	if (last < 0)
		last = getLength();

	String s;

	while (1) {
		const char* fnd = strstr(getString()+first, from.getString());
		if (fnd == NULL || fnd - getString() > last)
			break;

		s += getSubString(first, ((int32_t) (fnd - getString())) - 1);
		s += to;
		first = ((int32_t) (fnd - getString())) + from.getLength();
	}

	s += getSubString(first);
	return s;
}

UString::UString(const String& str)
{
	// convert to unicode
	int32_t len = _getNumUnicodeChars(str.getString(), -1);
	wchar_t* ws = new wchar_t[len+1];
	_utf8ToUnicode(ws, str.getString(), -1);
	*this = ws;
	delete ws;
}

