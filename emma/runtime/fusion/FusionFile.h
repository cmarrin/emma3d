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

#include "Fusion.h"
#include "FusionDataStream.h"
#include "FusionObject.h"
#include "FusionBasic.h"

namespace Fusion {

//////////////////////////////////////////////////////////////////////////////
//
//  Class: File
//
//  File wrapper
//
//////////////////////////////////////////////////////////////////////////////
	
	#ifdef CDK
	/// File provides an interface to file access.
	#endif //CDK

	#ifdef SDK
	/// File provides an interface to file access.
	/// @remarks Base class <i>none</i>
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK



class File : public Fusion::Object {
protected:
	FUSION_EXPORT File() : myIsEOF(true), myLoader(NULL), myFile(new DataStream()), myFileIsAlloced(true) { }

	FUSION_EXPORT virtual ~File() { if (myFileIsAlloced) { close(); delete myFile; } }

public:
	DECLARE_CLASS(File, Object);
	
	virtual ResultType	initialize(int32_t nargs);
		
	FUSION_EXPORT virtual int		getIndex(lua_State* l);

	static int			_open(Args& args);
	static int			_flush(Args& args);
	static int			_input(Args& args);
	static int			_output(Args& args);
	static int			_lines(Args& args);
	static int			_read(Args& args);
	static int			_write(Args& args);
	static int			_remove(Args& args);
	static int			_rename(Args& args);
	static int			_execute(Args& args);
	FUSION_EXPORT static Object*		tmpfile();
	FUSION_EXPORT static Value			type(Object* obj);
	FUSION_EXPORT static void			setenv(const String& name, const String& value);
	FUSION_EXPORT static String			getErrorString(ResultType code);
	FUSION_EXPORT static String			openFileDialog(const Value& filter);
	FUSION_EXPORT static ResultType		remove(const String& filename);
	FUSION_EXPORT static ResultType		rename(const String& oldname, const String& newname);
	FUSION_EXPORT static ResultType		execute(const String& cmd);

	FUSION_EXPORT bool			read(double& v)							{ return myFile->read(v); }
	FUSION_EXPORT int32_t		read(void* buf, uint32_t size)			{ return myFile->read(buf, size); }
	FUSION_EXPORT int32_t		write(const void* buf, uint32_t size)	{ return myFile->write(buf, size); }
	FUSION_EXPORT int32_t		write(const char* buf)					{ return myFile->write(buf); }
	FUSION_EXPORT int32_t		write(double d)							{ return myFile->write(d); }
	FUSION_EXPORT int32_t		write(int32_t i)						{ return myFile->write(i); }

	FUSION_EXPORT bool	open(const String& filename, const String& mode);
	FUSION_EXPORT bool	close();
	FUSION_EXPORT double	seek(const String& whence, double offset);
	FUSION_EXPORT bool	setvbuf(const String& mode, double size);

	FUSION_EXPORT void	flush()		{ myFile->flush(); }

	FUSION_EXPORT String	readline();

	FUSION_EXPORT bool				isEOF() const { return myIsEOF; }
	FUSION_EXPORT ResultType			getError() const
	{
		Value err = getProperty("error");
		return (ResultType) err.getInt32();
	}

	FUSION_EXPORT DataStream* getDataStream()						{ return myFile; }
	FUSION_EXPORT const DataStream* getDataStream()	const			{ return myFile; }

	FUSION_EXPORT bool				isNative() const				{ return myLoader != NULL; }
	FUSION_EXPORT void*	getSymbol(const String& name);

	FUSION_EXPORT static String		getcwd()						{ return Basic::getcwd(); }
	
	FUSION_EXPORT void				setDataStream(DataStream* ds)	{ if (myFileIsAlloced) { close(); delete myFile; } myFile = ds; myFileIsAlloced = false; }

protected:
	static int		_setDefaultFile(Args& args, const char* name, int32_t i, const String& mode);
	static int		_readFile(Args& args, File* f, int32_t first);

private:
	DataStream*	myFile;
	bool		myFileIsAlloced;
	bool		myIsEOF;
	Loader*		myLoader;
};

}
