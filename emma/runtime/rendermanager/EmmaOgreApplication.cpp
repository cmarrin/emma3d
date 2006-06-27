/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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

#include "EmmaRenderManager.h"
#include "Emma.h"
#include "FusionBasic.h"
#include "EmmaIInstance.h"

#include "OgreArchiveManager.h"
#include "OgreRenderSystem.h"

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"
#include "EmmaOgreInstanceSceneSurface.h"
#include "FusionValue.h"

using namespace Emma;
using namespace Fusion;

void OgreLogListener::write( const Ogre::String& name,
							const Ogre::String& message, 
							Ogre::LogMessageLevel lml, 
							bool maskDebug )
{
	if ( myEnabled )
	{
		LogLevelType t = L_INFO;
		switch (lml)
		{
		case Ogre::LML_TRIVIAL: 
			t = L_DEBUG;
			break;
		case Ogre::LML_NORMAL: 
			t = L_DEBUG;
			break;
		case Ogre::LML_CRITICAL: 

			// SceneNode::getAttachedObject exceptions should be ignored since we just check
			// if an asset is already attached to a scene node before actually attaching it
			// and "already exists..." happens when we try to add a directory to the resource manager
			// more than once, which happens all the time.
			if ( message.find("already exists..") >0 || message.find("SceneNode::getAttachedObject") > 0 )
			{
				t = L_DEBUG;
			}
			else
			{
				t = L_ERROR;
			}
			break;
		default:
			assert(0);
		}

		String s = String( message.c_str() );

		int n = (int)s.find('\n');

        // We have one listener for Ogre, but all messages will go to the right instance
		// thanks to the thread-lookup
		if ( -1 == n )
		{ 
			// no new lines
			IInstance::log(t,"ogre  ", s );
		}
		else
		{
			while ( -1 != n )
			{
				String subs = s.getSubString(0,n);
				IInstance::log(t,"ogre  ", subs );
				s.deleteSubString(0,n+1);
				n = (int)s.find('\n');
			}
		}
	}
}

OgreApplication::OgreApplication() :
myRoot(NULL),
myOgreInstances(0),
myRendererType(EMMA_DIRECT3D9),
myMutex(NULL),
myHttpFactory(NULL),
myInitialized(false)
{
}

/// Standard destructor
OgreApplication::~OgreApplication()
{
}

