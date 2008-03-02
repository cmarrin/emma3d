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

#include "FusionFile.h"
#include "FusionArgs.h"
#include "FusionValue.h"
#include "FusionLoader.h"
#include "FusionEngine.h"

using namespace Fusion;

// Lua line reading iterator
static int io_readline (lua_State *L)
{
	Args args(L);
	File* f = dynamic_cast<File*>(args[Args::getUpValueIndex(1)].getObject());

	if (f == NULL) { /* file is already closed? */
		args.push("file is already closed");
		args.error();
	}

	String s = f->readline();
	if (f->getError() != OK) {
		args.push(File::getErrorString(f->getError()));
		args.error();
		return 0;
	}

	if (!f->isEOF()) {
		args.push(s);
		return 1;
	}
	else {  /* EOF */
		if (args[Args::getUpValueIndex(2)].getBoolean()) { /* generator created file? */
			f->close();
		}
	}
	return 0;
}

ResultType
File::initializeClass()
{
	registerStaticFunction("open", &File::_open);
	registerStaticFunction("getErrorString", &File::getErrorString);
	registerStaticFunction("openFileDialog", &File::openFileDialog);
	registerStaticFunction("flush", &File::_flush);
	registerStaticFunction("input", &File::_input);
	registerStaticFunction("output", &File::_output);
	registerStaticFunction("lines", &File::_lines);
	registerStaticFunction("read", &File::_read);
	registerStaticFunction("write", &File::_write);
	registerStaticFunction("type", &File::type);
	registerStaticFunction("tmpfile", &File::tmpfile);
	registerStaticFunction("remove", &File::_remove);
	registerStaticFunction("rename", &File::_rename);
	registerStaticFunction("execute", &File::_execute);
	registerStaticFunction("getcwd", &File::getcwd);
	registerStaticFunction("setenv", &File::setenv);

	registerFunction("close", &File::close);
	registerFunction("seek", &File::seek);
	registerFunction("setvbuf", &File::setvbuf);

	registerFunction("isEOF", &File::isEOF);

	setProperty("mimetype", Value(String()));
	setProperty("filename", Value(String()));
	setProperty("error", Value(0.0));

	// make File object wrappers for stdin, stdout and stderr
	// also set the default input (index 1) and default output (index 2) props
	File* f = create(0);
	if (f != NULL) {
		f->myFile->open("device:@stdout");
		setProperty("stdout", f);
		setProperty(2, f);
	}
	f = create(0);
	if (f != NULL) {
		f->myFile->open("device:@stdin");
		setProperty("stdin", f);
		setProperty(1, f);
	}
	f = create(0);
	if (f != NULL) {
		f->myFile->open("device:@stderr");
		setProperty("stderr", f);
	}
	return OK;
}

ResultType
File::finalizeClass()
{
	return OK;
}

ResultType
File::initialize(int32_t nargs)
{
	// do this later...
	return OK;
}

int
File::getIndex(lua_State* l)
{
	// Stack: self,key
	// Return: value
	Args args(l);

	// process the "extension" properties
	// TODO: CFM - path is not really needed now that we are no longer doing filename resolution here
	if (args.isEqual("extension", -1)) {
		Value v = getProperty("filename");
		String filename = v.getString();
		int32_t i = filename.last('.');
		args.pop(2);
		args.push((i >= 0) ? filename.getSubString(i+1) : String());
		return 1;
	}
	else
		return Object::getIndex(l);
}

void
File::setenv(const String& name, const String& value)
{
	Basic::setenv(name, value);
}

