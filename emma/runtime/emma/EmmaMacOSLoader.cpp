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

#include <windows.h>

#include "EmmaLoader.h"
#include "EmmaString.h"

using namespace Emma;

Loader::Loader()
{
	myData = NULL;
}

Loader::~Loader()
{
	close();
}

bool
Loader::open(const String& filename)
{
	String	searchname;

	if (filename.isEmpty()) {
		/* Get the name of main module */
		char self_name_buf[MAX_PATH];
		*self_name_buf = 0;
		GetModuleFileName(NULL, self_name_buf, sizeof (self_name_buf));
		searchname = String(self_name_buf);
	}
	else
		searchname = filename;

	myData = (void*) LoadLibrary(UTF8String(searchname).getString());
	return myData != NULL;
}

bool
Loader::close()
{
	return FreeLibrary((HMODULE) myData) != 0;
}

void*
Loader::getSymbol(const String& name)
{
	return GetProcAddress((HMODULE) myData, UTF8String(name).getString());
}


