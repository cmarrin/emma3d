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

#include <windows.h>
#include <gdiplus.h>
using namespace Gdiplus;

#include "EmmaTestText.h"
#include "EmmaSFString.h"
#include "EmmaValue.h"
#include "SDL_syswm.h"

using namespace Emma;

extern "C" {
	EMMADIRECT_EXPORT IBase* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return TestText::newClassObject();
	}
}

ResultType
TestText::initializeClass()
{
	myGdiplusToken;
	GdiplusStartupInput gdiplusStartupInput;
	GdiplusStartup(&myGdiplusToken, &gdiplusStartupInput, NULL);

	registerField("string", "SFString");
	return OK;
}

ResultType
TestText::finalizeClass()
{
	GdiplusShutdown(myGdiplusToken);
	return OK;
}

bool
TestText::fieldFiring(Field* field, Args& args)
{
	// stack: self,prop,value
	if (args.isEqual("string", 2)) {
		renderText(UTF8String(args.getString(3)));
	}
	return true;
}

void
TestText::renderText(const String& s) {
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);

	if (SDL_GetWMInfo(&info) > 0) {
		// info.window is the HWND
		Graphics graphics(GetDC(info.window));
		Font font(L"system",14,FontStyleUnderline);
		Font fntBlack(L"system",12);
		PointF origin(100.0f, 100.0f);
		SolidBrush brush(Color(255,255,255,255));

		graphics.DrawString(s.getString(),-1,&font,origin,&brush);
	}
}
