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

#include "EmmaRenderableOgreCamera.h"
#include "EmmaIInstance.h"
#include "EmmaMatrix.h"
#include "EmmaRenderManager.h"
#include "EmmaSFMatrix3D.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreCamera.h"
#include "OgreStringConverter.h"
#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreCamera::RenderableOgreCamera(IObject* i,RenderableType t,IRenderable* p) : 
	RenderableOgre(i,t,p),
	myOgreCamera(NULL),
	myWindowAspectRatio(0.0f),
	myAspectRatio(0.0f)
{
}

RenderableOgreCamera::~RenderableOgreCamera()
{
}

ResultType RenderableOgreCamera::processAssets(RenderManager* r)
{
	return OK;
}

void
RenderableOgreCamera::setOgreInstance(OgreInstance *o)
{
	myOgreInstance = o;
	
	myOgreCamera = myOgreInstance->getSceneManager()->createCamera(
		Ogre::String("Emma") +
		Ogre::StringConverter::toString(Basic::getCurrentThreadId() ) );
			
	// set some default values
	myOgreCamera->setPosition(Ogre::Vector3(0,0,10));
	myOgreCamera->setNearClipDistance(1);
	myOgreCamera->setFarClipDistance(100000);
	myMovableObject = myOgreCamera;

	IInstance::log(L_DEBUG,M_RENDERMANAGER, "Set up Ogre Camera: Emma%d",Basic::getCurrentThreadId());

	// Call the instance back to create the viewport
	myOgreInstance->createViewport(this);
}


ResultType RenderableOgreCamera::beginFieldFiring(const char* property, const Value& value)
{
	return OK;
}


#define OGRE_GLUE_IN_VEC3( FUNC )								\
void RenderableOgreCamera::FUNC( const Vec3f &vec )				\
{																\
	if (myOgreCamera == NULL)										\
		return;													\
	myOgreCamera->FUNC( Ogre::Vector3( vec[0], vec[1], vec[2] ) );	\
}
#define OGRE_GLUE_IN_ROT( FUNC )								\
void RenderableOgreCamera::FUNC( const Rotation &rot )			\
{																\
	if (myOgreCamera == NULL)										\
		return;													\
	Vec3f axis = rot.getAxis();									\
	myOgreCamera->FUNC( Ogre::Quaternion(							\
						Ogre::Radian(rot.getAngle()),			\
						Ogre::Vector3(axis[0], axis[1], axis[2])));\
}
#define OGRE_GLUE_OUT_VEC3( FUNC )								\
Vec3f RenderableOgreCamera::FUNC()								\
{																\
	if (myOgreCamera == NULL)										\
		return Vec3f();											\
	Ogre::Vector3 result = myOgreCamera->FUNC();					\
	return Vec3f(result[0], result[1], result[2]);				\
}
#define OGRE_GLUE_OUT_ROT( FUNC )								\
Rotation RenderableOgreCamera::FUNC( )							\
{																\
	if (myOgreCamera == NULL)										\
		return Rotation();										\
	Ogre::Quaternion quat = myOgreCamera->FUNC();					\
	Ogre::Radian rad;											\
	Ogre::Vector3 axis;											\
	quat.ToAngleAxis(rad, axis);								\
	return Rotation( Vec3f(axis[0], axis[1], axis[2]),			\
						rad.valueRadians());					\
}
#define OGRE_GLUE_IN_FLOAT( FUNC, OGRE_FUNC )					\
void RenderableOgreCamera::FUNC( float val)						\
{																\
	if (myOgreCamera != NULL)										\
		myOgreCamera->OGRE_FUNC(val);								\
}
#define OGRE_GLUE_OUT_FLOAT( FUNC, OGRE_FUNC )					\
float RenderableOgreCamera::FUNC()								\
{																\
	return (float) (myOgreCamera ? myOgreCamera->OGRE_FUNC() : M_NAN);	\
}

OGRE_GLUE_IN_VEC3( setPosition );
OGRE_GLUE_OUT_VEC3( getPosition );
OGRE_GLUE_IN_VEC3( move );
OGRE_GLUE_IN_VEC3( moveRelative );
OGRE_GLUE_IN_VEC3( setDirection );
OGRE_GLUE_OUT_VEC3( getDirection );
OGRE_GLUE_OUT_VEC3( getUp );
OGRE_GLUE_OUT_VEC3( getRight );
OGRE_GLUE_IN_VEC3( lookAt );
OGRE_GLUE_IN_ROT( rotate );
OGRE_GLUE_IN_ROT( setOrientation );
OGRE_GLUE_OUT_ROT( getOrientation );
OGRE_GLUE_IN_FLOAT( setNearLimit, setNearClipDistance );
OGRE_GLUE_OUT_FLOAT( getNearLimit, getNearClipDistance );
OGRE_GLUE_IN_FLOAT( setVisibilityLimit, setFarClipDistance );
OGRE_GLUE_OUT_FLOAT( getVisibilityLimit, getFarClipDistance );