ResultType OgreApplication::initialize()
{
	assert(NULL==myMutex);
	myMutex = new Mutex();
	assert(myMutex);

	myMutex->lock();

	Value root;
	if ( IInstance::getIInstance()->getRoot(root) )
	{
		Value val;
		root.getObject()->getProperty("rendererType", val);
		// set myRendererType
		String r = val.getString();
		if ( r == "DIRECT3D9" )
		{
			myRendererType = EMMA_DIRECT3D9;
		}
		else if ( r == "DIRECT3D7" )
		{
			myRendererType = EMMA_DIRECT3D7;
		}
		else if ( r == "OPENGL" )
		{
			myRendererType = EMMA_OPENGL;
			// opengl has threading issues, crashes if we don't do this
			myOgreLogListener.setEnabled(false);
		}
		else 
		{
			// anything else, means no OGRE Renderer is available on this machine
			IInstance::log(L_ERROR,M_BASE, "Default renderer is set to NULL!");
			myRendererType = EMMA_NULL;
			return FAILED;
		}
	}

	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Loading %s renderer", (myRendererType == EMMA_DIRECT3D9) ? "Direct3D 9.0" : (myRendererType == EMMA_DIRECT3D7) ? "Direct3D 7.0" : "OpenGL" );
	
	bool	bOgreLogging=false;
	Value logValue;
	if ( IInstance::getIInstance()->getSettingsValue("log", logValue) )
	{
		Value val;
		if ( logValue.isObject() && OK == logValue.getObject()->getProperty("graphicsLogFile", val) )
		{
			// set log level
			bOgreLogging = val.getBoolean();
		}
	}

	double t = IInstance::getIInstance()->getCurrentTime();

	//Do not load the plugins.cfg, we will load the plugins manually
	myRoot = new Ogre::Root("","", bOgreLogging ? (Ogre::String( Basic::getenv("$APP_DIR") ) + Ogre::String("Ogre.log")) : (Ogre::String( Basic::getenv("$SYS_DIR") ) + Ogre::String("Ogre.log")) );

	if ( bOgreLogging )	
	{
		// if true
		// register our log listener
		// and then send messages to the right instance
		Ogre::LogManager::getSingleton().addListener(&myOgreLogListener);
	}
	else
	{
		// replace the default log since there is no other way to turn off logging
		Ogre::LogManager::getSingleton().setLogDetail(Ogre::LL_LOW);
	}

	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Loading Ogre plugins");

	if ( OK != _loadPluginsConfigFile())
	{
		return FAILED;
	}

	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Setting Ogre Renderer");

	if ( OK != _pickBestRenderer() ) 
	{
		// now this is a terminal case
		IInstance::getIInstance()->logAndExitEmmaInstanceGracefully();
		return FAILED;
	}

	IInstance::log(L_INFO,M_RENDERMANAGER,"Loaded the %s renderer.",(myRendererType == EMMA_DIRECT3D9) ? "Direct3D 9.0" : (myRendererType == EMMA_DIRECT3D7) ? "Direct3D 7.0" : "OpenGL" );
	// Create any resource listeners (for loading screens)
	//createResourceListener();

	t = IInstance::getIInstance()->getCurrentTime() - t;
	IInstance::log(L_DEBUG,M_RENDERMANAGER,"Ogre main initialization took %lf seconds",t);

#ifdef _DEBUG
	/* Print capabilities of this machine on the logger ??

	    /// Supporta generating mipmaps in hardware
        RSC_AUTOMIPMAP              = 0x00000002,
        RSC_BLENDING                = 0x00000004,
        /// Supports anisotropic texture filtering
        RSC_ANISOTROPY              = 0x00000008,
        /// Supports fixed-function DOT3 texture blend
        RSC_DOT3                    = 0x00000010,
        /// Supports cube mapping
        RSC_CUBEMAPPING             = 0x00000020,
        /// Supports hardware stencil buffer
        RSC_HWSTENCIL               = 0x00000040,
        /// Supports hardware vertex and index buffers
        RSC_VBO                     = 0x00000080,
        /// Supports vertex programs (vertex shaders)
		RSC_VERTEX_PROGRAM          = 0x00000200,
        /// Supports fragment programs (pixel shaders)
		RSC_FRAGMENT_PROGRAM        = 0x00000400,
        /// Supports compressed textures
		RSC_TEXTURE_COMPRESSION     = 0x00000800,
        /// Supports compressed textures in the DXT/ST3C formats
		RSC_TEXTURE_COMPRESSION_DXT = 0x00001000,
        /// Supports compressed textures in the VTC format
		RSC_TEXTURE_COMPRESSION_VTC = 0x00002000,
        /// Supports performing a scissor test to exclude areas of the screen
        RSC_SCISSOR_TEST            = 0x00004000,
        /// Supports separate stencil updates for both front and back faces
        RSC_TWO_SIDED_STENCIL       = 0x00008000,
        /// Supports wrapping the stencil value at the range extremeties
        RSC_STENCIL_WRAP            = 0x00010000,
        /// Supports hardware occlusion queries
        RSC_HWOCCLUSION				= 0x00020000,
        /// Supports user clipping planes
        RSC_USER_CLIP_PLANES		= 0x00040000,
		/// Supports the VET_UBYTE4 vertex element type
		RSC_VERTEX_FORMAT_UBYTE4	= 0x00080000,
		/// Supports infinite far plane projection
		RSC_INFINITE_FAR_PLANE      = 0x00100000,
        /// Supports hardware render-to-texture (bigger than framebuffer)
        RSC_HWRENDER_TO_TEXTURE     = 0x00200000,
        /// Supports float textures and render targets
        RSC_TEXTURE_FLOAT           = 0x00400000,
        /// Supports non-power of two textures
        RSC_NON_POWER_OF_2_TEXTURES = 0x00800000,
		/// Supports 3d (volume) textures
		RSC_TEXTURE_3D				= 0x01000000
		if (mRoot->getRenderSystem()->getCapabilities()->hasCapability(RSC_HWRENDER_TO_TEXTURE))
	*/
#endif

	// Enable Ogre to look up http paths for assets
	assert(NULL == myHttpFactory);
	myHttpFactory = new Ogre::HttpArchiveFactory();
	assert(myHttpFactory);
	Ogre::ArchiveManager::getSingleton().addArchiveFactory( myHttpFactory );

	myInitialized = true;
	myMutex->unlock();

	return OK;
}

