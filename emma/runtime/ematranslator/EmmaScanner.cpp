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

#include <cmath>
#include "EmmaScanner.h"
#include "EmmaParser.h"

using namespace Emma;
using namespace Fusion;

OrderedArray<String,int> Scanner::mygKeywords;

void
Scanner::_buildKeywords()
{
	mygKeywords.insert("DEF",		K_DEF);
	mygKeywords.insert("USE",		K_USE_IS_INVALID);
	mygKeywords.insert("PROTO",		K_PROTO);
	mygKeywords.insert("TO",		K_TO);
	mygKeywords.insert("FROM",		K_FROM);
	mygKeywords.insert("ROUTE",		K_ROUTE);
	mygKeywords.insert("field",		K_FIELD);
	mygKeywords.insert("eventOut",	K_EVENTOUT);
	mygKeywords.insert("function",	K_FUNCTION);
	mygKeywords.insert("EXPOSE",	K_EXPOSE);
	mygKeywords.insert("DO",		K_DO);
	mygKeywords.insert("true",		K_TRUE);
	mygKeywords.insert("false",		K_FALSE);
	mygKeywords.insert("NULL",		K_NULL);
	mygKeywords.insert("private",	K_PRIVATE);
	mygKeywords.insert("shared",	K_SHARED);
}

int
Scanner::scan(YYSTYPE *lval)
{
    myLVal = lval;

	if (myParseHeader) {
		myParseHeader = false;
		return scanStart();
	}

	return scanToken();
}

bool
Scanner::_scanForClosingChar(int start, int end, String& s, bool islua)
{
	// remember current line number in case of an error
	uint32_t lineNumber = getLineNumber();

	while (1) {
		int c = getC();
		if (c == EOF) {
			String s = String::format("no closing '%c' for text starting at line %d", end, lineNumber);
			myParser->logError(s.getString());
			return false;
		}

		if (c == end) {
			ungetC(c);
			break;
		}

		if (c == start) {
			s.append(c);

			if (_scanForClosingChar(start, end, s, islua)) {
				c = getC();
				assert(c == end);
				s.append(c);
				continue;
			}
			else return false;
		}

		// check for comments (assume islua true for now)
		bool issingle;
		bool cstyle;
		bool comment = false;

		if (c == '-') {
			s.append(c);
			c = getC();
			if (c == EOF)
				continue;

			if (c == '-') {
				// we have a Lua comment, see if it is multiline
				// for now we only handle "]]" as a multiline comment
				issingle = true;
				cstyle = false;
				comment = true;

				s.append(c);
				c = getC();
				if (c == EOF)
					continue;

				if (c == '[') {
					s.append(c);
					c = getC();
					if (c == EOF)
						continue;
					if (c == '[') {
						// it is multiline
						s.append(c);
						issingle = false;
					}
					else {
						ungetC(c);
					}
				}
				else {
					ungetC(c);
				}
			}
		}
		else if (c == '/') {
			c = getC();
			if (c == EOF)
				continue;
			if (c == '/') {
				// single line C comment
				issingle = true;
				cstyle = true;
				comment = true;
			}
			else if (c == '*') {
				// multiline C comment
				issingle = false;
				cstyle = true;
				comment = true;
			}
			else {
				ungetC(c);
				c = '/';
			}
		}

		if (comment) {
			if (cstyle) {
				// convert cstyle comments to lua comments
				s.append('-');
				s.append('-');
				if (!issingle) {
					s.append('[');
					s.append('[');
				}
			}

			if (issingle) {
				skipToEOL(&s);
			}
			else {
				skipToEndComment(cstyle, &s);
			}

			if (!issingle) {
				// add ending comment
				s.append(']');
				s.append(']');
			}

			continue;
		}

		s.append(c);

		switch(c) {
			case '\'':
				if (!scanString('\'', true))
					return false;
				s += &(myString[0]);
				s.append('\'');
				break;
			case '"':
				if (!scanString('"', true))
					return false;
				s += &(myString[0]);
				s.append('"');
				break;
			case '\n':
				++myLineNumber;
				break;
			case '[':
				{
					// see if this is a Lua string
					int cc = getC();
					if (cc == '[') {
						s.append(cc);
						if (!scanLuaString(true))
							return false;
						s += &(myString[0]);
						s.append(']');
						s.append(']');
					}
					else {
						ungetC(cc);
					}
					break;
				}
		}
	}
	return true;
}

