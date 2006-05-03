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


#pragma once

#include <string.h>
#include "Emma.h"
#include "FusionDataStream.h"
#include "EmmaRaw.h"
#include "EmmaParser.h"
#include "parser.hpp"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Scanner
	//
	//  Scanner for .ema files
	//
	//////////////////////////////////////////////////////////////////////////////

	class Scanner {
	public:
		Scanner(Parser* p, Fusion::DataStream *ds)
		{
			_initialize(p);
			myDataStream = ds;
		}
		Scanner(Parser* p, const char *s)
		{
			_initialize(p);
			myParseString = s;
		}
		virtual ~Scanner()			{ }

		int				scan(YYSTYPE *lval);
		bool			scanBlock(int start, int end, Fusion::String&, bool islua);

		uint32_t getLineNumber() const		{ return myLineNumber; }

	protected:
		int				scanStart();
		int				scanToken();
		int				scanNumber();
		bool			scanHexDigits();
		bool			scanInteger();
		void			scanFraction();
		bool			scanExponent(double& exp);
		bool			scanString(int endchar, bool preserveEsc);
		bool			scanLuaString(bool preserveEsc);
		void			scanId();
		bool			skipToEOL(Fusion::String* s);
		bool			skipToEndComment(bool cstyle, Fusion::String* s);
		void			skipSpace();

		int	    getC()
		{
			int c;

			if (myUngetC2 != -1) {
				c = myUngetC2;
				myUngetC2 = -1;
				return c;
			}

			if (myUngetC1 != -1) {
				c = myUngetC1;
				myUngetC1 = -1;
				return c;
			}

			c = getB();

			if (c == EOF) {
				return c;
			}

			if (c < 0x80) {
				return c;
			}

			if ((c & 0xe0) == 0xc0) {
				// 2 byte seq
				int wc = c & 0x1f;
				getValidUTF8Sequence(wc);
				return wc;
			}
			
			if ((c & 0xf0) == 0xe0) {
				// 3 byte seq
				int wc = c & 0x0f;
				getValidUTF8Sequence(wc);
				getValidUTF8Sequence(wc);
				return wc;
			}
			
			if ((c & 0xf8) == 0xf0) {
				// 4 byte seq
				int wc = c & 0x07;
				getValidUTF8Sequence(wc);
				getValidUTF8Sequence(wc);
				getValidUTF8Sequence(wc);
				return wc;
			}

			// fail
			return EOF;
		}
		
		void    ungetC(int c)
		{
			if (myUngetC1 == -1) {
				myUngetC1 = c;
			}
			else if (myUngetC2 == -1) {
				myUngetC2 = c;
			}
			else {
				assert(0);
			}
		}

		void getValidUTF8Sequence(int& wc)
		{
			int c = getB();
			if (c == EOF)
				wc = EOF;
			else if ((c & 0xc0) != 0x80) {
				// This is an invalid sequence. Ignore chars until you
				// find one that is < 0x80 or EOF
				while (c >= 0x80 && c != EOF)
					c = getB();
				wc = c;
			}
			else
				wc = (wc<<6) | c & 0x3f;
		}

		int	    getB()
		{
			if (myInputSize == 0) {
				if (!_nextBuf())
					return EOF;
			}
			--myInputSize;

			if (myInputPtr != NULL) {
				if (*myInputPtr == '\0') {
					myInputSize = 0;
					return EOF;
				}
				return *myInputPtr++; 
			}
			else {
				return EOF;
			}
		}

	private:
		void			_initialize(Parser* p)
		{
			myParser = p;
			myDataStream = NULL;
			myParseString = NULL;
			myInputSize = 0;
			myParseHeader = true;
			myUngetC1 = -1;
			myUngetC2 = -1;
			myLineNumber = 1;

			if (mygKeywords.getNum() == 0)
				_buildKeywords();
		}

		static void _buildKeywords();

		bool		_scanForClosingChar(int start, int end, Fusion::String& s, bool islua);
		bool		_scanString(int endchar, uint32_t lineNumber, bool preserveEsc);

		bool		_nextBuf();

		Parser*			myParser;

		Fusion::DataStream*		myDataStream;
		const char*				myParseString;
		const char*				myInputPtr;
		char					myInputBuffer[4096];
		int						myInputSize;
		int						myUngetC1, myUngetC2;

		YYSTYPE*				myLVal;
		//template class EMMADIRECT_EXPORT Fusion::Vector<char>;
		Fusion::Vector<char>	myString;

		Fusion::String		myVersion;

		bool			myParseHeader;
		uint32_t		myLineNumber;

		static Fusion::OrderedArray<Fusion::String,int> mygKeywords;
	};

}