// open the passed file. args are filename, mode
// return 1-3 values. If open succeeds return
// the File object created. Otherwise return 
// 3 values: nil, errmsg, errcode.
// Can also pass a first File argument which
// will be used and returned rather than creating
// a new one
int
File::_open(Args& args)
{
	File* f = NULL;
	String filename;
	String mode;

	if (args[1].isObject()) {
		f = dynamic_cast<File*>(args[1].getObject());
		filename = args[2].getString();
		mode = args[3].getString();
	}
	else {
		filename = args[1].getString();
		mode = args[2].getString();
	}

	if (filename.isEmpty()) {
		args.push(Value());
		args.push(getErrorString(BADARGUMENT));
		args.push((double) BADARGUMENT);
		return 3;
	}

	if (f == NULL) {
		f = create(0);
	}

	if (f == NULL) {
		args.push(Value());
		args.push(getErrorString(FAILED));
		args.push((double) FAILED);
		return 3;
	}
	
	// add in the filebase
	String filebase = f->getFileBase();
	if (filebase.isEmpty())
		

	if (!f->open(filename, mode)) {
		args.push(Value());
		Value err = f->getProperty("error");
		args.push(getErrorString((ResultType) (int32_t) err.getNumber()));
		args.push((double) err.getNumber());
		return 3;
	}

	args.push(f);
	return 1;
}

bool
File::open(const String& fileName, const String& mode)
{
	close();

	if (fileName.isEmpty()) {
		setProperty("error", Value(BADARGUMENT));
		return false;
	}

	bool ret = true;
	String path;

	// do the ACL check
	uint32_t aclmode = ACL_READ;
	if (mode[0] == 'w')
		aclmode = ACL_WRITE;
	else if (mode[0] == 'a')
		aclmode = ACL_READ | ACL_WRITE;

	if (!Engine::getEngine()->isACLAllowed(fileName, aclmode, path)) {
		setProperty("error", Value((double) PERM));
		return false;
	}

	setProperty("filename", Value(path));

	int32_t index = path.last('.');

	if (index < 0 || path.getSubString(index+1) != "emx") {
		ret = myFile->open(path, mode.isEmpty() ? "rb" : mode);
		setProperty("error", Value((double) myFile->getErrorCode()));
	}
	else {
		// if the filename ends in .emx, this is a native extension. 
		// We need to use the Loader to open this file to make sure
		// it exists
		myLoader = new Loader();
		int32_t ext = path.last('.');
		if (ext > 0) {
			path = path.getSubString(0, ext-1);
		}
		else if (ext == 0) {
			// special case of looking in main module
			path = "";
		}

		ret = myLoader->open(path);

		if (ret) {
			setProperty("error", Value(0));
		}
		else {				
			setProperty("error", Value(2));	// file not found
			delete myLoader;
			myLoader = NULL;
		}

	}

	setProperty("mimetype", Value(ret ? myFile->getMimeType() : String()));
	myIsEOF = !ret;
	return ret;
}

bool
File::close()
{
	setProperty("error", Value(0.0));

	if (myLoader != NULL) {
		delete myLoader;
		myLoader = NULL;
		return true;
	}

	myFile->close();
	setProperty("error", Value(0.0));
	return true;
}

int
File::_flush(Args& args)
{
	// there can be 0 or 1 param
	// If no params, flush stdout otherwise the
	// param must be a File object which is flushed
	File* f = NULL;

	if (args.getNum() == 0) {
		fflush(stdout);
	}
	else if (args[1].isObject()) {
		f = dynamic_cast<File*>(args[1].getObject());
		f->flush();
	}

	return 0;
}

int
File::_read(Args& args)
{
	// the first param can be a File object
	// if not, then each param is a format to be read.
	// No params mean read a line
	File* f = NULL;
	int32_t first = 1;

	if (args[1].isObject()) {
		f = dynamic_cast<File*>(args[1].getObject());
		first = 2;
	}
	else {
		args.pushProperty("File");
		Object* proto = args.getObject(-1);
		args.pop();
		Value val = proto->getProperty(1);
		f = dynamic_cast<File*>(val.getObject());
	}

	return _readFile(args, f, first);
}