bool
Scanner::scanBlock(int start, int end, String& s, bool islua)
{
	// scan for c, recursively handling matching pairs
	if (!_scanForClosingChar(start, end, s, islua))
		return false;
	return true;
}

int
Scanner::scanStart()
{
	// check for #Emma
	if (getC() != '#' || getC() != 'E' || getC() != 'm' || getC() != 'm' || 
							getC() != 'a' || getC() != ' ' || getC() != 'V') {
		myParser->logError("expected '#Emma V'");
		return -1;
	}

	// check for version number
	if (scanNumber() != NUMBER) {
		myParser->logError("invalid version number");
		return -1;
	}

	// valid version, myLVal->num has the version
	// check for utf8
	if (getC() != ' ' || getC() != 'u' || getC() != 't' || getC() != 'f' || getC() != '8') {
		myParser->logError("expected 'utf8'");
		return -1;
	}
		
	skipToEOL(NULL);
	return EMMA_VERSION;
}

int
Scanner::scanToken()
{
    while (1) {
		skipSpace();
		
		int c = getC();
		
		if (c == '/') {
			// comment or a slash
			c = getC();
			if (c == '*')
				skipToEndComment(true, NULL);
			else if (c == '/')
				skipToEOL(NULL);
			else {
				ungetC(c);
				return '/';
			}
		}
		else if (c == '\'') {
			// single quote string
			if (!scanString('\'', false))
				return -1;
			myLVal->string = new String((myString.getNum() > 0) ? ((char *) &(myString[0])) : (char *)"");
			return STRING;
		}
		else if (c == '"') {
			// double quote string
			if (!scanString('"', false))
				return -1;
			myLVal->string = new String((myString.getNum() > 0) ? ((char *) &(myString[0])) : (char *)"");
			return STRING;
		}
		else if (c == '.') {
			// might be ellipsis
			c = getC();
			if (c == '.') {
				c = getC();
				if (c == '.') {
					return K_ELLIPSIS;
				}
				else {
					ungetC(c);
					ungetC('.');
				}
			}
			else {
				ungetC(c);
			}

			// either period or number
			ungetC('.');
			int t = scanNumber();
			if (t >= 0)
				return t;
			
			// just return the next char
			return getC();
		}
		else if (isalpha(c) || c == '_' || c == '$' || c >= 0x80) {
			// this is an identifier or a keyword
			ungetC(c);
			scanId();
			int k = mygKeywords.find(&(myString[0]));
			if (k < 0) {
				myLVal->string = new String((myString.getNum() > 0) ? ((char *) &(myString[0])) : (char *)"");
				return IDENTIFIER;
			}
			else {
				return mygKeywords[k];
			}
		}
		else {
			ungetC(c);
			int t = scanNumber();
			if (t >= 0)
				return t;
			
			// just return the next char
			return getC();
		}
	}
}

bool
Scanner::_nextBuf()
{
    if (myParseString != NULL) {
		myInputPtr = myParseString;
		myInputSize = strlen((const char*) myParseString);
		myParseString = NULL;
    }
    else if (myDataStream != NULL) {
		// get a new buffer
		myInputSize = myDataStream->read(myInputBuffer, 4096);
		if (myInputSize == -1) {
			myParser->logError("input in flex scanner failed");
			return false;
		}
		if (myInputSize == 0)
			return false;
		myInputPtr = myInputBuffer;
    }
    else {
		// nothing left to read
		return false;
    }
    return true;
}

