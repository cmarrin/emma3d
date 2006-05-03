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

#include "Fusion.h"
#include "FusionBasic.h"
#include "FusionEngine.h"

using namespace Fusion;

int main(int argc, char* argv[])
{
	// get args into a Vector for easier processing
	Vector<UTF8String> args;
	args.setNum(argc);

	for (int i = 0; i < argc; ++i) {
		args[i] = UTF8String(argv[i]);
	}

	bool interactive = false;
	UTF8String filename, oldfilename;
	for (uint32_t i = 1; i < args.getNum(); ++i) {
		if (args[i][0] == '-') {
			if (args[i][1] == 'i')
				interactive = true;
		}
		else {
			filename = args[i];
			break;
		}
	}

	// get the filename to load
	Engine* engine = NULL;

	while(1) {
		if (engine != NULL) {
			delete engine;
			engine = NULL;
		}

		if (filename.isEmpty() && !interactive) {
			char* filter[] = {
				"Fusion Files (.lua,.js)",
				"*.lua;*.js",
				"All Files (*.*)",
				";*.*",
				"\0" };
			Basic::openFileDialog(filename, (const char**) filter);

			if (filename.isEmpty()) {
				if (!oldfilename.isEmpty())
					filename = oldfilename;
				else {
					printf("usage:fshell [-i] [<filename>]\n");
					return -1;
				}
			}
		}

		filename = filename.resolveFileName(Basic::getcwd());
		oldfilename = filename;

		// instantiate the engine, passing the file
		Engine* engine = new Engine();

		Value val;
		engine->load(filename, val);

		// If we are interactive, look for keyboard input
		if (interactive) {
			// if the user enters "open", call up the file dialog again
			// filename = "";
			// continue;
			// else if the user enters "reload" reload the same file
			// continue;
			// else process user input
			// ...
		}
	}

	return 0;
}

