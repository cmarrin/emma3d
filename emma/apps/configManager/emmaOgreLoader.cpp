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

#include "EmmaOgreLoader.h"
#include "EmmaConfigManager.h"

#include "FusionBasic.h"

#include <stdio.h>

using namespace Ogre;
using namespace Emma;
using namespace Fusion;

OgreLoader::OgreLoader(LPWSTR n,LPWSTR o) :
myRoot(NULL),
myRendererType(EMMA_DIRECT3D9),
myLogFileName(n),
myOutputPath(o),
myOSMajorVersion(0),
myOSMinorVersion(0),
myDirectXVersion(0)
{
	_initialize();
}

/// Standard destructor
OgreLoader::~OgreLoader()
{
	_finalize();
}

void OgreLoader::log(char*s)
{
	logSystem(s);

	if ( myFP )
	{
		fprintf(myFP,s);
		fflush(myFP);
	}
}

ResultType OgreLoader::_initialize()
{
	String* logFileName = new String( myLogFileName );

	if ( !logFileName->isEmpty() )
	{
		myFP = fopen( logFileName->c_str(),"wt");
	}

	log("Emma Configuration Manager\n\n");

	// log date
	char tmpbuf[128];
    _strdate( tmpbuf );
    log(tmpbuf);
	log(" - ");
	_strtime( tmpbuf );
    log(tmpbuf);
	log("\n\n");

	// print the operating system information
	log("Running on \"");
	logOperatingSystem(this, myOSMajorVersion, myOSMinorVersion);
	log("\"\n\n");

	myDirectXVersion = logDirectXVersion(this);

	log("\nCreating Ogre root...");
	

	//Do not load the plugins.cfg, we will load the plugins manually
	myRoot = new Ogre::Root("","", Ogre::String("Ogre.log") );

	log("done\n");

	// replace the default log since there is no other way to turn off logging
	Ogre::LogManager::getSingleton().setLogDetail(Ogre::LL_LOW);

	log("Loading Ogre plugins...");
	// Just try to load dx9 wihout checking for now
	// If we try to check, then we have to link with dx libs here
	try { 
		myRoot->loadPlugin("RenderSystem_Direct3D9"); 
	} 
	catch(Ogre::Exception&) { 
		log("\nUnable to load the D3D9 RenderSystem for testing\n");
	} 
	try { 
		myRoot->loadPlugin("RenderSystem_Direct3D7"); 
	} 
	catch(Ogre::Exception&) { 
		log("\nUnable to load the D3D7 RenderSystem for testing\n");
	} 
	try {  
		myRoot->loadPlugin("RenderSystem_GL");  
	} 
	catch(Ogre::Exception&) { 
		log("\nUnable to load the OpenGL RenderSystem for testing\n");
	} 

	log("done\n");

	log("Checking capabilities of all renderers\n\n");

	RenderSystemList* lstRend;
    RenderSystemList::iterator pRend;
    ConfigOptionMap opts;

    // Get all render systems
    lstRend = Root::getSingleton().getAvailableRenderers();
    pRend = lstRend->begin();            
    while (pRend != lstRend->end())
    {
        log((char*)(*pRend)->getName().c_str());
		log("\n---------------------------------------------------------------------------\n\n");

        // Refresh Options
        // Get options from render system
        opts = (*pRend)->getConfigOptions();

        // Iterate through options
        ConfigOptionMap::iterator pOpt = opts.begin();
		Ogre::String strLine;
        while( pOpt!= opts.end() )
        {
            strLine = pOpt->second.name + ": " + pOpt->second.currentValue;
            log( (char*)(strLine.c_str()) );
			log("\n");
            ++pOpt;
        }

		log("\n");

        // Check capabilities
		// we need to instantiate a window with this renderer to find its capabilities
		//const RenderSystemCapabilities* caps = (*pRend)->getCapabilities();
		//_logCapabilities(caps);
		//log("\n\n");

		++pRend;
    }

	log("\n\n");

	return OK;
}

ResultType OgreLoader::_finalize()
{
	if (myRoot)
	{
		delete myRoot;
		myRoot = NULL;
	}

	if ( myFP )
	{
		fclose(myFP);
		myFP = NULL;
	}

	return OK;
}

