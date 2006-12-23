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

#include <string>
#include <stdarg.h>
#include "FusionVector.h"

namespace Fusion {

//////////////////////////////////////////////////////////////////////////////
//
//  Class: String
//
//  Class for UTF8 string manipulation and conversion between UTF8 and Unicode
//
//////////////////////////////////////////////////////////////////////////////

class String : public std::basic_string<char> {
public:

	/*FUSION_EXPORT*/ String()		{ }
	/*FUSION_EXPORT*/ String(const String& str) : std::basic_string<char>(str) { }
	/*FUSION_EXPORT*/ String(const char* str, int32_t n = -1)
	{
		if (str == NULL)
			assign("");
		else if (n < 0)
			assign(str);
		else
			assign(str, n);
	}
	FUSION_EXPORT String(const UString& str);
    FUSION_EXPORT String(double num, const char *format = NULL);

	/*FUSION_EXPORT*/ ~String() { }

    /*FUSION_EXPORT*/ int				getLength() const	{ return (int)size(); }
    /*FUSION_EXPORT*/ const char*		getString() const	{ return data(); }

	/*FUSION_EXPORT*/ bool			isEmpty() const		{ return getString()[0] == '\0'; }

    /*FUSION_EXPORT*/ operator const char *() const		{ return getString(); }
    /*FUSION_EXPORT*/ operator double() const				{ return toDouble(); }
    /*FUSION_EXPORT*/ operator int32_t() const			{ return toInt32(); }
    /*FUSION_EXPORT*/ operator uint32_t() const			{ return toUInt32(); }

	/*FUSION_EXPORT*/ double		toDouble() const
	{ uint32_t next; return toDouble(next); }

	FUSION_EXPORT double		toDouble(uint32_t& next) const;

	/*FUSION_EXPORT*/ int32_t		toInt32(uint32_t radix = 0) const
	{ uint32_t next; return toInt32(next, radix); }

	FUSION_EXPORT int32_t		toInt32(uint32_t& next, uint32_t radix = 0) const;

	/*FUSION_EXPORT*/ uint32_t	toUInt32(uint32_t radix = 0) const
	{ uint32_t next; return toUInt32(next, radix); }

	FUSION_EXPORT uint32_t	toUInt32(uint32_t& next, uint32_t radix = 0) const;

	FUSION_EXPORT static bool toLegalNumber(const char* s, double& num);
	FUSION_EXPORT static bool toLegalInt32(const char* s, int32_t& num);

	/*FUSION_EXPORT*/ String &		operator =(const String& str)
	{
		using namespace std;
		basic_string<char>::operator =(str);
		return *this;
	}

	/*FUSION_EXPORT*/ String &		operator =(const std::basic_string<char>& str)
	{
		using namespace std;
		basic_string<char>::operator =(str);
		return *this;
	}
	
	/*FUSION_EXPORT*/ String &		operator =(const char* str)
	{
		using namespace std;
		basic_string<char>::operator =(str ? str : "");
		return *this;
	}

    /*FUSION_EXPORT*/ String &		operator =(double d)
	{
		String s(d);
		*this = s;
		return *this;
	}

    /*FUSION_EXPORT*/ String &		operator +=(const String& str)
	{
		using namespace std;
		basic_string<char>::operator +=(str);
		return *this;
	}

    /*FUSION_EXPORT*/ String &		operator +=(const char* str)
	{
		using namespace std;
		basic_string<char>::operator +=(str);
		return *this;
	}

	/*FUSION_EXPORT*/ String&			append(char c)
	{
		using namespace std;
		basic_string<char>::operator +=(c);
		return *this;
	}

    /*FUSION_EXPORT*/ char	operator [](int i) const
    {
		using namespace std;
		return basic_string<char>::operator [](i);
	}

    /*FUSION_EXPORT*/ char	operator [](uint32_t i) const
    {
		using namespace std;
		return basic_string<char>::operator [](i);
	}

	/*FUSION_EXPORT*/ friend bool operator ==(const String &str, const char *s)			{ return s ? (str.compare(s) == 0) : false; }
	/*FUSION_EXPORT*/ friend bool operator ==(const char *s, const String &str)			{ return s ? (str.compare(s) == 0) : false; }
    /*FUSION_EXPORT*/ friend bool operator ==(const String &str1, const String &str2)	{ return str1.compare(str2.getString()) == 0; }

	/*FUSION_EXPORT*/ friend bool operator !=(const String &str, const char *s)			{ return s ? (str.compare(s) != 0) : true; }
	/*FUSION_EXPORT*/ friend bool operator !=(const char *s, const String &str)			{ return s ? (str.compare(s) != 0) : true; }
    /*FUSION_EXPORT*/ friend bool operator !=(const String &str1, const String &str2)	{ return str1.compare(str2.getString()) != 0; }

