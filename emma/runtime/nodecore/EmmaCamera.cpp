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

#include "EmmaCamera.h"
#include "EmmaCameraHelper.h"
#include "EmmaViewpoint.h"
#include "EmmaICamera.h"
#include "EmmaIRenderable.h"
#include "EmmaIRenderManager.h"
#include "EmmaIScene.h"
#include "EmmaSFURL.h"
#include "EmmaMFNode.h"
#include "EmmaMatrix.h"
#include "EmmaSFMatrix3D.h"
#include "EmmaEvent.h"
#include "EmmaIWindow.h"
#include "EmmaViewVolume.h"

using namespace Emma;
using namespace Fusion;


////////////////////////////////////////////////////
// 
// This "default" class is the default "dummy" implementation that is used
// until we are initialized with a Camera that is renderable.  All this
// "default" camera does is remember the values it was told, and return what is
// asked of it.
//
////////////////////////////////////////////////////
class DefaultCamera : public ICamera
{
public:
	DefaultCamera();
	virtual ~DefaultCamera() {}
	
	virtual void setPosition( const Vec3f &p )
		{ position = p; }
	virtual Vec3f getPosition()
		{ return position; }
	virtual void move( const Vec3f &p )
	    { position += p; }
	virtual void moveRelative( const Vec3f & );
	virtual void setDirection( const Vec3f &d )
		{ direction = d; }
	virtual Vec3f getDirection()
		{ return direction; }
	virtual Vec3f getUp()
		{ return up; }
	virtual Vec3f getRight()
		{ return direction.cross(up); }
	virtual void lookAt( const Vec3f &p )
		{ direction = p - position; }
	virtual void rotate( const Rotation &);
	virtual void setOrientation( const Rotation &);
	virtual Rotation getOrientation();
	virtual void setNearLimit( float n )
		{ nearLimit = n; }
	virtual float getNearLimit() 
		{ return nearLimit; }
	virtual void setVisibilityLimit( float v )
		{ visibilityLimit = v; }
	virtual float getVisibilityLimit()
		{ return visibilityLimit; }
	virtual void setAspectRatio( float a )
		{ aspectRatio = a; }
	virtual float getAspectRatio()
		{ return aspectRatio; }
	virtual void setFieldOfView( float fov )
		{ fieldOfView = fov; }
	virtual float getFieldOfView()
		{ return fieldOfView; }
	virtual void setProjectionType( const String & p )
		{ projectionType = p; }
	virtual String getProjectionType()
		{ return projectionType; }
	virtual ResultType setViewpoint( const IObject *vp )
		{ return helper.setViewpointHelper( this, vp ); }
	virtual ResultType bindToViewpoint( IObject *vp )
		{ 
			// Don't worry if setViewpoint has any effect (hence the (void))
			(void)helper.bindToViewpointHelper( this, vp ); 
			// Return NO_CHANGE because this Camera does not actually have any
			// renderable effect on Viewpoint binding.
			return NO_CHANGE;
		}
	virtual IObject * getBoundViewpoint()
		{ return helper.getBoundViewpointHelper(); }
	virtual void getProjectionMatrix(Matrix& mat) const;
	virtual void getViewMatrix(Matrix& mat) const;
	
private:
	Vec3f		position;
	Vec3f		direction;
	Vec3f		up;
	Rotation	orient;
	float		nearLimit;
	float		visibilityLimit;
	float		aspectRatio;
	float		fieldOfView;
	String	projectionType;
	CameraHelper helper;
};

DefaultCamera::DefaultCamera() :
	position(0, 0, 10),
	direction(0, 0, -1),
	up( 0, 1, 0 ),
	nearLimit(1.0f),
	visibilityLimit(1000.0f),
	aspectRatio(0.0f),
	fieldOfView(0.785398f),
	projectionType("PERSPECTIVE")
{
}

void
DefaultCamera::moveRelative(const Vec3f &p)
{
	Matrix m; m.setValue( position, position + direction, up );
	Vec3f world_p;  m.multMatrixVec(p, world_p);
	setPosition(world_p);
}

