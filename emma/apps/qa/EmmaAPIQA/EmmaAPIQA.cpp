// EmmaAPIQA.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"

#include "Emma.h"
#include "EmmaString.h"
#include "EmmaIBaseApp.h"
#include "EmmaIInstance.h"
#include "EmmaIContainer.h"

using namespace Emma;

class Container : public IContainer
{
public :
	virtual ResultType startStream( String url, String target, void* custom, bool bRelative  )
	{
		return OK;
	}
	virtual ResultType setProperty(const Id&, const Value&)
	{
		return OK;
	}
	virtual ResultType getProperty(const Id& id, Value& val) const
	{
		return OK;
	}
};

Container gContainer;

void testIBaseApp()
{
	//Test baseapp creation/deletion

	ResultType ret=FAILED;

	IBaseApp* app = IBaseApp::createBaseApp();
	assert(NULL!=app);
	IBaseApp* app2 = IBaseApp::createBaseApp();
	assert(NULL!=app2);
	// Should be singleton
	assert( app == app2 );
	ret = app->destroyBaseApp();
	assert( OK == ret );

	// Test instance creation/deletion
	app = IBaseApp::createBaseApp();
	assert(NULL!=app);
	IInstance* inst= app->createInstance(&gContainer);
	assert(NULL!=inst);
	IInstance* inst2= app->createInstance(&gContainer);
	assert(NULL!=inst2);
	assert(inst!=inst2);

	ret = app->destroyInstance(inst2);
	assert( OK == ret );

	ret = app->destroyInstance(inst);
	assert( OK == ret );

	ret = app->destroyBaseApp();
	assert( OK == ret );

	// Stress test instance creation etc.
	app = IBaseApp::createBaseApp();
	assert(NULL!=app);
	for ( int i=0; i<25; i++)
	{
		inst= app->createInstance(&gContainer);
		assert(NULL!=inst);
		ret = app->destroyInstance(inst);
		assert( OK == ret );
	}
}

void testIInstance()
{



}


int _tmain(int argc, _TCHAR* argv[])
{

	testIBaseApp();
	testIInstance();
	/*testINode();
	testIRender();
	*/	
	return 0;
}