	/*FUSION_EXPORT*/ friend bool operator <(const String &str, const char *s)			{ return s ? (str.compare(s) < 0) : false; }
	/*FUSION_EXPORT*/ friend bool operator <(const char *s, const String &str)			{ return s ? (str.compare(s) > 0) : true; }
    /*FUSION_EXPORT*/ friend bool operator <(const String &str1, const String &str2)	{ return str1.compare(str2.getString()) < 0; }

	/*FUSION_EXPORT*/ friend bool operator <=(const String &str, const char *s)			{ return s ? (str.compare(s) <= 0) : false; }
	/*FUSION_EXPORT*/ friend bool operator <=(const char *s, const String &str)			{ return s ? (str.compare(s) >= 0) : true; }
    /*FUSION_EXPORT*/ friend bool operator <=(const String &str1, const String &str2)	{ return str1.compare(str2.getString()) <= 0; }

	/*FUSION_EXPORT*/ friend bool operator >(const String &str, const char *s)			{ return s ? (str.compare(s) > 0) : true; }
	/*FUSION_EXPORT*/ friend bool operator >(const char *s, const String &str)			{ return s ? (str.compare(s) < 0) : false; }
    /*FUSION_EXPORT*/ friend bool operator >(const String &str1, const String &str2)	{ return str1.compare(str2.getString()) > 0; }

	/*FUSION_EXPORT*/ friend bool operator >=(const String &str, const char *s)			{ return s ? (str.compare(s) >= 0) : true; }
	/*FUSION_EXPORT*/ friend bool operator >=(const char *s, const String &str)			{ return s ? (str.compare(s) <= 0) : false; }
    /*FUSION_EXPORT*/ friend bool operator >=(const String &str1, const String &str2)	{ return str1.compare(str2.getString()) >= 0; }

    // Deletes the characters from startChar to endChar, inclusive,
    // from the string. If endChar is -1 (the default), all characters
    // from startChar until the end are deleted.
    /*FUSION_EXPORT*/ void		deleteSubString(int startChar, int endChar = -1)
	{
		std::basic_string<char>::replace(startChar, endChar, "");
	}

	// replace all occurances of 'from' to 'to' within given range
	FUSION_EXPORT String	replace(const String& from, const String& to, int32_t first = -1, int32_t last = -1);

    // Returns new string representing sub-string from startChar to
    // endChar, inclusive. If endChar is -1 (the default), the
    // sub-string from startChar until the end is returned.
    FUSION_EXPORT String	getSubString(int startChar, int endChar = -1) const;

	// perform simple filename resolution
    FUSION_EXPORT String	resolveFileName(const String& fileBase) const;
	FUSION_EXPORT String	getFileBase() const;
	FUSION_EXPORT String	getFileTail() const;	

	FUSION_EXPORT bool		isspace(uint32_t index) const;
	FUSION_EXPORT String	tolower() const;
	FUSION_EXPORT String	toupper() const;
	FUSION_EXPORT int32_t		first(const String& str) const;
	FUSION_EXPORT int32_t		first(int c) const;
	FUSION_EXPORT int32_t		last(int c) const;

	// utility functions to do Javascript String-like functions
	FUSION_EXPORT static String			join(const Vector<String>& array, const String& sep=String(","));
	FUSION_EXPORT const Vector<String>&	split(const String& sep, Vector<String>& array) const;

	FUSION_EXPORT static String format(const char* fmt, ...);
	FUSION_EXPORT static String vformat(const char* fmt, va_list args);
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: UString
//
//  Unicode string used for converted between unicode and UTF8
//
//////////////////////////////////////////////////////////////////////////////

class UString : public std::basic_string<wchar_t> {
  public:
    /*FUSION_EXPORT*/ UString()				{ }
	/*FUSION_EXPORT*/ UString(const wchar_t* str, int32_t n = -1)
	{
		if (str == NULL)
			assign(L"");
		else if (n < 0)
			assign(str);
		else
			assign(str, n);
	}
	/*FUSION_EXPORT*/ UString(const UString &str) : std::basic_string<wchar_t>(str)	{ }

    FUSION_EXPORT UString(const String& str);

	/*FUSION_EXPORT*/ virtual ~UString() { }

    /*FUSION_EXPORT*/ int				getLength() const	{ return (int)size(); }
    /*FUSION_EXPORT*/ const wchar_t *	getString() const	{ return data(); }

    /*FUSION_EXPORT*/ operator const wchar_t *() const	{ return getString(); }

    /*FUSION_EXPORT*/ UString &		operator =(const UString& str)
	{
		using namespace std;
		wstring::operator =(str);
		return *this;
	}

    /*FUSION_EXPORT*/ UString &		operator =(const wchar_t* str)
	{
		using namespace std;
		wstring::operator =(str ? str : L"");
		return *this;
	}