int
File::_readFile(Args& args, File* f, int32_t first)
{
	int32_t n;
	bool success = true;
	int32_t nargs = args.getNum() - first + 1;

	if (nargs == 0) {  /* no arguments? */
		String line = f->readline();
		if (f->isEOF()) {
			args.push();
		}
		else {
			args.push(line);
		}
		n = first+1;  /* to return 1 result */
	}
	else {  /* ensure stack space for all results and for auxlib's buffer */
		for (n = first; nargs-- && success; n++) {
			if (args.isNumber(n)) {
				size_t l = (size_t)args.getNumber(n);
				if (l == 0) {
					success = f->isEOF();
				}
				else {
					char* buf = new char[l];
					int32_t size = f->myFile->read(buf, (uint32_t) l);
					success = size >= 0;
					if (success) {
						args.push(buf, size);
					}
					else {
						args.push(Value());
					}
					delete [] buf;
				}
			}
			else {
				const char *p = args.getString(n);
				if (p == NULL || p[0] != '*') {
					args.argerror(n, "invalid option");
				}

				switch (p[1]) {
					case 'n':  /* number */
						{
							double v;
							success = f->myFile->read(v);
							args.push(v);
							break;
						}
					case 'l':  /* line */
						{
							String line = f->readline();
							if (f->isEOF()) {
								args.push();
							}
							else {
								args.push(line);
							}
							success = true;
							break;
						}
					case 'a':  /* file */
						{
							char* buf = new char[BUFSIZ];
							char* totbuf = NULL;
							size_t totsize = 0;

							while(1) {
								int32_t size = f->myFile->read(buf, BUFSIZ);
								success = size >= 0;
								if (success) {
									char* tmp = totbuf;
									totbuf = new char[totsize+size];
									if (tmp != NULL) {
										memcpy(totbuf, tmp, totsize);
										delete [] tmp;
									}
									memcpy(totbuf+totsize, buf, size);
									totsize += size;
								}

								if (!success || size < BUFSIZ)
									break;
							}

							delete [] buf;
							if (success) {
								args.push(totbuf, (uint32_t) totsize);
							}
							else {
								args.push(Value());
							}

							delete [] totbuf;
							break;
						}
					default:
						args.argerror(n, "invalid format");
						return 0;
				}
			}
		}
	}
	if (f->getError() != OK) {
		args.push();
		args.push(f->getErrorString(f->getError()));
		args.push(f->getError());
		return 3;
	}

	if (!success) {
		args.pop();
		args.push();
	}
	return n - first;
}


int
File::_write(Args& args)
{
	// If  the first arg is a File then write the remaining args to that file.
	// Otherwise write all args to the default output file
	File* f = NULL;
	int32_t first = 1;

	if (args[1].isObject()) {
		f = dynamic_cast<File*>(args[1].getObject());
		first = 2;
	}
	else {
		args.pushProperty("File");
		Object* proto = args.getObject(-1);
		args.pop();
		Value val = proto->getProperty(2);
		f = dynamic_cast<File*>(val.getObject());
	}

	if (f == NULL) {
		args.push(Value(false));
		return 1;
	}

	for (int32_t i = first; i <= args.getNum(); ++i) {
		size_t size;
		const char* s = args.getString(i, size);
		size = f->myFile->write((void*) s, (uint32_t) size);
		f->setProperty("error", Value((int32_t) f->myFile->getErrorCode()));

		if (size < 0) {
			args.push(Value(false));
			return 1;
		}
	}

	args.push(true);
	return 1;
}

bool
File::setvbuf(const String& mode, double size)
{
	int m;
	if (mode == "no")
		m = _IONBF;
	else if (mode == "full")
		m = _IOFBF;
	else if (mode == "line")
		m = _IOLBF;
	else {
		setProperty("error", BADARGUMENT);
		return false;
	}

	if (IS_NAN(size) || size <= 0)
		size = BUFSIZ;

	bool res = myFile->setvbuf(NULL, m, (size_t) size);
	return res;
}

