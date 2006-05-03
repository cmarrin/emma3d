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
#include "EmmaBaseApp.h"
#include "EmmaInstance.h"
#include "EmmaMatrix.h"
#include "FusionDataStream.h"
#include "FusionArgs.h"
#include "FusionBasic.h"

using namespace Emma;
using namespace Fusion;

// For windows thread local storage
// ms-help://MS.VSCC.2003/MS.MSDNQTR.2003FEB.1033/dllproc/base/using_thread_local_storage_in_a_dynamic_link_library.htm

BaseApp*		BaseApp::mySingletonThis = 0;
AudioManager*	BaseApp::myAudioManager = NULL;

Fusion::ResultType
BaseApp::MyThread::execute()
{
	// create a Lua engine
	Args args;
	args.open();

	// MA - added this to enable loading from the mozilla plugin
	Instance::setLuaEnvironment(args);

	// require "emma" to get a pointer to the Instance
	args.pushProperty("require");
	args.push("emma");
	if (args.call(1,1) != 0) {
		String err = args[-1].getString();
		args.pop();
		assert(false);
		IInstance::log(L_ERROR,M_BASE,"require \"emma\" failed: %s", err.getString());
		return FAILED;
	}

	// get the instance pointer from emma
	args.pushProperty("__emma", -1);
	Instance** inst = static_cast<Instance**>(args[-1].getUserData());
	assert(NULL!=inst);
	if (inst != NULL) {
		myInstance = *inst;
		Value val;
		myInstance->getIEngine()->eval(myEvalStr, val, Value(), Value(), "", true);
	}

	// tell BaseApp we are done starting
	myStartGate.open();

	// set the filename
	myInstance->setRootFileName(myFileName);

	// run the render loop
	myInstance->run();

	args.close();

	myFinishGate.open(); 

	return OK;
}

// this is a simple C stub so that emma.dll can be loaded dynamically
extern "C" {

	EMMADIRECT_EXPORT IBaseApp* createBaseApp(const char* appPath)
	{
		String p = appPath;

		return IBaseApp::createBaseApp(p);
	}

}

IBaseApp*
IBaseApp::createBaseApp(const String& appPath)
{
	if ( NULL == BaseApp::mySingletonThis )
	{
		Logger::setUnhandledExceptionFilter(true);

		BaseApp::mySingletonThis = new BaseApp();
		assert( BaseApp::mySingletonThis );
		BaseApp::mySingletonThis->_initialize(appPath);
	}

	assert( NULL!=BaseApp::mySingletonThis );

	return BaseApp::mySingletonThis;
}	

BaseApp::BaseApp()
{
	assert( NULL == BaseApp::mySingletonThis );
}

BaseApp::~BaseApp()
{
	if ( myAudioManager )
	{
		delete myAudioManager;
		myAudioManager = NULL;
	}

	Matrix::cleanSingletons();

	Logger::setUnhandledExceptionFilter(false);

	assert( this == BaseApp::mySingletonThis );
	BaseApp::mySingletonThis = NULL;
}

void BaseApp::_initialize(const String& appPath)
{
	assert(myThreads.getNum() == 0);
	myThreads.clear();

	// The baseapp registers itself as the handler of http, using the curl library
	// the embedding application can then override this by registering itself and replacing this
	DataStream::addProtocolHandler("http", &myHttpFactory);
	DataStream::addProtocolHandler("https", &myHttpFactory);

	Instance::setAppEnvironment("emma", appPath);
}

void BaseApp::_finalize()
{
	DataStream::removeProtocolHandler("http");
	DataStream::removeProtocolHandler("https");
	assert(myThreads.getNum() == 0);
}

ResultType BaseApp::destroyBaseApp()
{
	// check if there are any alive instances
	_finalize();

	if (myThreads.getNum() > 0)
	{
		// There are still alive instances, cannot delete app
		return FAILED;
	}

	delete this;

	return OK;
}

IInstance* BaseApp::createInstance(const Fusion::String& filename, const String& evalstr)
{
	// Spawn a thread and run a Lua engine in that
	// thread, passing a stub lua function to execute
	// This stub will require "emma" load the passed
	// content and then run the render loop until an
	// event comes in to cause it to terminate.
	MyThread* thread = new MyThread(filename, evalstr);
	thread->start();

	// wait on the creation of the instance and
	// then add it to the instance list
	thread->waitForStart();

	if (!thread->getInstance()->isFilterMode()) {
		thread->getInstance()->getLogger()->initialize();
	}

	myThreads.append(thread);		

	return thread->getInstance();
}

ResultType
BaseApp::destroyInstance(IInstance* inst)
{
	assert(inst);

	inst->requestTerminate();

	// find instance
	MyThread* thread = NULL;

	for (uint32_t i = 0; i < myThreads.getNum(); ++i) {
		thread = myThreads[i];
		if (thread != NULL && thread->getInstance() == inst) {
			break;
		}
	}

	myThreads.removeItem(thread);

	// delete the thread object, this will wait until the
	// associated thread exits
	delete thread;

	return OK;
}

