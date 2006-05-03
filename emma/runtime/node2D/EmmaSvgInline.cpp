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

#include "EmmaIRenderManager.h"
#include "EmmaIRenderManager2D.h"
#include "EmmaIParent.h"
#include "EmmaIRenderableGroup.h"
#include "EmmaNode2D.h"
#include "EmmaTransformNode.h"
#include "EmmaSvgInline.h"
#include "EmmaMFString.h"
#include "EmmaMFScalar.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

ResultType
SvgInline::initializeClass()
{
	///		field   SFString	url				""
	///		field	SFInt32		width			256
	///		field	SFInt32		height			256
	registerField("url",		"SFString",		Value("") );
	registerField("width",		"SFInt32",		256 );
	registerField("height",		"SFInt32",		256 );

	// these are used internally
	// width should be power of 2
	registerField("bufferWidth",		"SFInt32",		-1 );
	registerField("bufferHeight",		"SFInt32",		-1 );

	return OK;
}

ResultType
SvgInline::finalizeClass()
{
	return OK;
}

ResultType
SvgInline::initialize()
{
	IInstance::log(L_DEBUG,M_NODE2D, "SvgInline::initialize");

	int32_t width  = -1;
	int32_t height = -1;
	Value val;
	if ( OK == getProperty("width", val) )
	{
		width = val.getInt32();
	}
	if ( OK == getProperty("height", val) )
	{
		height = val.getInt32();
	}

	// if height and width are given, call initialize here
	if ( height != -1 && width != -1 )
	{
		_initialize();
	}

	return OK;
}

bool
SvgInline::_initialize()
{
	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	assert(NULL!=IInstance::getIInstance()->getRenderManager2D());

	// 1. initialize bufferWidth and bufferHeight
	int32_t width  = -1;
	int32_t height = -1;
	Value val;
	if ( OK == getProperty("width", val) )
	{
		width = val.getInt32();
	}
	if ( OK == getProperty("height", val) )
	{
		height = val.getInt32();
	}
	// TODO adjust for power of 2 ?
	int32_t bufwidth  = width;
	int32_t bufheight = height;
	setProperty("bufferWidth",bufwidth);
	setProperty("bufferHeight",bufheight);

	// 
	// **************** RenderableMaterialBuffer *******************************************************
	// 2. create a material
	if ( NULL == myRenderableMaterial )
	{
		myRenderableMaterial = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, EMMA_MATERIALBUFFER_ASSET);
		assert(myRenderableMaterial);
	}


	// **************** Renderable2DText *******************************************************
	// 3. create agg renderer object which will render the .svg file onto the texture buffer
	if (NULL == myRenderable2D)
	{
		// call the 2D render manager to create a corresponding renderable2dtext
		// this will use the texture pointer to draw into
		// this will set the bufferWidth and bufferHeight fields of SvgInline
		myRenderable2D = IInstance::getIInstance()->getRenderManager2D()->createRenderable(IInstance::getIInstance(), this, EMMA_SVGINLINE_ASSET);

		assert(myRenderable2D);
	}

	// get its texture pointer
	uint8_t* buffer = myRenderableMaterial->lockBuffer();

	// and draw the text into it
	myRenderable2D->update(buffer);

	// unlock it
	myRenderableMaterial->unlockBuffer();

	// **************** RenderableMesh *******************************************************

	// initialize the Mesh fields
			//		field	MFFloat		vertex				[]
			//		field	MFInt32		index				[]
			//		field   SFString	meshType			"TRIANGLE_INDEXED"
			//		field   MFString	vertexDefinition	["FLOAT3", "POSITION"]

	float vf[] = { -0.5,  0.5, 0,		0, 0, 1,		0.0, 0.0,
					0.5,  0.5, 0,		0, 0, 1,		1.0, 0.0,
				   -0.5, -0.5, 0,		0, 0, 1,		0.0, 1.0,
				    0.5, -0.5, 0,		0, 0, 1,		1.0, 1.0
				};

	MFFloat* pVertex = dynamic_cast<MFFloat*>(getEngine()->createObject("MFFloat"));
	pVertex->setNum(32);
	for (uint32_t i=0; i<32; i++) pVertex->set1Value(i,vf[i]);
	setProperty("vertex",Value(pVertex));
	pVertex->unref();

	// create a RenderableMesh if it doesn't already exist
	if ( NULL == myRenderable )
	{
		MFInt32* pIndex = dynamic_cast<MFInt32*>(getEngine()->createObject("MFInt32"));
		pIndex->setNum(6);
		uint32_t vi[] = { 0, 3, 1,
						0, 2, 3
			};
		for (uint32_t j=0; j<6; j++) pIndex->set1Value(j,vi[j]);
		setProperty("index",Value(pIndex));
		pIndex->unref();

		setProperty("meshType","TRIANGLE_INDEXED");	

		MFString* pStrings = dynamic_cast<MFString*>(getEngine()->createObject("MFString"));
		pStrings->setNum(6);
		pStrings->set1Value(0,"VEC3F");
		pStrings->set1Value(1,"POSITION");
		pStrings->set1Value(2,"VEC3F");
		pStrings->set1Value(3,"NORMAL");
		pStrings->set1Value(4,"VEC2F");
		pStrings->set1Value(5,"TEXTURE_COORDINATES");
		setProperty("vertexDefinition",pStrings);	
		pStrings->unref();

		myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, EMMA_MESH_ASSET);

		myRenderable->setMaterialName(myRenderableMaterial->getMaterialName());

		// if parent changed is already called, attach to the parent here
		IRenderableGroup* rg = myRenderable->getParent();
		if ( rg != NULL ) {
			rg->attach(myRenderable);
		}
	}
	else
	{
		myRenderable->setMaterialName(myRenderableMaterial->getMaterialName());
		// just fire the vertex field
		myRenderable->beginFieldFiring("vertex",Value(pVertex));
	}


	return (NULL!=myRenderable2D);
}

void 
SvgInline::_cleanup()
{
	if (myRenderable2D)
	{ 
		myRenderable2D->finalize(); 
		myRenderable2D=NULL; 
	}
	if (myRenderableMaterial)
	{ 
		myRenderableMaterial->finalize(); 
		myRenderableMaterial=NULL; 
	}
	if (myRenderable)
	{ 
		myRenderable->finalize(); 
		myRenderable=NULL; 
	}
}

ResultType
SvgInline::endFieldFiring(const char* property, const Fusion::Value& value)
{
#ifdef NEVER
	if (myRenderableMaterial && myRenderable && myRenderable2D)
	{
		if ( strcmp(property, "url") == 0 ) //||
			 //strcmp(property, "font") == 0 ||
			 //strcmp(property, "color") == 0 )
		{
			// clean up some existing renderables
			if (myRenderable2D)
			{ 
				myRenderable2D->finalize(); 
				myRenderable2D=NULL; 
			}

			// only remove the texture buffer is string or font is changing
			// color change does not effect the text size
			if ( strcmp(property, "string") == 0 ||
				strcmp(property, "font") == 0 )
			{
				if (myRenderableMaterial)
				{ 
					myRenderableMaterial->finalize(); 
					myRenderableMaterial=NULL; 
				}
			}

			// initialize again
			_initialize();

			assert(myRenderableMaterial);
			assert(myRenderable2D);
			assert(myRenderable);
		}
	}
#endif
	return OK;
}