int
Scanner::scanNumber()
{
	myLVal->num = 0;

    // a number starts with a digit or a '.'
    int c = getC();
	
    if (c == '0') {
		// This could be a float (if there is a decimal point) or a hex or octal num
		c = getC();
		
		if (c == 'x' || c == 'X') {
			// this is a hex number
			if (!scanHexDigits()) {
				myParser->logError("invalid hex number");
				return -1;
			}
			return NUMBER;
		}
		
		ungetC(c);
		scanInteger();

		c = getC();
		if (c != '.') {
			// Not terminated with a decimal point. This is an octal num or 0
			ungetC(c);
			if (myLVal->num != 0) {
				// the number in myLVal->num is a decimal number, convert it to octal
				uint32_t n = (uint32_t) myLVal->num;
				uint32_t o = 0, i = 1;
				while (n > 0) {
					uint32_t digit = n % 10;
					if (digit > 7) {
						myParser->logError("invalid octal number");
						return -1;
					}

					o += digit * i;
					i *= 8;
					n /= 10;
				}

				myLVal->num = (double) o;
			}

			return NUMBER;
		}
		
		// this is a float. get the fractional value
		scanFraction();
    }
    else if (c == '.') {
		// this could be the start of a float or a single period.
		// if so, the next character must be a digit
		c = getC();
		if (!isdigit(c)) {
			ungetC(c);
			return '.';
		}
		
		ungetC(c);
		scanFraction();
    }
    else if (!isdigit(c)) {
		ungetC(c);
		return -1;
    }
    else {
		// scan the integer part
		ungetC(c);
		if (!scanInteger()) {
			myParser->logError("invalid number");
			return -1;
		}
		c = getC();
		if (c == '.') {
			// this is a float. get the fractional value
			scanFraction();
		}
		else 
			ungetC(c);
    }
	
    // myLVal->num now contains the mantissa, check for exponent
    c = getC();
    if (c == 'e' || c == 'E') {
		bool sign = false;
		double exp = 0;

		// exponent
		c = getC();
		if (c == '+' || c == '-') {
			if (c == '-')
				sign = true;
		}
		else ungetC(c);
		
		if (!scanExponent(exp)) {
			myParser->logError("invalid exponent");
			return -1;
		}

		// add exponent
		// make +/- 0-9 efficient and do the rest the general way
		if (exp >= 0 && exp < 10) {
			double pwr = 0;
			switch((uint32_t) exp) {
				case 0: pwr = 1.0;			break;
				case 1: pwr = 10.0;			break;
				case 2: pwr = 100.0;		break;
				case 3: pwr = 1000.0;		break;
				case 4: pwr = 10000.0;		break;
				case 5: pwr = 100000.0;		break;
				case 6: pwr = 1000000.0;	break;
				case 7: pwr = 10000000.0;	break;
				case 8: pwr = 100000000.0;	break;
				case 9: pwr = 1000000000.0;	break;
			}

			if (sign)
				pwr = 1/pwr;
			myLVal->num *= pwr;
		}
		else myLVal->num *= pow(10.0, sign ? -exp : exp);
    }
    else ungetC(c);
	
    return NUMBER;
}

bool
Scanner::skipToEOL(String* s)
{
    while (1)
    {
		int c = getC();
		if (s)
			s->append(c);

		if (c == '\n') {
			myLineNumber++;
			return true;
		}
		else if (c == EOF) {
			return false;
		}
    }
}

bool
Scanner::skipToEndComment(bool cstyle, String* s)
{
	char c1 = cstyle ? '*' : ']';
	char c2 = cstyle ? '/' : ']';

    while (1)
    {
		int c = getC();
		if (c == '\n') {
			if (s)
				s->append(c);
			myLineNumber++;
		}
		else if (c == c1) {
			int cc = getC();
			if (cc == c2) {
				return true;
			}
			else {
				ungetC(cc);
				if (s)
					s->append(c);
			}
		}
		else if (c == EOF) {
			return false;
		}
		else if (s) {
			s->append(c);
		}
    }
}

void
Scanner::skipSpace()
{
    while (1)
    {
		int c = getC();
		if (c == '\n')
			myLineNumber++;
		else if (c == EOF)
			return;
		else if (!isspace(c)) {
			ungetC(c);
			return;
		}
    }
}

bool
Scanner::scanInteger()
{
	// scan for digits and construct a number that is returned in myLVal->num
    int c = getC();
	ungetC(c);
    if (!isdigit(c)) {
		return false;
    }

	double num = 0;
	while(isdigit(c = getC())) {
		num *= 10.0;
		num += (double) (c-'0');
	}
	
    ungetC(c);
	myLVal->num = num;
    return true;
}