    /*FUSION_EXPORT*/ UString &		operator =(double d)
	{
		UString s(d);
		*this = s;
		return *this;
	}

    /*FUSION_EXPORT*/ UString &		operator +=(const UString& str)
	{
		using namespace std;
		wstring::operator +=(str);
		return *this;
	}

    /*FUSION_EXPORT*/ UString &		operator +=(const wchar_t* str)
	{
		using namespace std;
		wstring::operator +=(str);
		return *this;
	}

	/*FUSION_EXPORT*/ UString&			append(wchar_t c)
	{
		using namespace std;
		wstring::operator +=(c);
		return *this;
	}

    /*FUSION_EXPORT*/ wchar_t	operator [](int i) const
    {
		using namespace std;
		return wstring::operator [](i);
	}

    /*FUSION_EXPORT*/ wchar_t	operator [](uint32_t i) const
    {
		using namespace std;
		return wstring::operator [](i);
	}

    /*FUSION_EXPORT*/ bool		   isEmpty() const { return empty(); }

	/*FUSION_EXPORT*/ friend bool operator ==(const UString &str, const wchar_t *s)		{ return s ? (str.compare(s) == 0) : false; }
	/*FUSION_EXPORT*/ friend bool operator ==(const wchar_t *s, const UString &str)		{ return s ? (str.compare(s) == 0) : false; }
    /*FUSION_EXPORT*/ friend bool operator ==(const UString &str1, const UString &str2)		{ return str1.compare(str2.getString()) == 0; }

	/*FUSION_EXPORT*/ friend bool operator !=(const UString &str, const wchar_t *s)		{ return s ? (str.compare(s) != 0) : true; }
	/*FUSION_EXPORT*/ friend bool operator !=(const wchar_t *s, const UString &str)		{ return s ? (str.compare(s) != 0) : true; }
    /*FUSION_EXPORT*/ friend bool operator !=(const UString &str1, const UString &str2)		{ return str1.compare(str2.getString()) != 0; }

	/*FUSION_EXPORT*/ friend bool operator <(const UString &str, const wchar_t *s)			{ return s ? (str.compare(s) < 0) : false; }
	/*FUSION_EXPORT*/ friend bool operator <(const wchar_t *s, const UString &str)			{ return s ? (str.compare(s) > 0) : true; }
    /*FUSION_EXPORT*/ friend bool operator <(const UString &str1, const UString &str2)		{ return str1.compare(str2.getString()) < 0; }

	/*FUSION_EXPORT*/ friend bool operator <=(const UString &str, const wchar_t *s)		{ return s ? (str.compare(s) <= 0) : false; }
	/*FUSION_EXPORT*/ friend bool operator <=(const wchar_t *s, const UString &str)		{ return s ? (str.compare(s) >= 0) : true; }
    /*FUSION_EXPORT*/ friend bool operator <=(const UString &str1, const UString &str2)		{ return str1.compare(str2.getString()) <= 0; }

	/*FUSION_EXPORT*/ friend bool operator >(const UString &str, const wchar_t *s)			{ return s ? (str.compare(s) > 0) : true; }
	/*FUSION_EXPORT*/ friend bool operator >(const wchar_t *s, const UString &str)			{ return s ? (str.compare(s) < 0) : false; }
    /*FUSION_EXPORT*/ friend bool operator >(const UString &str1, const UString &str2)		{ return str1.compare(str2.getString()) > 0; }

	/*FUSION_EXPORT*/ friend bool operator >=(const UString &str, const wchar_t *s)		{ return s ? (str.compare(s) >= 0) : true; }
	/*FUSION_EXPORT*/ friend bool operator >=(const wchar_t *s, const UString &str)		{ return s ? (str.compare(s) <= 0) : false; }
    /*FUSION_EXPORT*/ friend bool operator >=(const UString &str1, const UString &str2)		{ return str1.compare(str2.getString()) >= 0; }

	/*FUSION_EXPORT*/ static int scompare(const wchar_t* s1, const wchar_t* s2)
	{
		while(*s1 && *s2) {
			if (*s1 < *s2) {
				return -1;
			}
			if (*s1++ > *s2++)
				return 1;
		}
		if (*s1) {
			return 1;
		}
		if (*s2) {
			return -1;
		}
		return 0;
	}
	/*FUSION_EXPORT*/ static int slength(const wchar_t* s)
	{
		int n = 0;
		while (*s++) {
			++n;
		}
		return n;
	}
	/*FUSION_EXPORT*/ static wchar_t* scopy(const wchar_t* s)
	{
		int n = slength(s)+1;
		wchar_t* news = new wchar_t[n];
		memcpy(news, s, sizeof(wchar_t)*n);
		return news;
	}
};

}