void
DefaultCamera::rotate( const Rotation &r )
{
	Matrix m; m.setRotate(r);
	m.multDirMatrix( direction, direction );
	m.multDirMatrix( up, up );
}

void
DefaultCamera::setOrientation( const Rotation &r )
{
	// I *think* this is the right thing to do:  start with an 'up' of the unit
	// y vector and the 'direction' as the unit -z vector, and then rotate
	// those by r:
	Matrix m; m.setRotate(r);
	m.multDirMatrix( Vec3f(0, 0, -1), direction );
	m.multDirMatrix( Vec3f(0, 1, 0), up );
	orient = r;
}

Rotation
DefaultCamera::getOrientation()
{
	return orient;
}

void
DefaultCamera::getProjectionMatrix(Matrix &mat) const
{
	ViewVolume vv;
	if ( projectionType == "PERSPECTIVE" ) {
		vv.perspective( fieldOfView, aspectRatio, nearLimit, visibilityLimit );
	}
	else {
		vv.ortho(-1, 1, -1, 1, nearLimit, visibilityLimit);
	}
	Matrix affine;
	vv.getMatrices(affine, mat);
}

void
DefaultCamera::getViewMatrix(Matrix &mat) const
{
	mat.setValue( position, position + direction, up );
}


////////////////////////////////////////////////////
//
// Camera class
// 
////////////////////////////////////////////////////

ResultType
Camera::initializeClass()
{
	// eventOut SFDouble    changeTime              // trigger when camera changes

	registerField("changeTime",		"SFDouble");

	registerFunction("setPosition", &Camera::setPosition);
	registerFunction("getPosition", &Camera::getPosition);
	registerFunction("move", &Camera::move);
	registerFunction("moveRelative", &Camera::moveRelative);
	registerFunction("setDirection", &Camera::setDirection);
	registerFunction("getDirection", &Camera::getDirection);
	registerFunction("getUp", &Camera::getUp);
	registerFunction("getRight", &Camera::getRight);
	registerFunction("lookAt", &Camera::lookAt);
	registerFunction("rotate", &Camera::rotate);
	registerFunction("setOrientation", &Camera::setOrientation);
	registerFunction("getOrientation", &Camera::getOrientation);
	registerFunction("setNearLimit", &Camera::setNearLimit);
	registerFunction("getNearLimit", &Camera::getNearLimit);
	registerFunction("setVisibilityLimit", &Camera::setVisibilityLimit);
	registerFunction("getVisibilityLimit", &Camera::getVisibilityLimit);
	registerFunction("setAspectRatio", &Camera::setAspectRatio);
	registerFunction("getAspectRatio", &Camera::getAspectRatio);
	registerFunction("setFieldOfView", &Camera::setFieldOfView);
	registerFunction("getFieldOfView", &Camera::getFieldOfView);
	registerFunction("setProjectionType", &Camera::setProjectionType);
	registerFunction("getProjectionType", &Camera::getProjectionType);
	registerFunction("getProjectionMatrix", &Camera::getProjectionMatrixField);
	registerFunction("getViewMatrix", &Camera::getViewMatrixField);
	registerFunction("setViewpoint", &Camera::setViewpoint);
	registerFunction("bindToViewpoint", &Camera::bindToViewpoint);

	registerFunction("worldToNDC", &Camera::worldToNDC);
	registerFunction("ndcToWorld", &Camera::ndcToWorld);
	registerFunction("ndcToScreen", &Camera::ndcToScreen);
	registerFunction("screenToNDC", &Camera::screenToNDC);
	registerFunction("worldToScreen", &Camera::worldToScreen);
	registerFunction("screenToWorld", &Camera::screenToWorld);

	registerFunction("setIScene", &Camera::setIScene);
	
	return OK;
}

ResultType
Camera::finalizeClass()
{
	return OK;
}


Camera::Camera()
: myRenderableCamera(new DefaultCamera()),
  myScene(NULL),
  myFreezeNotifications(false)
{
}

