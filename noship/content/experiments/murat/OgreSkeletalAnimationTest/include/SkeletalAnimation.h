/*
-----------------------------------------------------------------------------
This source file is part of OGRE
(Object-oriented Graphics Rendering Engine)
For the latest info, see http://www.ogre3d.org/

Copyright (c) 2000-2005 The OGRE Team
Also see acknowledgements in Readme.html

You may use this sample code for anything you like, it is not covered by the
LGPL like the rest of the engine.
-----------------------------------------------------------------------------
*/
/*
-----------------------------------------------------------------------------
Filename:    SkeletalAnimation.h
Description: Specialisation of OGRE's framework application to show the
skeletal animation feature, including spline animation.
-----------------------------------------------------------------------------
*/


#include "ExampleApplication.h"

#define NUM_ROBOTS 1
#define ROW_COUNT 1

AnimationState* mAnimState[NUM_ROBOTS];
AnimationState* mAnimStateRun[NUM_ROBOTS];

SceneNode* mSceneNodes[NUM_ROBOTS];

Real mAnimationSpeed[NUM_ROBOTS];


class SkeletalApplication;
class EmmaSkeletonOgreBinary;
class EmmaMeshOgreBinary;

// Event handler to animate
class SkeletalAnimationFrameListener : public ExampleFrameListener
{
protected:
public:
	SkeletalAnimationFrameListener(SkeletalApplication* app, RenderWindow* win, Camera* cam)
		: ExampleFrameListener(win, cam)
	{
		myApp = app;
	}

	bool frameStarted(const FrameEvent& evt);

private:
	SkeletalApplication*	myApp;
};

//**************************************

#include <OgreRenderQueueListener.h>
#include <OgreSimpleRenderable.h>



class EmmaFooShape : public SimpleRenderable
{
public :
	EmmaFooShape() : mInitialized(false), mCreated(false), mPoolSize(1)
	{
		//mDrawn = false;

		//this->setMaterial("BaseWhiteNoLighting");
	}

	/// Implementation of Ogre::SimpleRenderable
	virtual Ogre::Real getBoundingRadius(void) const
	{
		return Math::Sqrt(std::max(mBox.getMaximum().squaredLength(), mBox.getMinimum().squaredLength())); 
	}

	/// Implementation of Ogre::SimpleRenderable
	virtual Ogre::Real getSquaredViewDepth(const Ogre::Camera* cam) const
	{
		Vector3 vMin, vMax, vMid, vDist;
		vMin = mBox.getMinimum();
		vMax = mBox.getMaximum();
		vMid = ((vMin - vMax) * 0.5) + vMin;
		vDist = cam->getDerivedPosition() - vMid;

		return vDist.squaredLength();
	}
	const Quaternion &getWorldOrientation(void) const
	{
		return Quaternion::IDENTITY;
	}

	const Vector3 &getWorldPosition(void) const
	{
		return Vector3::ZERO;
	}
	void	render(SceneManager*);
	void	createBuffers();
	void	initializeBuffers();
	void	renderBuffers(SceneManager*);

	/*void _updateRenderQueue(RenderQueue* queue)
    {
		queue->addRenderable(this, RENDER_QUEUE_WORLD_GEOMETRY_1);
	}*/

private:

	HardwareVertexBufferSharedPtr mMainBuf;
	IndexData* mIndexData;
	VertexData* mVertexData;

	bool	mInitialized;
	bool	mCreated;
	int mPoolSize;

};


class EmmaRenderQueueListener : public RenderQueueListener
{
public :
	EmmaRenderQueueListener() : m_sceneManager(NULL), m_pEmmaShape(NULL)
	{
	}

	virtual void 	renderQueueStarted (RenderQueueGroupID id, bool &skipThisQueue);
	virtual void 	renderQueueEnded (RenderQueueGroupID id, bool &repeatThisQueue);

	SceneManager*			m_sceneManager;

private:
	EmmaFooShape*			m_pEmmaShape;

};

//**************************************

class EmmaAnimationStateOgreBinary 
{
public :

	EmmaAnimationStateOgreBinary(EmmaSkeletonOgreBinary* a) :
	   myParent(a),
		   enabled(false),
		   weight(1.0),
		   position(0.0),
		   length(0.0),
		   loop(false),
		   name(""),
		   myAnimState(NULL)
	   {
	   }

	   void initialize();

	   void setEnabled(bool a) 
	   { 
		   enabled=a;
	   }

	   void setWeight(float a)
	   {
		   weight = a;
	   }

	   void setPosition(float a)
	   {
		   position = a;
	   }
	   void setLength(float a)
	   {
		   length = a;
	   }
	   void setLoop(bool a)
	   {
		   loop = a;
	   }

	   bool enabled;
	   float weight;
	   float position;
	   float length;
	   bool  loop;
	   String name;

	   EmmaSkeletonOgreBinary* myParent;

	   AnimationState*	myAnimState;

};

class EmmaSkeletonOgreBinary 
{
public :
	EmmaSkeletonOgreBinary(EmmaMeshOgreBinary* a):
	   myParent(a)
	   {
		   initializeAnimations();
	   }
	   EmmaMeshOgreBinary* myParent;

private:
	void initializeAnimations();

	std::vector<EmmaAnimationStateOgreBinary*> myAnims;

	Ogre::AnimationStateSet*	myOgreAnimStates;

};

class EmmaMeshOgreBinary 
{
public :
	EmmaMeshOgreBinary(SkeletalApplication* a, Entity* e) :
	   myParent(a),
		   myEntity(e)
	   {
		   initializeSkeleton();
	   }
	   SkeletalApplication* myParent;
	   Entity* myEntity;
private:

	void initializeSkeleton();

	EmmaSkeletonOgreBinary* mySkeleton;
};

//**************************************************

class SkeletalApplication : public ExampleApplication
{
public:
	SkeletalApplication() : myMesh(NULL), m_pEmmaShape(NULL), m_pEmmaSceneNode(NULL)
	{
	}

	EmmaMeshOgreBinary*	myMesh;

protected:

	// Just override the mandatory create scene method
	void createScene(void);

	// Create new frame listener
	void createFrameListener(void);

private:
	void initializeMesh(Entity* ent);

	EmmaRenderQueueListener	m_Listener;

	HashMap<String*,SceneNode*> myMap;


	EmmaFooShape*	m_pEmmaShape;
	SceneNode*		m_pEmmaSceneNode;
};