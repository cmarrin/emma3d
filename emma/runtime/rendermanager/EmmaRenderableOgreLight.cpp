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

#include "EmmaRenderableOgreLight.h"
#include "EmmaRenderableGroup.h"
#include "EmmaIInstance.h"
#include "EmmaRenderManager.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreStringConverter.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreLight::RenderableOgreLight(IObject* i,RenderableType t,IRenderable* p) : RenderableOgre(i,t,p)
{
}

RenderableOgreLight::~RenderableOgreLight()
{
}

ResultType RenderableOgreLight::processAssets(RenderManager* r)
{
	ResultType ret = FAILED;

	assert(NULL==myMovableObject);
	assert(NULL!=myObject);
	assert(NULL!=r);

	// this will pick the right scenemanager for this thread
	Ogre::SceneManager* sceneManager= r->getOgreInstance()->getSceneManager();
	assert ( NULL != sceneManager );

	switch (myType)
	{
		case OGRE_DIRECTIONALLIGHT_ASSET :
		case OGRE_POINTLIGHT_ASSET :
		case OGRE_SPOTLIGHT_ASSET :
			{
				Ogre::Light* light = sceneManager->createLight(Ogre::String("Emma") + Ogre::StringConverter::toString((unsigned int)(this)));

				myMovableObject = light;

				switch (myType)
				{
				case OGRE_DIRECTIONALLIGHT_ASSET : 
					break;
				case OGRE_POINTLIGHT_ASSET :
					light->setType(Ogre::Light::LT_POINT);
					break;
				case OGRE_SPOTLIGHT_ASSET :
					break;
				}
				//((RenderableGroup*)r->getRootRenderableGroup())->getSceneNode()->attachObject(light);

				Value val;
				if ( OK == myObject->getProperty("color", val) )
				{
					Color3f col;
					if ( val.getValue(col) ) {
						light->setDiffuseColour(col[0], col[1], col[2]);
						IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light color %f %f %f", col[0], col[1], col[2] );
					}
				}
				if ( OK == myObject->getProperty("specularColor", val) )
				{
					Color3f col;
					if ( val.getValue(col) ) {
						light->setSpecularColour(col[0], col[1], col[2]);
						IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light specular color %f %f %f", col[0], col[1], col[2] );
					}
				}
				if ( OK == myObject->getProperty("on", val) )
				{
					light->setVisible( val.getBoolean() );
					IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light on %d", val.getBoolean() );
				}

				switch(myType)
				{
				case OGRE_DIRECTIONALLIGHT_ASSET :
					{
						light->setType(Ogre::Light::LT_DIRECTIONAL);

						Value val;
						if ( OK == myObject->getProperty("direction", val) )
						{
							Vec3f dir;
							if ( val.getValue(dir) ) {
								light->setDirection(dir[0],dir[1],dir[2]);
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light direction %f %f %f", dir[0], dir[1], dir[2] );
							}
						}
					}
					break;
				case OGRE_POINTLIGHT_ASSET :
				case OGRE_SPOTLIGHT_ASSET :
					{

						Value val;
						if ( OK == myObject->getProperty("location", val) )	
						{
							Vec3f dir;
							if ( val.getValue(dir) ) {
								light->setPosition(dir[0],dir[1],dir[2]);
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light location %f %f %f", dir[0], dir[1], dir[2] );
							}
						}
						if ( OK == myObject->getProperty("radius", val) ){
							light->	setAttenuation(val.getNumber(), 
								light->getAttenuationConstant(),
								light->getAttenuationLinear(),
								light->	getAttenuationQuadric());
							IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light radius %f", val.getNumber() );
						}
						if ( OK == myObject->getProperty("attenuation", val) ){
							Vec3f dir;
							if ( val.getValue(dir) ) {
								light->	setAttenuation(light->getAttenuationRange(), 
									dir[0],
									dir[1],
									dir[2]);
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light attenuation %f %f %f", dir[0], dir[1], dir[2] );
							}
						}
		
						if ( OGRE_POINTLIGHT_ASSET == myType )
						{
							light->setType(Ogre::Light::LT_POINT);
						}
						else
						{
							light->setType(Ogre::Light::LT_SPOTLIGHT);
	
							if ( OK == myObject->getProperty("beamWidth", val) )
							{
								light->setSpotlightRange( 
														Ogre::Radian(2.0*val.getNumber()),  // emma is half-angle
														light->getSpotlightOuterAngle(),
														light->getSpotlightFalloff() );
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light spotlight beam width %f", val.getNumber() );
							}
							if ( OK == myObject->getProperty("cutOffAngle", val) )
							{
								light->setSpotlightRange( 
														light->getSpotlightInnerAngle(),
														Ogre::Radian(2.0*val.getNumber()), // emma is half-angle
														light->getSpotlightFalloff() );
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light spotlight cutoff angle %f", val.getNumber() );
							}
							if ( OK == myObject->getProperty("fallOff", val) )
							{
								light->setSpotlightRange( 
														light->getSpotlightInnerAngle(),
														light->getSpotlightOuterAngle(),
														val.getNumber() );
								IInstance::log(L_DEBUG,M_RENDERMANAGER, "Light spotlight falloff %f", val.getNumber() );
							}
						}
					}
					break;
				}// end switch

			}
			break;
		default : 
			assert(false); 
			break;
	}

	return ret;
}