ResultType OgreApplication::finalize()
{
	assert(0==myOgreInstances.getNum());
	// Clear OgreInstances
	for (uint32_t i=0; i<myOgreInstances.getNum(); i++) {
		myOgreInstances[i]->finalize();
		delete myOgreInstances[i];
	}
	myOgreInstances.clear();
	
	if (myRoot)
	{
		delete myRoot;
		myRoot = NULL;

		//Ogre::Root* r = Ogre::Root::getSingletonPtr();
		//r = NULL;
	}

	// do not delete this before root !!!
	// root will call this to delete some created http objects
	if ( myHttpFactory )
	{
		delete myHttpFactory;
		myHttpFactory = NULL;
	}

	if ( myMutex )
	{
		delete myMutex;
		myMutex = NULL;
	}

	return OK;
}

OgreInstance* OgreApplication::createOgreInstance(IInstance* i, IWindow* w,RenderManager* rg)
{
	if ( EMMA_NULL == myRendererType ) {
		// cannot instantiate an ogre renderer, just return
		return NULL;
	}
	getMutex()->lock();
	assert( myInitialized );
	OgreInstance* temp = new OgreInstance(myRoot,i,w);
	assert(NULL!=temp);
	if ( NULL != temp ) 
	{
		// Use NULL as the key for the "root" OgreInstance
		assert( -1 == myOgreInstances.find( rg ) );
		if ( -1 != myOgreInstances.find( rg ) ) {
			delete temp;
			temp = NULL;
		}
		else {
			myOgreInstances.insert(rg, temp);
	
			// initialize the OgreInstance
			temp->initialize(this);
		}
	}
	
	getMutex()->unlock();

	return temp;
}

OgreInstance* OgreApplication::createOgreInstanceSceneSurface(IInstance* i, 
															  OgreInstance* p, 
															  IObject* o, 
															  IRenderableGroup* r, 
															  String& t)
{
	if ( EMMA_NULL == myRendererType ) {
		// cannot instantiate an ogre renderer, just return
		return NULL;
	}

	getMutex()->lock();
	
	OgreInstance* temp = new OgreInstanceSceneSurface(myRoot,i,p,o,r,t);
	assert(NULL!=temp);
	if ( NULL != temp ) {
	
		myOgreInstances.insert(r, temp);

		// initialize the OgreInstance
		temp->initialize(this);
	}
	
	getMutex()->unlock();

	return temp;
}

// Returns the number of OgreInstances left in the lookup table
uint32_t OgreApplication::destroyOgreInstance(void* key)
{
	int32_t index = myOgreInstances.find( key );
	assert(index>=0);
	if ( index >= 0 )
	{
		myOgreInstances[index]->finalize();
		delete myOgreInstances[index];
		myOgreInstances.removeKey(key);
	}

	return ( myOgreInstances.getNum() );
}