Camera::~Camera()
{
	if (NULL != myRenderableCamera)
	{
		IRenderable *r = dynamic_cast<IRenderable*>(myRenderableCamera);
		if ( NULL != r ) {
			r->finalize();
			myRenderableCamera=NULL;
		}
		else {
			// not a renderable camera: delete
			delete myRenderableCamera;
		}
	}
}

ResultType
Camera::initialize()
{
	return OK;
}

void
Camera::setIScene(void *s)
{
	myScene = static_cast<IScene*>(s);

	if ( NULL != IInstance::getIInstance()->getRenderManager() &&
		 NULL != myScene ) {
		
		IInstance::log(L_DEBUG,M_NODECORE, "Camera::initialize");

		// IScene, make me a camera.
		ICamera *camera = myScene->createCamera(this);
		assert( NULL != camera );
		assert( NULL != myRenderableCamera );
			
		// Now that we have a new renderable camera, we need to copy over
		// any settings that might have been made on our default camera.
		camera->setPosition( myRenderableCamera->getPosition() );
		camera->setDirection( myRenderableCamera->getDirection() );
		camera->setOrientation( myRenderableCamera->getOrientation() );
		camera->setAspectRatio( myRenderableCamera->getAspectRatio() );
		camera->setNearLimit( myRenderableCamera->getNearLimit() );
		camera->setVisibilityLimit( myRenderableCamera->getVisibilityLimit() );
		camera->setFieldOfView( myRenderableCamera->getFieldOfView() );
		IObject *vp = myRenderableCamera->getBoundViewpoint();
		if ( NULL != vp ) {
			camera->bindToViewpoint(vp);
		}
			
		delete myRenderableCamera;
		myRenderableCamera = camera;
		IInstance::getIInstance()->processEvent(Event(CAMERABOUND, IInstance::getIInstance()->getCurrentTime()));
	}
}

ResultType
Camera::beginFieldFiring(const char* property, const Value& value)
{
	IRenderable *renderable = dynamic_cast<IRenderable*>(myRenderableCamera);
	if ( NULL != renderable ) {
		renderable->beginFieldFiring(property, value);
	}
	return OK;
}

void
Camera::eventsProcessed()
{
	IInstance::getIInstance()->processEvent(Event(CAMERAMOVED, IInstance::getIInstance()->getCurrentTime()));
	double ts =	IInstance::getIInstance()->getCurrentTime();
	setProperty("changeTime", ts);
}

void
Camera::_trigger()
{
	if ( false == myFreezeNotifications )	{
		setEventsProcessed();
	}
}

//XXX There's probably a way to do this with templates!
#define FUNC_GLUE_IN(FUNC, TYPE)								\
void Camera::FUNC( TYPE arg )									\
{																\
	myRenderableCamera->FUNC(arg);								\
	_trigger();													\
}

#define FUNC_GLUE_OUT(FUNC, TYPE)								\
TYPE Camera::FUNC()												\
{																\
	return myRenderableCamera->FUNC();							\
}

FUNC_GLUE_IN(setPosition, const Vec3f&)
FUNC_GLUE_OUT(getPosition, Vec3f)
FUNC_GLUE_IN(move, const Vec3f&)
FUNC_GLUE_IN(moveRelative, const Vec3f&)
FUNC_GLUE_IN(setDirection, const Vec3f&)
FUNC_GLUE_OUT(getDirection, Vec3f)
FUNC_GLUE_OUT(getUp, Vec3f)
FUNC_GLUE_OUT(getRight, Vec3f)
FUNC_GLUE_IN(lookAt, const Vec3f&)
FUNC_GLUE_IN(rotate, const Rotation&)
FUNC_GLUE_IN(setOrientation, const Rotation&)
FUNC_GLUE_OUT(getOrientation, Rotation)
FUNC_GLUE_IN(setNearLimit, float)
FUNC_GLUE_OUT(getNearLimit, float)
FUNC_GLUE_IN(setVisibilityLimit, float)
FUNC_GLUE_OUT(getVisibilityLimit, float)
FUNC_GLUE_IN(setAspectRatio, float)
FUNC_GLUE_OUT(getAspectRatio, float)
FUNC_GLUE_IN(setFieldOfView, float)
FUNC_GLUE_OUT(getFieldOfView, float)
FUNC_GLUE_IN(setProjectionType, const String&)
FUNC_GLUE_OUT(getProjectionType, String)
	
