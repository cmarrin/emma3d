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

#include "EmmaMeshTranslator.h"
#include "EmmaIInstance.h"
#include "EmmaIRenderManager.h"
#include "FusionFile.h"
#include "FusionEngine.h"
#include "FusionBasic.h"
#include "EmmaNode.h"

extern "C" {
	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Emma::MeshTranslator::newClassObject();
	}
}

#include <Ogre.h>

using namespace Emma;
using namespace Fusion;

MeshTranslator::MeshTranslator()
{
}

MeshTranslator::~MeshTranslator()
{
}

ResultType
MeshTranslator::initializeClass()
{
	// Tell this instance we will handle 'mesh' streams.
	return IInstance::getIInstance()->registerStreamHandler("mesh", "model/mesh", this);
}

ResultType
MeshTranslator::finalizeClass()
{
	return IInstance::getIInstance()->unregisterStreamHandler("mesh", "model/mesh");
}

ResultType
MeshTranslator::initialize()
{
		/* Sample output
		return class(Group, function(self)
			function __initialize(self,o)
				children = {
					Shape {
						TOP = self,
						translation = {
							-2.000000,-4.000000,-6.000000
						},
						rotation = {
							0.000000,1.000000,0.000000,3.500000
						},
						scale = {
							0.050000,0.050000,0.050000
						},
						geometry = MeshInline {
							TOP = self,
							url = "../assets/ninja.mesh",
							assetURLs = "../assets/ninja.material",
							currentAnimations = MeshAnimation {
								TOP = self,
								name = "Walk"
							},
							timer = Timer {
								TOP = self,
								loop = true
							}
						}
					}
				}
				initPropsFromTable(self,o)
			end
		end)
		*/

	char* szTemplate = 
		"return class(Group, function(self) \n"
	"	function __initialize(self,o)\n"
	"	   children = { \n"
	"		   Shape { \n"
	"  			  TOP = self,\n"
	"			   geometry = MeshInline {	url = \"%s\", \n"
	"										TOP = self,\n"
	"			    	    				assetURLs = { %s }, \n"
	"				        			    %s"
	"						    			timer = Timer { loop = true }}, \n"
	"			   translation = { %f, %f , %f },\n"
	"			   scale = { %f, %f, %f }\n"
	"		   }\n"
	"	   }\n"
	"      initPropsFromTable(self,o)\n"
	"   end\n"
	"end)\n"
	;
#define BUF_SIZE 16384

	char* szAnimTemplate = "currentAnimations = { MeshAnimation { name = \"";
	char* szAnimTemplate2 = "\" } }, \n";

//	Viewpoint { position = { %f, %f , %f }}\n \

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
			// load the mesh file
			// find its bounding box
			// set the viewpoint accordingly
			// and send to emma

			// get the mesh file name
			Value val;
			file->getProperty("filename", val);
			String filename = val.getString();

			// get the path and name of the file
			int32_t last = filename.last('/');
			String onlyFilePath = filename.getSubString(0, last);
			String onlyFileName = filename.getSubString(last+1,filename.length());

			// set the file base
			setFileBase((last >= 0) ? onlyFilePath : "");

			// data stream to pass the data to Emma
			DataStream ds;

			// get the names of all .material, .program, .cg files in the same directory
			String assetURLsString = _getAssetURLsString(onlyFilePath);

			assert(IInstance::getIInstance()->getRenderManager());

			Ogre::Mesh* mesh = (Ogre::Mesh*)IInstance::getIInstance()->getRenderManager()->getMeshInfo(filename);

			if ( mesh )
			{
				Ogre::AxisAlignedBox bb = mesh->getBounds();
				Ogre::Vector3 min = bb.getMinimum();
				Ogre::Vector3 max = bb.getMaximum();

				//IInstance::log(L_ERROR, ".mesh ", "min %f %f %f , max %f %f %f", min.x, min.y, min.z, max.x,max.y,max.z);

				//  normalize the model coordinates without distortion
				float scale = 1.0/(max.x - min.x);
				scale = ( scale < 1.0/(max.y - min.y) ) ? scale : 1.0/(max.y - min.y);
				scale = ( scale < 1.0/(max.z - min.z) ) ? scale : 1.0/(max.z - min.z);
				
				scale *= 8.0f;

				IInstance::log(L_INFO, "meshtr", "Skeleton : %s", mesh->getSkeletonName().c_str()  );

				// also report the material names used by this mesh
				//TODO 	getNumSubMeshes (void) const
				//SubMesh * 	getSubMesh (unsigned short index) const

				// get the list of animations
				String animString;
				Ogre::SkeletonPtr skeletonPtr = mesh->getSkeleton();

				IInstance::log(L_INFO, "meshtr", "<emma version=\"0.6\">\n<n class=\"Shape\" translation=\"%f %f %f\" scale=\"%lf %lf %lf\">\n"
			        "<f name=\"geometry\">\n"
					"  <n class=\"MeshInline\">\n"
					"    <f name=\"url\">\"%s\"</f>\n"
					"    <f name=\"assetURLs\">\"%s.material\"</f>\n"
					"    <f name=\"currentAnimations\">",
					-((max.x+min.x)/2.0)*scale, -((max.y+min.y)/2.0)*scale, -((max.z+min.z)/2.0)*scale,
					scale, scale, scale,
					mesh->getName().c_str(),
					mesh->getName().c_str()
				  );
				if ( !skeletonPtr.isNull() )
				{
					// print the names of all the animations of this mesh
					unsigned short n =	skeletonPtr->getNumAnimations();
					for ( int i=0; i<n; i++ )
					{
						IInstance::log(L_INFO, "meshtr","      <n class=\"MeshAnimation\" enabled=\"false\" name=\"%s\"/>",
								skeletonPtr->getAnimation (i)->getName().c_str());
					}

					IInstance::log(L_INFO, "meshtr", "    </f>\n"
										"    <f name=\"timer\">\n"
										"      <n class=\"Timer\" loop=\"true\"/>\n"
										"    </f>\n"
								    	"  </n>\n</f>\n</n>\n</emma>");

					// set the first one as the default animation
					Ogre::Animation * anim = skeletonPtr->getAnimation (0);
					String animName = anim->getName().c_str();
					if ( anim )
					{
						animString = String(szAnimTemplate) + animName;
						animString = animString + String(szAnimTemplate2);
					}
				}

				// write into the temp file
				char szBuf[BUF_SIZE];
				snprintf(szBuf, BUF_SIZE, szTemplate, 
					onlyFileName.c_str(), 
					assetURLsString.c_str(),
					animString.c_str(),
					-((max.x+min.x)/2.0)*scale, -((max.y+min.y)/2.0)*scale, -((max.z+min.z)/2.0)*scale,
					scale, scale, scale);
				
				ds.openString( String(szBuf) );

				//IInstance::log(L_ERROR, ".mesh ", szBuf);

				// pass the appropriate environment
				Object::pushautofenv(args);
				Value env = args[-1];
				args.pop();

				// send resultant string to Lua for parsing
				String name = "@";
				name += filename;
				getEngine()->load(&ds, val, env, name.getString());
				setObject(val.getObject());

				// close the file handle
				ds.close();
			}
			else
			{
				IInstance::log(L_ERROR, ".mesh ", "Could not load \"%s\"",filename.c_str() );
			}
		}
	}

	setStatus("LOADED");
	return OK;
}

