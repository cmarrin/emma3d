/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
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