void OgreLoader::_logCapabilities(const RenderSystemCapabilities* caps)
{
	char *s = "supported\n";
	char *n = "not supported\n";

	log("Generating mipmaps in hardware                             : ");log(caps->hasCapability(RSC_AUTOMIPMAP) ? s : n );
	log("Blending                                                   : ");log(caps->hasCapability(RSC_BLENDING) ? s : n );
	log("Anisotropic texture filtering                              : ");log(caps->hasCapability(RSC_ANISOTROPY) ? s : n );
	log("Fixed-function DOT3 texture blend                          : ");log(caps->hasCapability(RSC_DOT3) ? s : n );
	log("Cube mapping                                               : ");log(caps->hasCapability(RSC_CUBEMAPPING) ? s : n );
	log("Hardware stencil buffer                                    : ");log(caps->hasCapability(RSC_HWSTENCIL) ? s : n );
	log("Hardware vertex and index buffers                          : ");log(caps->hasCapability(RSC_VBO) ? s : n );
	log("Vertex programs (vertex shaders)                           : ");log(caps->hasCapability(RSC_VERTEX_PROGRAM) ? s : n );
	log("Fragment programs (pixel shaders)                          : ");log(caps->hasCapability(RSC_FRAGMENT_PROGRAM) ? s : n );
	log("Compressed textures                                        : ");log(caps->hasCapability(RSC_TEXTURE_COMPRESSION) ? s : n );
	log("compressed textures in the DXT/ST3C formats                : ");log(caps->hasCapability(RSC_TEXTURE_COMPRESSION_DXT) ? s : n );
	log("Compressed textures in the VTC format                      : ");log(caps->hasCapability(RSC_TEXTURE_COMPRESSION_VTC) ? s : n );
	log("Performing a scissor test to exclude areas of the screen   : ");log(caps->hasCapability(RSC_SCISSOR_TEST) ? s : n );
	log("Separate stencil updates for both front and back faces     : ");log(caps->hasCapability(RSC_TWO_SIDED_STENCIL) ? s : n );
	log("Wrapping the stencil value at the range extremeties        : ");log(caps->hasCapability(RSC_STENCIL_WRAP) ? s : n );
	log("Hardware occlusion queries                                 : ");log(caps->hasCapability(RSC_HWOCCLUSION) ? s : n );
	log("User clipping planes                                       : ");log(caps->hasCapability(RSC_USER_CLIP_PLANES) ? s : n );
	log("The VET_UBYTE4 vertex element type                         : ");log(caps->hasCapability(RSC_VERTEX_FORMAT_UBYTE4) ? s : n );
	log("Infinite far plane projection                              : ");log(caps->hasCapability(RSC_INFINITE_FAR_PLANE) ? s : n );
	log("Hardware render-to-texture (bigger than framebuffer)       : ");log(caps->hasCapability(RSC_HWRENDER_TO_TEXTURE) ? s : n );
	log("Float textures and render targets                          : ");log(caps->hasCapability(RSC_TEXTURE_FLOAT) ? s : n );
	log("Non-power of two textures                                  : ");log(caps->hasCapability(RSC_NON_POWER_OF_2_TEXTURES) ? s : n );
	log("3d (volume) textures                                       : ");log(caps->hasCapability(RSC_TEXTURE_3D) ? s : n );
}


int OgreLoader::pickBestRenderer()
{
	int retCode = 1;

	// the logic in here should be build over a period of time with trial and errors on various machines

	// for testing
	if ( "" != Fusion::Basic::getenv("EMMAFORCEFAIL") )
	{
		retCode = _saveRendererInLocalLua("NULL");

		// return error code on purpose for testing
		return 1;
	}
	// end for testing

	if ( myDirectXVersion >= 0x00090000 )
	{
		// directx 9 is installed, proceed with dx9
		retCode = _saveRendererInLocalLua("DIRECT3D9");
	}
	else
	{
		// set opengl as default
		retCode = _saveRendererInLocalLua("OPENGL");
	}

	return retCode;
}


int OgreLoader::_saveRendererInLocalLua(char* rString)
{
	int retCode = 1;

	log("\n\nSetting ");
	log(rString);
	log(" as the default renderer!\n\n");

	Fusion::String localDotLua = myOutputPath;

	if ( localDotLua.getLength() > 0 )
	{
		localDotLua += "/";
	}
	localDotLua += "local.lua";

	log("writing ");
	log((char*)(localDotLua.c_str()));

	FILE* fin = fopen(localDotLua.c_str(),"rt");

	char s[1024];

	if ( NULL == fin )
	{
		// no existing local.lua file
		FILE* fout= fopen(localDotLua.c_str(),"wt");
		if ( fout )
		{
			fputs("root.rendererType = \"",fout);
			fputs(rString,fout);
			fputs("\"",fout);
			fclose(fout);
			retCode = 0;
		}
	}
	else
	{
		// existing local.lua file

		Fusion::String localDotLuaDotOut = myOutputPath;
		if ( localDotLuaDotOut.getLength() > 0 )
		{
			localDotLuaDotOut += "/";
		}
		localDotLuaDotOut += "local.lua.out";


		FILE* fout= fopen(localDotLuaDotOut.c_str(),"wt");
		if ( fout )
		{

			while ( NULL != fgets(s,1024,fin) )
			{
				if ( strncmp(s,"root.rendererType",17) )
				{
					// skip the renderer line
					fputs(s,fout);
				}
			}
			fputs("root.rendererType = \"",fout);
			fputs(rString,fout);
			fputs("\"",fout);

			fclose(fin);
			fclose(fout);

			// remove localBackup.lua
			Fusion::String localBackupDotLua = myOutputPath;
			if ( localBackupDotLua.getLength() > 0 )
			{
				localBackupDotLua += "/";
			}
			localBackupDotLua += "localBackup.lua";


			if ( 0 != remove(localBackupDotLua.c_str() ) )
			{
				log("Could not remove old localBackup.lua\n");
			}

			// rename local.lua to localBackup.lua
			if ( 0 != rename(localDotLua.c_str(), localBackupDotLua.c_str()) )
			{
				log("Could not rename old local.lua\n");
			}
			// rename local.lua.out to local.lua
			if ( 0 != rename(localDotLuaDotOut.c_str(), localDotLua.c_str()) )
			{
				log("Could not rename old local.lua\n");
			}

			retCode = 0;
		}
	}

	return retCode;
}
