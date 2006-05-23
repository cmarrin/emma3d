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

// Portions of this code are from ltdl.c with the following license:

/* ltdl.c -- system independent dlopen wrapper
Copyright (C) 1998, 1999, 2000, 2004  Free Software Foundation, Inc.
Originally by Thomas Tanner <tanner@ffii.org>
This file is part of GNU Libtool.

This library is free software; you can redistribute it and/or
modify it under the terms of the GNU Lesser General Public
License as published by the Free Software Foundation; either
version 2 of the License, or (at your option) any later version.

As a special exception to the GNU Lesser General Public License,
if you distribute this file as part of a program or library that
is built using GNU libtool, you may include it under the same
distribution terms that you use for the rest of that program.

This library is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with this library; if not, write to the Free Software
Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
02111-1307  USA

*/

#include <dlfcn.h>

#include "FusionLoader.h"
#include "FusionString.h"
#include "FusionBasic.h"

using namespace Fusion;

Loader::Loader() : myData(NULL)
{
}

Loader::~Loader()
{
	if ( myData )
	{
		close();
	}
}

bool
Loader::open(const String& filename)
{
	String searchname;
	String searchPath;
	String appPath = Basic::getenv("$SYS_DIR");
	
	searchPath += appPath;

	if (filename.isEmpty()) {
		/* Get the name of main module */
		searchname = appPath;
	}
	else {
		searchname = filename;
	}

	// Add media place
	searchPath += ";";
	searchPath += appPath;
	searchPath += "media/extensions";

	String oldSearchPath = Basic::getenv("LD_LIBRARY_PATH");
	Basic::setenv("LD_LIBRARY_PATH", searchPath);
	myData = dlopen(searchname.getString(), RTLD_NOW);
	return myData != NULL;
}

bool
Loader::close()
{
	return dlclose(myData) == 0;
}

void*
Loader::getSymbol(const String& name)
{
	return dlsym(myData, name.getString());
}