String MeshTranslator::_getAssetURLsString(String path)
{
	String retString;

	//open the directory and get the names of all the
	// .material
	// .program
	// .cg
	// files.

	Vector<String> vecFiles;

	//Search path for '.material' files including subdirectories
	if ( 0 == Basic::searchDirectory(vecFiles, path, "material", false) )
	{
		// found some, add them to the return string
		for(std::vector<String>::iterator iterFile = vecFiles.begin();
			iterFile != vecFiles.end();
			++iterFile)
		{
			String found = *iterFile;
			size_t i = found.last('\\');
			retString = retString + "\"" + found.substr(i+1, found.length()) + "\", ";
		}
	}

	//Search path for '.program' files including subdirectories
	if ( 0 == Basic::searchDirectory(vecFiles, path, "program", false) )
	{
		// found some, add them to the return string
		for(std::vector<String>::iterator iterFile = vecFiles.begin();
			iterFile != vecFiles.end();
			++iterFile)
		{
			String found = *iterFile;
			size_t i = found.last('\\');
			retString = retString + "\"" + found.substr(i+1, found.length()) + "\", ";
		}
	}

	//Search path for '.cg' files including subdirectories
	if ( 0 == Basic::searchDirectory(vecFiles, path, "cg", false) )
	{
		// found some, add them to the return string
		for(std::vector<String>::iterator iterFile = vecFiles.begin();
			iterFile != vecFiles.end();
			++iterFile)
		{
			String found = *iterFile;
			size_t i = found.last('\\');
			retString = retString + "\"" + found.substr(i+1, found.length()) + "\", ";
		}
	}


	return retString;
}