ResultType
Camera::setViewpoint( const IObject *vp )
{
	if ( OK == myRenderableCamera->setViewpoint( vp ) ) {
		_trigger();
	}
	return OK;
}


ResultType
Camera::bindToViewpoint( IObject *vp )
{
	IObject *oldvp = myRenderableCamera->getBoundViewpoint();
	if ( NULL != oldvp ) {
		// First unbind previous viewpoint
		oldvp->setProperty("isBound", false);
		oldvp->setProperty("__cameraBoundFrom", NULL);
	}

	ResultType result = myRenderableCamera->bindToViewpoint(vp);

	// If called with NULL, just unbind
	if ( vp != NULL ) {
		vp->setProperty("isBound", true);
		vp->setProperty("__cameraBoundFrom", this);
	}

	return result;
}

void
Camera::unbindViewpointIfBound( const IObject *vp )
{
	if ( vp == myRenderableCamera->getBoundViewpoint() ) {
		(void)bindToViewpoint(NULL);
	}
}

Matrix
Camera::getProjectionMatrix() const
{
	Matrix m;
	myRenderableCamera->getProjectionMatrix(m);
	return m;
}

Matrix
Camera::getViewMatrix() const
{
	Matrix m;
	myRenderableCamera->getViewMatrix(m);
	return m;
}

IObject*
Camera::getProjectionMatrixField() const
{
	Matrix m;
	myRenderableCamera->getProjectionMatrix(m);
	SFMatrix3D* mat = dynamic_cast<SFMatrix3D*>(getEngine()->createObject("SFMatrix3D"));
	if (mat == NULL)
		return NULL;

	mat->setValue(m);
	mat->unref();
	return mat;
}

IObject*
Camera::getViewMatrixField() const
{
	Matrix m;
	myRenderableCamera->getViewMatrix(m);
	SFMatrix3D* mat = dynamic_cast<SFMatrix3D*>(getEngine()->createObject("SFMatrix3D"));
	if (mat == NULL)
		return NULL;

	mat->setValue(m);
	mat->unref();
	return mat;
}

Vec3f
Camera::worldToNDC(const Vec3f& worldPos) const
{
	Vec3f v;
	(getProjectionMatrix() * getViewMatrix()).multMatrixVec(worldPos, v);
	return v;
}

Vec3f
Camera::ndcToWorld(const Vec3f& ndcPos) const
{
	Vec3f v;
	(getProjectionMatrix() * getViewMatrix()).inverse().multMatrixVec(ndcPos, v);
	return v;
}

Vec3f
Camera::ndcToScreen(const Vec3f& ndcPos) const
{
	IWindow* win = IInstance::getIInstance()->getIWindow();
	if (win != NULL)
	{
		int nCWidth = (win->getWidth()/2);
		int nCHeight = (win->getHeight()/2);

		Vec3f screenPos;
		screenPos[0] = nCWidth + (nCWidth * -ndcPos[0]);
		screenPos[1] = nCHeight + (nCHeight * ndcPos[1]);
		screenPos[2] = ndcPos[2];
		return screenPos;
	}

	return ndcPos;
}

Vec3f
Camera::screenToNDC(const Vec3f& screenPos) const
{
	IWindow* win = IInstance::getIInstance()->getIWindow();
	if (win != NULL)
	{
		Vec3f ndcPos;

		int nCWidth = (win->getWidth()/2);
		int nCHeight = (win->getHeight()/2);

		ndcPos[0] = -(screenPos[0] - nCWidth) / nCWidth;
		ndcPos[1] = (screenPos[1] - nCHeight) / nCHeight;
		ndcPos[2] = screenPos[2];
		return ndcPos;
	}

	return screenPos;
}

Vec3f
Camera::worldToScreen(const Vec3f& worldPos) const
{
	return ndcToScreen(worldToNDC(worldPos));
}

Vec3f
Camera::screenToWorld(const Vec3f& screenPos) const
{
	return ndcToWorld(screenToNDC(screenPos));
}