double
File::seek(const String& mode, double offset)
{
	if (IS_NAN(offset)) {
		offset = 0;
	}

	if (myLoader != NULL) {
		setProperty("error", Value((int32_t) NOTIMPLEMENTED));
		return false;
	}

	SeekType m = ST_CUR;
	if (mode == "end")
		m = ST_END;
	else if (mode == "cur")
		m = ST_CUR;
	else if (mode == "set")
		m = ST_SET;
	else if (mode != "") {
		setProperty("error", Value((int32_t) BADARGUMENT));
		return -1;
	}

	double ret = myFile->seek(offset, m);
	setProperty("error", Value((int32_t) myFile->getErrorCode()));
	return ret;
}

String
File::getErrorString(ResultType code)
{
	return DataStream::getErrorString(code);
}

int
File::_lines(Args& args)
{
	// 0 params means iterate over the input file
	// 1 string param means open that file and iterate over it, closing file when finished
	// 1 File* param means iterate over that file
	File* f = NULL;
	String filename;
	bool needclose = false;

	if (args[1].isObject()) {
		f = dynamic_cast<File*>(args[1].getObject());
	}
	else {
		filename = args[1].getString();
	}

	if (f == NULL) {
		args.pushProperty("File");
		Object* proto = args.getObject(-1);

		if (filename == "") {
			// use input file
			Value val = proto->getProperty(1);
			f = dynamic_cast<File*>(val.getObject());
		}
		else {
			f = create(0);
			if (!f->open(filename, "r")) {
				Engine::getEngine()->log(L_ERROR,"base  ","io.lines(): could not open '%s'", 
																		filename.getString());
				return 0;
			}

			needclose = true;
		}
	}

	if (f == NULL) {
		Engine::getEngine()->log(L_ERROR,"base  ","io.lines: not a File object");
		return 0;
	}

	// now create a closure with the File* and needclose flag as upvalues.
	args.push(f);
	args.push(needclose);
	args.push(io_readline, 2);
	return 1;
}

String
File::readline()
{
	if (myLoader != NULL) {
		setProperty("error", Value((int32_t) NOTIMPLEMENTED));
		return "";
	}

	String s;
	myFile->readline(s, BUFSIZ);
	setProperty("error", Value((int32_t) myFile->getErrorCode()));

	myIsEOF = myFile->getErrorCode() != OK || s.isEmpty();

	// strip CR and LF
	// do this twice to get rid of both CR and LF in case there are both
	if (!s.isEmpty() && (s[s.getLength()-1] == '\n' || s[s.getLength()-1] == '\r')) {
		s = s.getSubString(0, -2);
	}
	if (!s.isEmpty() && (s[s.getLength()-1] == '\n' || s[s.getLength()-1] == '\r')) {
		s = s.getSubString(0, -2);
	}

	return s;
}

void*
File::getSymbol(const String& name)
{
	return myLoader ? myLoader->getSymbol(name) : NULL;
}

String
File::openFileDialog(const Value& filter)
{
	const char** f = new const char*[filter.getNum()+1];
	for (uint32_t i = 0; i < filter.getNum(); ++i) {
		Value val = filter.getProperty(i);
		f[i] = _strdup(val.getString());
	}
	f[filter.getNum()] = "\0";

	String filename;
	Basic::showFileDialog(filename, f);
	for (uint32_t i = 0; i < filter.getNum(); ++i) {
		free((void*) f[i]);
	}
	delete [ ] f;

	return filename;
}

int
File::_input(Args& args)
{
	return _setDefaultFile(args, "input", 1, "r");
}

int
File::_output(Args& args)
{
	return _setDefaultFile(args, "output", 2, "w");
}

