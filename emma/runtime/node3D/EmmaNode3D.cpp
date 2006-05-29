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
#include "EmmaMesh.h"
#include "EmmaMeshInterpolator.h"
#include "EmmaMeshInline.h"
#include "EmmaMeshAnimation.h"
#include "EmmaMeshBone.h"
#include "EmmaParticleInline.h"
#include "EmmaLightNode.h"
#include "EmmaPointLight.h"
#include "EmmaSpotLight.h"
#include "EmmaDirectionalLight.h"
#include "EmmaFog.h"
#include "EmmaMaterial.h"
#include "EmmaMaterialInline.h"
#include "EmmaSurfaceNode.h"
#include "EmmaSceneSurface.h"
#include "EmmaTexture.h"
#include "EmmaImageSurface.h"
#include "EmmaBackgroundInline.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

extern "C" {
	EMMADIRECT_EXPORT IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return Node3D::newClassObject();
	}
}

ResultType
Node3D::initializeClass()
{
	getEngine()->registerGlobalObject("GeometryNode",		GeometryNode::newClassObject());
	getEngine()->registerGlobalObject("MaterialNode",		MaterialNode::newClassObject());
	getEngine()->registerGlobalObject("Mesh",				Mesh::newClassObject());
	getEngine()->registerGlobalObject("MeshInterpolator",	MeshInterpolator::newClassObject());
	getEngine()->registerGlobalObject("MeshInline",			MeshInline::newClassObject());
	getEngine()->registerGlobalObject("MeshAnimation",		MeshAnimation::newClassObject());
	getEngine()->registerGlobalObject("MeshBone",			MeshBone::newClassObject());
	getEngine()->registerGlobalObject("ParticleInline",		ParticleInline::newClassObject());
	getEngine()->registerGlobalObject("LightNode",			LightNode::newClassObject());
	getEngine()->registerGlobalObject("PointLight",			PointLight::newClassObject());
	getEngine()->registerGlobalObject("SpotLight",			SpotLight::newClassObject());
	getEngine()->registerGlobalObject("DirectionalLight",	DirectionalLight::newClassObject());
	getEngine()->registerGlobalObject("Fog",				Fog::newClassObject());
	getEngine()->registerGlobalObject("Material",			Material::newClassObject());
	getEngine()->registerGlobalObject("MaterialInline",		MaterialInline::newClassObject());
	getEngine()->registerGlobalObject("Texture",			Texture::newClassObject());
	getEngine()->registerGlobalObject("SurfaceNode",		SurfaceNode::newClassObject());
	getEngine()->registerGlobalObject("SceneSurface",		SceneSurface::newClassObject());
	getEngine()->registerGlobalObject("ImageSurface",		ImageSurface::newClassObject());
	getEngine()->registerGlobalObject("BackgroundInline",	BackgroundInline::newClassObject());
	return OK;
}

ResultType
Node3D::finalizeClass()
{
	return OK;
}