ResultType RenderableOgreLight::beginFieldFiring(const char* property, const Value& value)
{
	//Ogre::Light* light = dynamic_cast<Ogre::Light*>(myMovableObject);
	Ogre::Light* light = (Ogre::Light*)myMovableObject;

	if ( strcmp(property, "color") == 0 )
	{
		Color3f col;
		if ( value.getValue(col) ) {
			light->setDiffuseColour(col[0], col[1], col[2]);
		}
	}
	else if ( strcmp(property, "specularColor") == 0 )
	{
		Color3f col;
		if ( value.getValue(col) ) {
			light->setSpecularColour(col[0], col[1], col[2]);
		}
	}
	else if ( strcmp(property, "on") == 0 )
	{
		light->setVisible( value.getBoolean() );
	}
	else if ( strcmp(property, "direction") == 0 )
	{
		Vec3f dir;
		if ( value.getValue(dir) ) {
			light->setDirection(dir[0],dir[1],dir[2]);
		}
	}
	else if ( strcmp(property, "location") == 0 )
	{
		Vec3f dir;
		if ( value.getValue(dir) ) {
			light->setPosition(dir[0],dir[1],dir[2]);
		}
	}
	else if ( strcmp(property, "radius") == 0 )
	{
		light->	setAttenuation(value.getNumber(), 
			light->getAttenuationConstant(),
			light->getAttenuationLinear(),
			light->	getAttenuationQuadric());
	}
	else if ( strcmp(property, "attenuation") == 0 )
	{
		Vec3f dir;
		if ( value.getValue(dir) ) {
			light->	setAttenuation(light->getAttenuationRange(), 
				dir[0],
				dir[1],
				dir[2]);
		}
	}
	else if ( strcmp(property, "beamWidth") == 0 )
	{
		light->setSpotlightRange( 
								Ogre::Radian(2.0*value.getNumber()),  // emma is half-angle
								light->getSpotlightOuterAngle(),
								light->getSpotlightFalloff() );
	}
	else if ( strcmp(property, "cutOffAngle") == 0 )
	{
		light->setSpotlightRange( 
								light->getSpotlightInnerAngle(),
								Ogre::Radian(2.0*value.getNumber()), // emma is half-angle
								light->getSpotlightFalloff() );
	}
	else if ( strcmp(property, "fallOff") == 0 )
	{
		light->setSpotlightRange( 
								light->getSpotlightInnerAngle(),
								light->getSpotlightOuterAngle(),
								value.getNumber() );
	}

	return OK;
}