int
File::_setDefaultFile(Args& args, const char* name, int32_t i, const String& mode)
{
	// if 0 params just return the default file (at index i of the proto)
	// if 1 param, it can be a filename (open a file with that name and make
	// it the default file) or a File object (make that file the default file)
	args.pushProperty("File");
	Object* proto = args.getObject(-1);

	if (proto == NULL) {
		Engine::getEngine()->log(L_ERROR,"base  ","Internal error, failed to get 'File' prototype");
		return 0;
	}

	if (args.getNum() == 0) {
		Value val = proto->getProperty(i);
		args.push(val);
		return 1;
	}

	String filename = args[1].getString();
	if (filename != "") {
		File* f = create(0);
		if (f != NULL) {
			if (!f->open(filename, mode)) {
				Engine::getEngine()->log(L_ERROR,"base  ","could not open '%s' as default %s file", 
																	filename.getString(), name);
				return 0;
			}

			// make f the default
			proto->setProperty(i, f);
			args.push(f);
			return 1;
		}
		else {
			Engine::getEngine()->log(L_ERROR,"base  ","Internal error, failed to create File instance");
			return 0;
		}
	}
	else {
		File* f = dynamic_cast<File*>(args[1].getObject());
		if (f == NULL) {
			Engine::getEngine()->log(L_ERROR,"base  ","Invalid argument passed to io.%s()", name);
			return 0;
		}

		// make f the default input
		proto->setProperty(i, f);
		args.push(f);
		return 1;
	}
}

Object*
File::tmpfile()
{
	File* f = create(0);
	if (f == NULL)
		return NULL;
	f->myFile->open("", "a");
	return f;
}

Value
File::type(Object* obj)
{
	File* f = dynamic_cast<File*>(obj);
	if (f == NULL)
		return Value();
	return f->myFile->isOpen() ? Value("file") : Value("closed file");
}

ResultType
File::remove(const String& filename)
{
	// do the ACL check
	String path;
	if (!Engine::getEngine()->isACLAllowed(filename, ACL_REMOVE, path)) {
		return PERM;
	}

	if (::remove(path.getString()) != 0) {
		return (ResultType) errno;
	}

	return OK;
}

int
File::_remove(Args& args)
{
	String filename = args[1].getString();
	if (filename == "") {
		args.push();
		args.push(getErrorString(BADARGUMENT));
		args.push(BADARGUMENT);
		return 3;
	}

	ResultType result = remove(filename);

	if (result != OK) {
		args.push();
		args.push(getErrorString(result));
		args.push(result);
		return 3;
	}

	args.push(Value(true));
	return 1;
}

ResultType
File::rename(const String& oldname, const String& newname)
{
	if (oldname == "" || newname == "") {
		return BADARGUMENT;
	}

	// do the ACL check
	String oldpath;
	String newpath;
	if (!Engine::getEngine()->isACLAllowed(oldname, ACL_RENAME, oldpath) || 
								!Engine::getEngine()->isACLAllowed(newname, ACL_RENAME, newpath)) {
		return PERM;
	}

	if (::rename(oldpath.getString(), newpath.getString()) != 0) {
		return (ResultType) errno;
	}

	return OK;
}

int
File::_rename(Args& args)
{
	String oldname = args[1].getString();
	String newname = args[2].getString();
	ResultType result = rename(oldname, newname);
	if (result != OK) {
		args.push();
		args.push(getErrorString(result));
		args.push(result);
		return 3;
	}

	args.push(Value(true));
	return 1;
}

ResultType
File::execute(const String& cmd)
{
	if (cmd == "") {
		return BADARGUMENT;
	}

	// do the ACL check
	// TODO: CFM - How do we deal with exec? The command probably does not
	// have a full path because it is a system command, which will use the
	// PATH variable. For now, we will not use the returned allowedPath.
	// But the test will succeed if we have wide open permission and will fail
	// if we have locked down permission. So for now it will work.
	String dummy;
	if (!Engine::getEngine()->isACLAllowed(cmd, ACL_EXEC, dummy)) {
		return PERM;
	}

	int result = ::system(cmd.getString());
	if (result == -1) {
		return (ResultType) errno;
	}

	return (ResultType) result;
}

int
File::_execute(Args& args)
{
	String cmd = args[1].getString();
	args.push((double) execute(cmd));
	return 1;
}