OgreInstance* OgreApplication::getOgreInstance( void *key )
{
	int32_t index = myOgreInstances.find( key );
	// the ogre instance might have been cleaned out of the lookup table
	if ( index < 0 )
	{
		return NULL;
	}
	else
	{
		return myOgreInstances[index];
	}
}

ResultType 
OgreApplication::_loadPluginsConfigFile() 
{ 
	ResultType ret = OK;


	try { 
		myRoot->loadPlugin("Plugin_CgProgramManager");  
	} 
	catch(Ogre::Exception& e) { 
		IInstance::log(L_WARNING,M_RENDERMANAGER,"Unable to load the CG Program Manager : %hs",e.getFullDescription().c_str()); 
		ret = FAILED;
	} 

	try { 
		myRoot->loadPlugin("Plugin_ParticleFX");  
	} 
	catch(Ogre::Exception& e) { 
		IInstance::log(L_WARNING,M_RENDERMANAGER,"Unable to load the ParticleFX Manager : %hs",e.getFullDescription().c_str()); 
		ret = FAILED;
	} 
	return ret;

	/*try { 
		myRoot->loadPlugin("Plugin_BSPSceneManager.dll");  
	} 
	catch(Ogre::Exception& e) { 
		IInstance::log(L_WARNING,M_RENDERMANAGER,"Unable to load the BSP Scene Manager : %hs",e.getFullDescription().c_str()); 
		ret = FAILED;
	} 

	try { 
		myRoot->loadPlugin("Plugin_OctreeSceneManager.dll");  
	} 
	catch(Ogre::Exception& e) { 
		IInstance::log(L_WARNING,M_RENDERMANAGER,"Unable to load the Octree Scene Manager : %hs",e.getFullDescription().c_str()); 
		ret = FAILED;
	}*/

#ifdef NEVER
#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32 
	HRESULT hr; 
	DWORD dwDirectXVersion = 0; 
	TCHAR strDirectXVersion[10]; 

	hr = GetDXVersion( &dwDirectXVersion, strDirectXVersion, 10 ); 
	if( SUCCEEDED(hr) ) { 
		ostringstream dxinfoStream; 
		dxinfoStream << "DirectX version: " << strDirectXVersion; 
		LogManager::getSingleton().logMessage(dxinfoStream.str()); 

		if(dwDirectXVersion >= 0x00090000) { 
			try { 
				ogreRoot->loadPlugin("RenderSystem_Direct3D9"); 
			} 
			catch(Ogre::Exception& e) { 
				IInstance::log(LINFO,RENDERMANAGER,L"Unable to load the D3D9 RenderSystem: %hs",e.getFullDescription().c_str()); 
			} 
		} 
	} 
#endif
#endif // NEVER
}

/** Configures the application - returns false if the user chooses to abandon configuration. */
ResultType OgreApplication::_pickBestRenderer(void)
{
	ResultType retValue = FAILED;

	if ( FAILED == (retValue = _pickRenderer()) )
	{
		// current renderer failed to load
		// try another one

		if ( EMMA_DIRECT3D9 == myRendererType )
		{
			myRendererType = EMMA_OPENGL;
		}
		else if ( EMMA_DIRECT3D7 == myRendererType )
		{
			myRendererType = EMMA_OPENGL;
		}
		else if ( EMMA_OPENGL == myRendererType )
		{
			myRendererType = EMMA_DIRECT3D9;
		}
		// try to load this new renderer
		IInstance::log(L_WARNING,M_RENDERMANAGER,"Default renderer failed to load. Trying %s renderer", (myRendererType == EMMA_DIRECT3D9) ? "Direct3D 9.0" : (myRendererType == EMMA_DIRECT3D7) ? "Direct3D 7.0" : "OpenGL" );

		// set root.rendererType to the new type 
		// so if the application checks it, it doesn't get confused
		// e.g. root.rendererType = "OpenGL"
		Value root;
		if ( IInstance::getIInstance()->getRoot(root) )
		{
			Value val;
			root.getObject()->setProperty("rendererType", 
				(myRendererType == EMMA_OPENGL) ? Value("OpenGL") : Value("DIRECT3D9")) ;
		}

		retValue = _pickRenderer();
	}
	return retValue;
}

