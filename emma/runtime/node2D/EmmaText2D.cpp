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
#include "EmmaText2D.h"
#include "EmmaMFString.h"
#include "EmmaMFScalar.h"
#include "FusionEngine.h"
#include "EmmaNodeCore.h"
#include "EmmaCamera.h"

using namespace Emma;
using namespace Fusion;

ResultType
Text2D::initializeClass()
{
	///		field   SFString	string			""
	///		field	SFColor4f	color			Color.white
	///		field	SFString	font			"verdana12"
	///		field	SFInt32		width			-1
	///		field	SFInt32		height			-1
	///		field	SFString	alignment		"CENTER"
	registerField("string",		"SFString",		Value("") );
	registerField("color",		"SFColor4f",	Value( Color4f(1.0f,1.0f,1.0f,1.0f)) );
	registerField("font",		"SFString",		Value("verdana18_bold") );
	registerField("alignment",	"SFString",		Value("CENTER") );
	registerField("verticalAlignment",	"SFString",		Value("BASELINE") );

	registerField("width",		"SFInt32",		-1 );
	registerField("height",		"SFInt32",		-1 );
	registerField("maxWidth",	"SFInt32",		-1 );
	registerField("maxHeight",	"SFInt32",		-1 );

	// these are used internally
	// width should be power of 2
	registerField("bufferWidth",		"SFInt32",		-1 );
	registerField("bufferHeight",		"SFInt32",		-1 );

	// needed for type setting
	registerFunction("getSetWidth", &Text2D::getSetWidth);

	// needed for window resizing
	registerFunction("reloadTexture", &Text2D::reloadTexture);

	return OK;
}

ResultType
Text2D::finalizeClass()
{
	return OK;
}

ResultType
Text2D::initialize()
{
	IInstance::getIInstance()->registerEventHandler(Event::mask(SDL_VIDEORESIZE), this);
	IInstance::log(L_DEBUG,M_NODE2D, "Text2D::initialize");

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

	if ( NodeCore::getCamera() )
	{
		_initialize();
	}
	else
	{
		// register to get the SCENELOADED event
		IInstance::getIInstance()->registerEventHandler(Event::hookMask(SCENELOADED), this);
	}

	return OK;
}

void
Text2D::setParent(IParent* p)
{
	myParent = p;
	if ( myRenderable && myParent )
	{
		IRenderableGroup* parentRG = myParent->get_IRenderableGroup();
		if ( parentRG != NULL ) {
			parentRG->attach(myRenderable);
		}		
	}
}


bool 
Text2D::handleEvent(const Event& event)
{
	if ( event.getHookType() == SCENELOADED )
	{
		assert(NULL!=NodeCore::getCamera());
		_initialize();
	}
	else if (event.getEvent().type == SDL_VIDEORESIZE) {
		mybUpdateRenderableVertices = true;
	}
	return true;
}


