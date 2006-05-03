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

#include "EmmaStream.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"
#include "FusionFile.h"
#include "EmmaExtension.h"

using namespace Emma;
using namespace Fusion;

ResultType
Stream::initializeClass()
{
	registerFunction("renderImage", &Stream::renderImage);
	registerFunction("renderSound", &Stream::renderSound);
	registerFunction("renderObject", &Stream::renderObject);
	registerFunction("getFileBase", &Stream::getFileBase);
	return OK;
}

ResultType
Stream::finalizeClass()
{
	return OK;
}

ResultType
Stream::initialize()
{
	// params are (defaults in parentheses):
	//
	// self
	// File        - File object
	//
	Args args(getEngine());

	if (args.getNum() > 1) {
		// the default implementation of a stream will read in
		// a .lua file or a .emx (native) file and make the
		// resulting ctor (prototype) object available when 
		// calling renderObject().
		File* file = dynamic_cast<File*>(args.getObject(2));
		if (file == NULL) {
			setStatus("LOADED");
			myFileBase = "";
			return OK;
		}

		Value val;
		file->getProperty("filename", val);
		String filename = val.getString();
		int32_t last = filename.last('/');
		myFileBase = (last >= 0) ? filename.getSubString(0, last) : "";

		file->getProperty("mimetype", val);

		String mt = val.getString();
		if (mt == "text/lua" || mt == "text/x-lua" || mt == "application/x-lua-compiled" ||
					mt == "application/lua" || mt == "application/x-lua") {
			// parse the lua file
			// pass in a proto to be loaded with the evaluated file
			// TODO: CFM - We need to load in the background
			String name = "@";
			name += filename;

			// pass the appropriate environment
			Value env = getautofenv();

			getEngine()->load(file->getDataStream(), val, env, name.getString());

			// if this is a protonode, set the filebase
			if (val.getObject() != NULL) {
				val.getObject()->setProperty("__filebase", myFileBase);
			}

			setObject(val.getObject());
		}
		else if (mt == "application/x-emma-native") {
			setObject(NULL);

			assert(file->isNative());
			if (!file->isNative()) {
				return FAILED;
			}

			file->getProperty("filename", val);
			String path = val.getString();

			IObject* (*f)(IInstance* i) = reinterpret_cast<IObject* (*)(IInstance* i)>(file->getSymbol("EmmaRegisterFunction"));
			if (f != NULL) {
				IObject* o = f(IInstance::getIInstance());

				if (o != NULL) {
					// In order for the loader to get properly deleted
					// the created object must be derived from Extension.
					Extension* ext = dynamic_cast<Extension*>(o);
					assert(ext != NULL);
					if (ext == NULL) {
						IInstance::log(L_ERROR,M_BASE,
							"'%s' is not derived from Extension", path.getString());
						IInstance::log(L_ERROR,M_BASE,
							"    module will not be unloaded on exit");
					}
					else {
						ext->setLoader(file);
					}
				}

				setObject(o);
				Object* obj = dynamic_cast<Object*>(o);
				if (obj != NULL) {
					// the obj is ref'ed by the constructor, now that
					// we are pointing to it in the setObject() call
					// we can get rid of that
					obj->unref();
				}
			}
			else {
				IInstance::log(L_ERROR,M_BASE,
								"Module %s does not export EmmaRegisterFunction, could not load it",
								path.getString());
			}
		}
		else {
			// call any Lua initialize() function
			Value result;
			if (callProperty("initialize", result, Value(file)) == NOTFOUND) {
				IInstance::log(L_ERROR,M_BASE, "Invalid mimetype for base Stream: %s", mt.getString());
				IInstance::log(L_ERROR,M_BASE, "    filename: %s", filename.getString());
			}
		}
	}

	setStatus("LOADED");
	return OK;
}

bool
Stream::setStatus(const String& status)
{
	// set our loadStatus and __loadStatus of all the clients to status. 
	// If final status (LOADED or FAILED), remove all the clients from the clients list
	setProperty("loadStatus", status);

	Value val;
	getProperty("clients", val);
	if (val.isObject()) {
		bool isFinal = status == "LOADED" || status == "FAILED";
		IObject* clients = val.getObject();
		clients->getProperty("length", val);
		int32_t len = val.getInt32();

		for (int32_t i = 0; i < len; ++i) {
			clients->getProperty(Id(i), val);
			if (val.isObject()) {
				val.getObject()->setProperty("__loadStatus", status);
			}
			if (isFinal) {
				clients->setProperty(Id(i), Value());
			}
		}
	}

	return true;
}

IObject*
Stream::getObject()
{
	if (myObject != 0) {
		Args args(getEngine());
		args.pushRef(myObject);
		Value val;
		args.get(-1, val);
		args.pop();
		return val.getObject();
	}

	return NULL;
}

void
Stream::setObject(IObject* o)
{
	// toss the old object, if needed
	Args args(getEngine());

	if (myObject != 0) {
		args.unref(myObject);
		myObject = 0;
	}

	// store the new object
	IObject* obj = dynamic_cast<IObject*>(o);
	if (obj != NULL) {
		// this is an object, save it in the Lua registry
		args.push(obj);
		myObject = args.ref();
	}
}