ResultType OgreApplication::_pickRenderer()
{
	// Just try to load dx9 wihout checking for now
	// If we try to check, then we have to link with dx libs here
	if ( EMMA_DIRECT3D9 == myRendererType )
	{
		String ver = Fusion::Basic::getRegistryValue("SOFTWARE\\Microsoft\\DirectX\\","Version");
		// should be 4.09.00.0904 or more
		if ( ver.compare("4.09.00.0904") < 0 )
		{
			IInstance::log(L_ERROR,M_RENDERMANAGER,"You need DirectX 9.0c or later for the D3D9 RenderSystem! Please install it and try again"); 
			return FAILED;
		}
		else
		{
			try { 
				myRoot->loadPlugin("RenderSystem_Direct3D9"); 
			} 
			catch(Ogre::Exception& e) { 
				IInstance::log(L_ERROR,M_RENDERMANAGER,"Unable to load the D3D9 RenderSystem: %hs", e.getFullDescription().c_str()); 
				return FAILED;
			} 
		}
	}
	else if ( EMMA_DIRECT3D7 == myRendererType )
	{
		try { 
			myRoot->loadPlugin("RenderSystem_Direct3D7"); 
		} 
		catch(Ogre::Exception& e) { 
			IInstance::log(L_ERROR,M_RENDERMANAGER,"Unable to load the D3D7 RenderSystem: %hs", e.getFullDescription().c_str()); 
			return FAILED;
		} 
	}
	else if ( EMMA_OPENGL == myRendererType )
	{
		try {  
			myRoot->loadPlugin("RenderSystem_GL");  
		} 
		catch(Ogre::Exception& e) { 
			IInstance::log(L_ERROR,M_RENDERMANAGER,"Unable to load the OpenGL RenderSystem: %hs",e.getFullDescription().c_str()); 
			return FAILED;
		} 
	}
	else
	{
		assert(0);
	}



	// Do not show the config dialog, 
	// Set render system to D3D9 (loop through available and find one with 3D9 in the name)
	Ogre::RenderSystem *currentRenderSystem = NULL;
	Ogre::RenderSystemList *rl = Ogre::Root::getSingleton().getAvailableRenderers();
	Ogre::String str;
	for (Ogre::RenderSystemList::iterator it = rl->begin(); it != rl->end(); ++it) {
		currentRenderSystem = (*it);
		str = currentRenderSystem->getName().c_str();

		if ( EMMA_DIRECT3D9 == myRendererType )
		{
			if ( (int)str.find("3D9") > 0 )
			{
				break;
			}
		}
		else if ( EMMA_DIRECT3D7 == myRendererType )
		{
			if ( (int)str.find("3D7") > 0 )
			{
				break;
			}
		}
		else if ( EMMA_OPENGL == myRendererType )
		{
			if ( (int)str.find("GL") > 0 )
			{
				break;
			}
		}
		else
		{
			assert(0);
		}
	}

	if ( NULL == currentRenderSystem )
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER,"Could not load default renderer!");
		return FAILED;
	}

	if ( EMMA_DIRECT3D9 == myRendererType )
	{
		try 
		{
			// preserve the floating point precision
			currentRenderSystem->setConfigOption("Floating-point mode","Consistent");
		}
		catch ( Ogre::Exception& )
		{
			// opengl throws an exception here, just continue
		}
	}

	try 
	{
		Ogre::Root::getSingleton().setRenderSystem(currentRenderSystem);
	}
	catch (Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER,"Could not load default renderer! : %hs", e.getFullDescription().c_str() );
		return FAILED;
	}

	myRoot->initialise(false);

	return OK;
}
