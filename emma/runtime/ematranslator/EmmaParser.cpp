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

#include "EmmaParser.h"
#include "EmmaScanner.h"
#include "EmmaIInstance.h"
#include "FusionIEngine.h"

extern int yyparse (void *YYPARSE_PARAM);

using namespace Emma;
using namespace Fusion;

Parser::Parser() :	myScanner(NULL),
					myNumErrors(0)
{
	// create the translator
	myTranslator = dynamic_cast<Translator*>(IEngine::getIEngine()->createObject("Translator"));
	myTranslator->enterProto("");

	// translator is created with one ref, so we don't have to worry about it going away.
	// But we need to make sure we get rid of that ref when we are deleted.
}

Parser::~Parser()
{
	if (myScanner != NULL)
		delete myScanner;

	if (myTranslator != NULL) {
		myTranslator->unref();
		myTranslator = NULL;
	}
}

bool
Parser::parse(File* infile, File* outfile)
{
	if (infile == NULL || myTranslator == NULL) {
		return false;
	}

	if (myScanner != NULL) {
		delete myScanner;
	}
	myScanner = new Scanner(this, infile->getDataStream());

	myNumErrors = 0;
	if (yyparse(this) != 0) {
		return false;
	}

	// convert the raw proto to a string
	return myTranslator->emit(outfile);
}

int
Parser::scan(YYSTYPE *lval)
{
	return myScanner ? myScanner->scan(lval) : -1;
}

bool
Parser::scanBlock(int start, int end, String& s)
{
	// TODO: CFM - for now we are always lua (last param to scanBlock = true), 
	// later we need to handle Javascript as well.
	if (myScanner != NULL)
		return myScanner->scanBlock(start, end, s, true);
	return false;
}

void
Parser::logError(const char* msg)
{
	myNumErrors++;
	IInstance::log(L_ERROR, ".ema  ", "Parse error on line %d:%hs", myScanner->getLineNumber(), msg);
}
