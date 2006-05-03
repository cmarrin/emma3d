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

#include "EmmaNode3D.h"
#include "EmmaBackgroundInline.h"
#include "EmmaIRenderManager.h"
#include "EmmaIRenderable.h"
#include "FusionVec4f.h"

using namespace Emma;
using namespace Fusion;

ResultType
BackgroundInline::initializeClass()
{
    ///		field	SFBoolean		visible true
	///		field	MFString		url  [ ]	// "skybox.material"
    ///		field	SFString		name ""		// "Demos/Skybox"
    ///		field	SFString		type ""		// "SKYBOX", "SKYPLANE", "SKYDOME"
    ///		field	SFVec4f			plane 0 -1 0 0	// Plane for "SKYPLANE"
    ///		only, distance for "SKYBOX" only used 
	registerField("visible",	"SFBoolean",	Value(true));
	registerField("url",		"MFString");
	registerField("name",		"SFString",		Value(""));
	registerField("type",		"SFString",		Value("SKYBOX") );
	registerField("plane",		"SFVec4f",		Value(Vec4f(0, 1, 0, 1000)));
	return OK;
}

ResultType
BackgroundInline::finalizeClass()
{
	return OK;
}

ResultType	
BackgroundInline::initialize()
{
	IInstance::log(L_DEBUG,M_NODE3D, "BackgroundInline::initialize");
	assert(NULL!=IInstance::getIInstance()->getRenderManager());

	// call the render manager to create a corresponding renderable
	myRenderable = IInstance::getIInstance()->getRenderManager()->createRenderable(IInstance::getIInstance(), this, OGRE_BACKGROUNDINLINE_ASSET);

	return (NULL!=myRenderable) ? OK : FAILED;
}

ResultType
BackgroundInline::endFieldFiring(const char* property, const Fusion::Value& value)
{
	if ( myRenderable ) { 
		myRenderable->endFieldFiring(property, value);
	}
	return OK;
}
