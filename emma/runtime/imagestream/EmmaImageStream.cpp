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

#include "EmmaImageStream.h"
#include "EmmaIInstance.h"
#include "FusionString.h"
#include "FusionFile.h"
#include "FusionEngine.h"

#include "SDL_image.h"

extern "C" {
	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Emma::ImageStream::newClassObject();
	}
}

using namespace Emma;
using namespace Fusion;

ImageStream::ImageStream()
{
}

ImageStream::~ImageStream()
{
}

ResultType
ImageStream::initializeClass()
{
	// Tell this instance we will handle 'ema' streams.
	return IInstance::getIInstance()->registerStreamHandler("jpg", "image/jpeg", this);
}

ResultType
ImageStream::finalizeClass()
{
	return IInstance::getIInstance()->unregisterStreamHandler("jpg", "image/jpeg");
}

/* These functions should not be used except from pointers in a RWops */
static int myseekfunc(SDL_RWops *context, int offset, int whence)
{
	File* file = (File*) context->hidden.unknown.data1;
	String type = "set";
	if (whence == SEEK_CUR)
		type = "cur";
	else if (whence == SEEK_END)
		type = "end";

	return (int) file->seek(type, offset);
}

static int myreadfunc(SDL_RWops *context, void *ptr, int size, int maxnum)
{
	File* file = (File*) context->hidden.unknown.data1;
	return file->read(ptr, size*maxnum);
}

static int mywritefunc(SDL_RWops *context, const void *ptr, int size, int num)
{
	File* file = (File*) context->hidden.unknown.data1;
	return file->write(ptr, size*num);
}

static int myclosefunc(SDL_RWops *context)
{
	return 0;
}

ResultType
ImageStream::initialize()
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
			Value val;
			file->getProperty("filename", val);
			String filename = val.getString();

			int32_t last = filename.last('/');
			setFileBase((last >= 0) ? filename.getSubString(0, last) : "");

			// load the image
			SDL_RWops* src = SDL_AllocRW();
			if(src == NULL) {
				setStatus("FAILED");
				return FAILED;
			}

			src->seek =myseekfunc;
			src->read =myreadfunc;
			src->write=mywritefunc;
			src->close=myclosefunc;
			src->type =0xdeadbeef;
			src->hidden.unknown.data1=file;

			SDL_Surface *surf = IMG_Load_RW(src, 0);
		}
	}

	setStatus("LOADED");
	return OK;
}