bool
Text2D::_initialize()
{
	assert(NULL!=IInstance::getIInstance()->getRenderManager());
	assert(NULL!=IInstance::getIInstance()->getRenderManager2D());

	bool bSetMaterial = ( NULL==myRenderable || NULL==myRenderableMaterial );

	// compute the origin of the text in pixel space
	Vec3f origin = localToScreen(Vec3f(0,0,0));
	origin[0] = (float) floor((double) origin[0] + 0.5);
	origin[1] = (float) floor((double) origin[1] + 0.5);

	if (!myIsPixelOriginValid) {
		myIsPixelOriginValid = true;
		myPixelOrigin = origin;
	}
	else {
		if (!origin.equals(myPixelOrigin, 1e-8f)) {
			mybUpdateRenderableVertices = true;
			myPixelOrigin = origin;
		}
	}

	if (NULL == myRenderable2D)
	{

		// **************** Renderable2DText *******************************************************

		// call the 2D render manager to create a corresponding renderable2dtext
		// this will use the texture pointer to draw into
		// this will set the bufferWidth and bufferHeight fields of text2D
		myRenderable2D = IInstance::getIInstance()->getRenderManager2D()->createRenderable(IInstance::getIInstance(), this, EMMA_TEXT2D_ASSET);

		assert(myRenderable2D);
	}

	// **************** RenderableMaterialBuffer *******************************************************

	// create a material
	if ( NULL == myRenderableMaterial )
	{
		myRenderableMaterial = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, EMMA_MATERIALBUFFER_ASSET);
		assert(myRenderableMaterial);
	}

	// if we need to draw the text again
	if ( mybUpdateTextBuffer )
	{
		_updateTextBuffer();

		mybUpdateTextBuffer = false;
	}

	// **************** RenderableMesh *******************************************************
	// create a RenderableMesh if it doesn't already exist
	if ( NULL == myRenderable ) {
		myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, EMMA_MESH_ASSET);

		assert(NULL!=myRenderable);
		assert(NULL!=myRenderableMaterial);

		// index, meshType etc fields do not ever change, set them here
		// only vertex field changes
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

		// if parent changed is already called, attach to the parent here
		if ( myParent )
		{
			IRenderableGroup* parentRG = myParent ? myParent->get_IRenderableGroup() : NULL;
			if ( parentRG != NULL ) {
				parentRG->attach(myRenderable);
			}		
		}
	}

	MFFloat* pVertex = NULL;
	if ( mybUpdateRenderableVertices )
	{
		// TODO: CFM - total hack!
		double invert = (IInstance::getIInstance()->getRenderManager()->getRendererType() == EMMA_OPENGL) ? 1 : -1;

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
		int32_t bufwidth  = -1;
		int32_t bufheight = -1;
		if ( OK == getProperty("bufferWidth", val) )
		{
			bufwidth = val.getInt32();
		}
		float adjustedbufwidth = (float)bufwidth;
		if ( ((int)adjustedbufwidth & ((int)adjustedbufwidth - 1)) != 0 )
		{
			int i=1;
			while ( i < adjustedbufwidth )
			{
				i *=2;
			}
			adjustedbufwidth = (float)i;
		}

		if ( OK == getProperty("bufferHeight", val) )
		{
			bufheight = val.getInt32();
		}

		if ( -1 == bufwidth || -1 == bufheight )
		{
			// nothing to draw, return
			return false;
		}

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
		// adjust the texture coordinates if bufwidth is not equal to adjustedbufwidth
		if ( adjustedbufwidth != bufwidth )
		{
			vf[14] = vf[30] = bufwidth/adjustedbufwidth;
		}

		// create a bbox for the text around this origin
		Vec3f min(origin[0] + (float)bufwidth/2 * (float) invert, origin[1] - (float)bufheight/2 * (float) invert, origin[2]);
		Vec3f max(origin[0] - (float)bufwidth/2 * (float) invert, origin[1] + (float)bufheight/2 * (float) invert, origin[2]);

		// adjust the box according to the alignment
		if ( OK == getProperty("alignment", val) )
		{
			if ( val.getString() == "LEFT" )
			{
				min[0] -= (float)bufwidth/2 * (float) invert;
				max[0] -= (float)bufwidth/2 * (float) invert;
			}
			else if ( val.getString() == "RIGHT" )
			{
				min[0] += (float)bufwidth/2 * (float) invert;
				max[0] += (float)bufwidth/2 * (float) invert;
			}
		}

		// adjust the vertices according to the alignment
		if ( OK == getProperty("verticalAlignment", val) )
		{
			if ( val.getString() == "TOP" )
			{
				min[1] -= (float)bufheight/2 * (float) invert;
				max[1] -= (float)bufheight/2 * (float) invert;
			}
			else if ( val.getString() == "BOTTOM" )
			{
				min[1] += (float)bufheight/2 * (float) invert;
				max[1] += (float)bufheight/2 * (float) invert;
			}
			else if ( val.getString() == "BASELINE" )
			{
				float voffset = (float) myRenderable2D->getVerticalAlignmentOffset();
				min[1] -= ((float)bufheight/2 - voffset) * (float) invert;
				max[1] -= ((float)bufheight/2 - voffset) * (float) invert;
			}
		}

		// both are not -1, try to use it...
		if ( height != -1 && width != -1 )
		{
			// user set its own height and width, don't change it
			vf[0]*= width;
			vf[8]*= width;
			vf[16]*= width;
			vf[24]*= width;

			vf[1]*= height;
			vf[9]*= height;
			vf[17]*= height;
			vf[25]*= height;
		}
		else
		{
			// compute local coords for the pixel positions in min and max
			// add in a small fudge factor to make sure the numbers end up
			// well within the pixel area.
			min[0] = (float) floor((double) min[0]) + 0.01f;
			min[1] = (float) floor((double) min[1]) + 0.01f;
			max[0] = (float) floor((double) max[0]) + 0.01f;
			max[1] = (float) floor((double) max[1]) + 0.01f;
			Vec3f lmin = screenToLocal(min);
			Vec3f lmax = screenToLocal(max);

			vf[0]= lmin[0];
			vf[1] = lmax[1];
			vf[8] = lmax[0];
			vf[9] = lmax[1];
			vf[16] = lmin[0];
			vf[17] = lmin[1];
			vf[24] = lmax[0];
			vf[25] = lmin[1];

		}

		pVertex = dynamic_cast<MFFloat*>(getEngine()->createObject("MFFloat"));
		pVertex->setNum(32);
		for (uint32_t i=0; i<32; i++) pVertex->set1Value(i,vf[i]);
		setProperty("vertex",Value(pVertex));
		pVertex->unref();

		mybUpdateRenderableVertices = false;
	}

	if ( bSetMaterial && myRenderable && myRenderableMaterial )
	{
		myRenderable->setMaterialName(myRenderableMaterial->getMaterialName());
	}

	return (NULL!=myRenderable2D);
}