// We don't use the Ogre Camera's aspect ratio because we want to 
// support setting the aspect ratio to 0.0f to allow it to use
// the window's aspect ratio...so we hide it.
void RenderableOgreCamera::setAspectRatio( float a )
{
	if (myOgreCamera != NULL) {
		if ( a != 0.0f ) {
			myOgreCamera->setAspectRatio(a);
		}
		else if ( myWindowAspectRatio != 0.0f ) {
			myOgreCamera->setAspectRatio(myWindowAspectRatio);
		}
		else {
			// Do nothing
		}
	}
	myAspectRatio = a;
}
float RenderableOgreCamera::getAspectRatio()
{
	if (myOgreCamera != NULL) {
		return myOgreCamera->getAspectRatio();
	}
	else {
		return 0.0f;
	}
}

void RenderableOgreCamera::setWindowAspectRatio( float a )
{
	myWindowAspectRatio = a;
	if ( myAspectRatio == 0.0f && myWindowAspectRatio != 0.0f ) {
		myOgreCamera->setAspectRatio(myWindowAspectRatio);
	}
}

void 
RenderableOgreCamera::setFieldOfView( float val )
{
	if (myOgreCamera == NULL)
		return;
	myOgreCamera->setFOVy( Ogre::Radian(val) );
}

float
RenderableOgreCamera::getFieldOfView()
{
	if (myOgreCamera == NULL)
		return M_NAN;
	Ogre::Radian r = myOgreCamera->getFOVy();
	return r.valueRadians();
}

void
RenderableOgreCamera::setProjectionType( const String &val )
{
	if (myOgreCamera == NULL)
		return;
	myOgreCamera->setProjectionType( ( val == "ORTHO") ? 
		Ogre::PT_ORTHOGRAPHIC : Ogre::PT_PERSPECTIVE );
}


String
RenderableOgreCamera::getProjectionType()
{
	if (myOgreCamera == NULL)
		return "";
	Ogre::ProjectionType p =  myOgreCamera->getProjectionType();
	switch (p) {
		case Ogre::PT_ORTHOGRAPHIC:
			return String("ORTHO");
			break;
		case Ogre::PT_PERSPECTIVE:
			return String("PERSPECTIVE");
			break;
		default:
			assert(false);
			break;
	};
	return String();
}

void
RenderableOgreCamera::getProjectionMatrix(Matrix& mat) const
{
	if (myOgreCamera == NULL) {
		mat.makeIdentity();
		return;
	}

	Ogre::Matrix4 m = myOgreCamera->getProjectionMatrix();
	mat[0][0] = m[0][0]; mat[0][1] = m[0][1]; mat[0][2] = m[0][2]; mat[0][3] = m[0][3];
	mat[1][0] = m[1][0]; mat[1][1] = m[1][1]; mat[1][2] = m[1][2]; mat[1][3] = m[1][3];
	mat[2][0] = m[2][0]; mat[2][1] = m[2][1]; mat[2][2] = m[2][2]; mat[2][3] = m[2][3];
	mat[3][0] = m[3][0]; mat[3][1] = m[3][1]; mat[3][2] = m[3][2]; mat[3][3] = m[3][3];
}

void
RenderableOgreCamera::getViewMatrix(Matrix& mat) const
{
	if (myOgreCamera == NULL) {
		mat.makeIdentity();
		return;
	}

	Ogre::Matrix4 m = myOgreCamera->getViewMatrix();
	mat[0][0] = m[0][0]; mat[0][1] = m[0][1]; mat[0][2] = m[0][2]; mat[0][3] = m[0][3];
	mat[1][0] = m[1][0]; mat[1][1] = m[1][1]; mat[1][2] = m[1][2]; mat[1][3] = m[1][3];
	mat[2][0] = m[2][0]; mat[2][1] = m[2][1]; mat[2][2] = m[2][2]; mat[2][3] = m[2][3];
	mat[3][0] = m[3][0]; mat[3][1] = m[3][1]; mat[3][2] = m[3][2]; mat[3][3] = m[3][3];
}