void
Scanner::scanFraction()
{
	// scan for digits and add them to myLVal->num to the right of the decimal point
    int c = getC();
	ungetC(c);
	if (isdigit(c)) {
		double num = myLVal->num;
		double frac = 1;
		while(isdigit(c = getC())) {
			frac /= 10;
			num += (double) (c-'0') * frac;
		}
		myLVal->num = num;
		ungetC(c);
	}
}

bool
Scanner::scanExponent(double& exp)
{
	// scan for an integer, but put the result into exp
    int c = getC();
	ungetC(c);
    if (!isdigit(c)) {
		return false;
    }

	double num = 0;
	while(isdigit(c = getC())) {
		num *= 10.0;
		num += (double) (c-'0');
	}
	
    ungetC(c);
	exp = num;
    return true;
}

bool
Scanner::scanHexDigits()
{
    int c = getC();
	ungetC(c);
    if (!isxdigit(c)) {
		return false;
    }
	
	double n = 0;
    while(isxdigit(c = getC())) {
		n *= 16;
		if (c >= '0' && c <= '9')
			n += c-'0';
		else n += tolower(c)-'a'+10;
	}
	
    ungetC(c);
	myLVal->num = n;
    return true;
}

bool
Scanner::scanLuaString(bool preserveEsc)
{
	// remember current line number in case of an error
	uint32_t lineNumber = getLineNumber();

	myString.setNum(0);
	while (1) {
		if (_scanString(']', lineNumber, preserveEsc)) {
			// see if this is the end of the string
			int c = getC();
			if (c == ']')
				break;

			// get some more
			myString.append(']');
			ungetC(c);
		}
		else {
			// failed
			myString.setNum(0);
			myString.append('\0');
			return false;
		}
	}

	myString.append('\0');
	return true;
}

bool
Scanner::scanString(int endchar, bool preserveEsc)
{
	// remember current line number in case of an error
	uint32_t lineNumber = getLineNumber();

	myString.setNum(0);
	if (_scanString(endchar, lineNumber, preserveEsc)) {
		myString.append('\0');
		return true;
	}
	else {
		myString.setNum(0);
		myString.append('\0');
		return false;
	}
}

bool
Scanner::_scanString(int endchar, uint32_t lineNumber, bool preserveEsc)
{
	int c;

    while ((c = getC()) != endchar) {
		if (c == '\n')
			myLineNumber++;
		else if (c == EOF) {
			String s = String::format("no closing %c for string starting at line %d", endchar, lineNumber);
			myParser->logError(s.getString());
			return false;
		}
		else if (c == '\\') {
			c = getC();
			if (preserveEsc) {
				myString.append('\\');
			}
			else {
				// escape chars. 
				// If next char is [ntvbrfax] handle as non-graphic else, just add to the stream
				switch(c) {
					case 'n': c = '\n'; break;
					case 't': c = '\t'; break;
					case 'v': c = '\v'; break;
					case 'b': c = '\b'; break;
					case 'r': c = '\r'; break;
					case 'f': c = '\f'; break;
					case 'a': c = '\a'; break;
					case 'x': 
						{
							char s[3];
							c = getC();
							if (isxdigit(c)) {
								s[0] = c;
								c = getC();
								if (isxdigit(c)) {
									s[1] = c;
									s[2] = '\0';
									c = (int) strtol(s, NULL, 16);
									break;
								}
							}
							myParser->logError("character must be a hex digit");
							continue;
						}
					case EOF: 
						myParser->logError("open string at EOF");
						return false;
					default:
						break;
				}
			}
		}
		myString.append(c);
    }

	return true;
}

void
Scanner::scanId()
{
	myString.setNum(0);
    int c = getC();
    myString.append(c);
	
	while (1) {
		c = getC();
		if (isalpha(c) || c == '_' || c == '$' || c >= 0x80 || isdigit(c))
			myString.append(c);
		else
			break;
	}
    ungetC(c);
	myString.append('\0');
}