void
Text2D::_cleanup()
{
	IInstance::getIInstance()->unregisterEventHandler(Event::mask(SDL_VIDEORESIZE), this);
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
	IInstance::getIInstance()->unregisterEventHandler(Event::hookMask(SCENELOADED), this);
}

ResultType
Text2D::endFieldFiring(const char* property, const Fusion::Value& value)
{
	if (myRenderableMaterial && myRenderable && myRenderable2D)
	{
		if (strcmp(property, "string") == 0 ||
			strcmp(property, "color") == 0 ||
			strcmp(property, "font") == 0 ||
			strcmp(property, "alignment") == 0 ||
			strcmp(property, "verticalAlignment") == 0 ||
			strcmp(property, "maxWidth") == 0 ||
			strcmp(property, "maxHeight") == 0 )
		{
			// clean up some existing renderables
			if (myRenderable2D)
			{
				myRenderable2D->finalize();
				myRenderable2D=NULL;
			}

			// color change does not effect the text buffer size
			if ( strcmp(property, "color") != 0 )
			{
				if (myRenderableMaterial)
				{
					myRenderableMaterial->finalize();
					myRenderableMaterial=NULL;
				}

				// the mesh size will change, force it
				mybUpdateRenderableVertices = true;

			}

			// redraw the text
			mybUpdateTextBuffer = true;
		}
	}

	return OK;
}

// return the width of the text in pixel coords
double
Text2D::getSetWidth(const String& s)
{
	if (myRenderable2D != NULL)
	{
		return myRenderable2D->getSetWidth(s);
	}
	return -1;
}

void Text2D::_updateTextBuffer()
{
	// get its texture pointer
	uint8_t* buffer = myRenderableMaterial->lockBuffer();

	if ( buffer )
	{
		// and draw the text into it
		myRenderable2D->update(buffer);

		// unlock it
		myRenderableMaterial->unlockBuffer();
	}
}

void Text2D::reloadTexture()
{
	// window was resized, text mesh should change
	mybUpdateTextBuffer = true;

	// do not re-create this, just set its vertex field again
	mybUpdateRenderableVertices = true;
}

Vec3f
Text2D::localToScreen(const Vec3f& localPos)
{
	Vec3f worldPos;
	localToWorld(localPos, worldPos);
	return NodeCore::getCamera()->worldToScreen(worldPos);
}

Vec3f
Text2D::screenToLocal(const Vec3f& screenPos)
{
	Vec3f localPos;
	worldToLocal(NodeCore::getCamera()->screenToWorld(screenPos), localPos);
	return localPos;
}
