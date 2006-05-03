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

#include "EmmaEmaTranslator.h"
#include "EmmaIInstance.h"
#include "FusionString.h"
#include "FusionFile.h"
#include "EmmaParser.h"
#include "FusionEngine.h"

extern "C" {
	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Emma::EmaTranslator::newClassObject();
	}
}

using namespace Emma;
using namespace Fusion;

static void printLuaString(File* file, const String& filename)
{
	wprintf(L"For file: %hs\nLua string is:\n\n----------\n", filename.getString());
	String s;
	int i;
	for (i = 1; ; ++i) {
		s = "";
		char c[2] = " ";
		bool iseof = false;
		while (1) {
			if (file->read(c, 1) < 1) {
				iseof = true;
				break;
			}

			if (c[0] == '\n')
				break;

			s += c;
		}

		if (!s.isEmpty())
			wprintf(L"--[[%6d]] %hs\n", i, s.getString());

		if (iseof)
			break;
	}
	
	wprintf(L"\n----------\n\n");
	file->seek("set", 0);
}

EmaTranslator::EmaTranslator()
{
}

EmaTranslator::~EmaTranslator()
{
}

ResultType
EmaTranslator::initializeClass()
{
	// Tell this instance we will handle 'ema' streams.
	return IInstance::getIInstance()->registerStreamHandler("ema", "application/x-emma-ema", this);
}

ResultType
EmaTranslator::finalizeClass()
{
	return IInstance::getIInstance()->unregisterStreamHandler("ema", "application/x-emma-ema");
}

ResultType
EmaTranslator::initialize()
{
	Args args(getEngine());

	// params are (defaults in parentheses):
	//
	// self
	// File        - File object
	if (args.getNum() > 1) {
		File* file = dynamic_cast<File*>(args.getObject(2));
		if (file == NULL) {
			setFileBase("");
		}
		else {
			// parse the ema file
			// TODO: CFM - We need to load in the background
			Value val;
			file->getProperty("filename", val);
			String filename = val.getString();

			int32_t last = filename.last('/');
			setFileBase((last >= 0) ? filename.getSubString(0, last) : "");

			Parser parser;
			File* outfile = dynamic_cast<File*>(File::tmpfile());
			if (outfile == NULL) {
				return FAILED;
			}

			if (!parser.parse(file, outfile)) {
				// error
				IInstance::log(L_ERROR, ".ema  ", "%d error%s parsing '%s'",
								parser.getNumErrors(), (parser.getNumErrors() == 1) ? L"" : L"s",
								file->getDataStream()->getFileName().getString());
				setObject(NULL);
			}
			else {
				// send resultant string to Lua for parsing
				outfile->seek("set", 0);

				if (IInstance::getIInstance()->isFilterMode()) {
					while(1) {
						uint8_t buf[257];
						int32_t size = file->read(buf,256);
						if (size <= 0)
							break;
						buf[size] = '\0';
						printf((char*) buf);
					}

					setObject(NULL);
				}
				else {
					printLuaString(outfile, filename);
					String name = "@";
					name += filename;

					// get the environment
					Value env = getautofenv();

					// HACK ALERT: CFM - for now set __filebase in the global
					// object so it can be used by translated .ema files
					Value oldfilebase;
					getEngine()->getProperty("__filebase", oldfilebase);
					getEngine()->setProperty("__filebase", getFileBase());
					getEngine()->load(outfile->getDataStream(), val, env, name.getString());
					getEngine()->setProperty("__filebase", oldfilebase);

					// set the filebase
					IObject* protoNode = val.getObject();
					if (protoNode != NULL) {
						protoNode->setProperty("__filebase", getFileBase());
						protoNode->setProperty("__mimetype", "application/x-emma-ema");
						protoNode->setProperty("__version", parser.getVersion());
						protoNode->setProperty("__meta", parser.getTranslator()->getMeta());
					}
					
					setObject(val.getObject());
				}
			}

			outfile->close();
			outfile->unref();
		}
	}

	setStatus("LOADED");
	return OK;
}

