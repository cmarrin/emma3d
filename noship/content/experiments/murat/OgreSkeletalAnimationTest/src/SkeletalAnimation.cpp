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

#include "SkeletalAnimation.h"

#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
INT WINAPI WinMain( HINSTANCE hInst, HINSTANCE, LPSTR strCmdLine, INT )
#else
int main(int argc, char **argv)
#endif
{
    // Create application object
    SkeletalApplication app;


	//int len = sizeof(SkeletalApplication);

    try {
        app.go();
    } catch( Exception& e ) {
#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
        MessageBox( NULL, e.getFullDescription().c_str(), "An exception has occured!", MB_OK | MB_ICONERROR | MB_TASKMODAL);
#else
        std::cerr << "An exception has occured: " << e.getFullDescription();
#endif
    }


    return 0;
}

#ifdef __cplusplus
}
#endif

int gCounter =0;

bool SkeletalAnimationFrameListener::frameStarted(const FrameEvent& evt)
{
	gCounter++;

    for (int i = 0; i < NUM_ROBOTS; ++i)
    {

		if ( gCounter == 120 )
		{
	        //mAnimState[i]->setEnabled(false);
			mAnimStateRun[i]->setEnabled(true);
			//mAnimStateRun[i]->setWeight(1.0f);
		}

		if ( gCounter >=120 )
		{
	        mAnimStateRun[i]->addTime(evt.timeSinceLastFrame * mAnimationSpeed[i]);
			mAnimState[i]->addTime(evt.timeSinceLastFrame * mAnimationSpeed[i]);
		}
		else
		{
			mAnimState[i]->addTime(evt.timeSinceLastFrame * mAnimationSpeed[i]);
		}

		// to move the robots mSceneNodes[i]->translate(mAnimationSpeed[i], 0, 0 );

		/*if ( gCounter == 240 )
		{
			gCounter = 0;
	        mAnimState[i]->setEnabled(true);
			mAnimStateRun[i]->setEnabled(false);
		}*/
    }

    // Call default
    return ExampleFrameListener::frameStarted(evt);

}


void SkeletalApplication::createScene(void)
{

	//int sizeSN = sizeof(SceneNode);
	//int sizeN  = sizeof(Node);
	//int sizeE  = sizeof(Entity);

	//SHADOWS mSceneMgr->setShadowTechnique( SHADOWTYPE_STENCIL_ADDITIVE );

	{ // create ground

		Plane plane( Vector3::UNIT_Y, 0 );

		MeshManager::getSingleton().createPlane("ground",
           ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, plane,
           1500,1500,20,20,true,1,5,5,Vector3::UNIT_Z);
		
		Entity* ent = mSceneMgr->createEntity( "GroundEntity", "ground" );
		ent->setMaterialName("Examples/Rockwall");
		ent->setCastShadows(false);
		mSceneMgr->getRootSceneNode()->createChildSceneNode()->attachObject(ent);


	}



    // Setup animation default
    Animation::setDefaultInterpolationMode(Animation::IM_LINEAR);
    Animation::setDefaultRotationInterpolationMode(Animation::RIM_LINEAR);

    // Set ambient light
    mSceneMgr->setAmbientLight(ColourValue(0.5, 0.5, 0.5));
    
    Entity *ent;
    int row = 0;
    int column = 0;
    for (int i = 0; i < NUM_ROBOTS; ++i, ++column)
    {
        if (column > ROW_COUNT)
        {
            ++row;
            column = 0;
        }

        ent = mSceneMgr->createEntity("robot" + StringConverter::toString(i), "robot.mesh");
		//ent = mSceneMgr->createEntity("robot" + StringConverter::toString(i), "ninja.mesh");
        
		initializeMesh(ent);

		//SHADOWS ent->setCastShadows(true);

		// Add entity to the scene node
        mSceneNodes[i] = mSceneMgr->getRootSceneNode()->createChildSceneNode(
								Vector3(-(row*100), 0,(column*50)));
		
		mSceneNodes[i]->attachObject(ent);

        mAnimState[i] = ent->getAnimationState("Walk");
        mAnimState[i]->setEnabled(true);

        mAnimStateRun[i] = ent->getAnimationState("Shoot");
        //mAnimStateRun[i] = ent->getAnimationState("Attack1");
        mAnimStateRun[i]->setEnabled(false);


        mAnimationSpeed[i] = Math::RangeRandom(0.5, 1.5);
    }

    // Give it a little ambience with lights
    Light* l;
    l = mSceneMgr->createLight("BlueLight");
    l->setPosition(-200,-80,-100);
    l->setDiffuseColour(0.5, 0.5, 1.0);

    l = mSceneMgr->createLight("GreenLight");
    l->setPosition(0,0,-100);
    l->setDiffuseColour(0.5, 1.0, 0.5);

    // Position the camera
    mCamera->setPosition(100,50,200);
    mCamera->lookAt(-50,50,0);

    // Report whether hardware skinning is enabled or not
    Technique* t = ent->getSubEntity(0)->getMaterial()->getBestTechnique();
    Pass* p = t->getPass(0);
    if (p->hasVertexProgram() && 
        p->getVertexProgram()->isSkeletalAnimationIncluded())
    {
        mWindow->setDebugText("Hardware skinning is enabled");
    }
    else
    {
        mWindow->setDebugText("Software skinning is enabled");
    }


	m_Listener.m_sceneManager = mSceneMgr;

	// Add the render queue listener
	//mSceneMgr->addRenderQueueListener(&m_Listener);

	// Changed. Now create a scene node, attach emmafooshape to it as a renderable

	if ( NULL == m_pEmmaShape )
	{
		m_pEmmaShape = new EmmaFooShape();
	}
	m_pEmmaShape->render(mSceneMgr);


    //m_pEmmaSceneNode = mSceneMgr->getRootSceneNode()->createChildSceneNode(Vector3(-100, 0,0));
	//m_pEmmaSceneNode->attachObject(m_pEmmaShape);

	mSceneNodes[0]->attachObject(m_pEmmaShape);

}

// Create new frame listener
void SkeletalApplication::createFrameListener(void)
{
    mFrameListener= new SkeletalAnimationFrameListener(this, mWindow, mCamera);
    mRoot->addFrameListener(mFrameListener);
}

// query this mesh about everything...

void SkeletalApplication::initializeMesh(Entity* ent)
{
	myMesh = new EmmaMeshOgreBinary(this, ent);
}

//**************************************************

void EmmaMeshOgreBinary::initializeSkeleton()
{

	mySkeleton = new EmmaSkeletonOgreBinary(this);

}

//**************************************************

void EmmaSkeletonOgreBinary::initializeAnimations()
{
	//mAnimState[i] = ent->getAnimationState("Walk");


	Entity* ent = myParent->myEntity;

	myOgreAnimStates = ent->getAllAnimationStates();

	// for each animation state, create an emma animation state ogre binary object

	// typedef std::map<String, AnimationState> AnimationStateSet;
    AnimationStateSet::iterator i, iend;
    iend = myOgreAnimStates->end();
    for (i = myOgreAnimStates->begin(); i != iend; ++i) 
	{
		EmmaAnimationStateOgreBinary* a = new EmmaAnimationStateOgreBinary(this);

		a->myAnimState  = &(i->second);

		a->initialize();
    }
}

void EmmaAnimationStateOgreBinary::initialize()
{
	// normally these states would not be kept here,
	// this is just for the exercise

	name	= myAnimState->getAnimationName();
	enabled = myAnimState->getEnabled();
	weight	= myAnimState->getWeight();
	position= myAnimState->getTimePosition();
	length	= myAnimState->getLength();
	loop	= myAnimState->getLoop();

	char s[1024];

	sprintf(s, "Animation \"%s\" : enabled=%d, weight=%f, position=%f, length=%f, loop=%d\n\n",
		name.c_str(),
		enabled,
		weight,
		position,
		length,
		loop);

	OutputDebugString(s);

}

// http://www.ogre3d.org/docs/api/html/namespaceOgre.html#a668
/* 
RENDER_QUEUE_BACKGROUND 	Use this queue for objects which must be rendered first e.g. backgrounds.
RENDER_QUEUE_SKIES_EARLY 	First queue (after backgrounds), used for skyboxes if rendered first.
RENDER_QUEUE_1 	
RENDER_QUEUE_2 	
RENDER_QUEUE_WORLD_GEOMETRY_1 	
RENDER_QUEUE_3 	
RENDER_QUEUE_4 	
RENDER_QUEUE_MAIN 	The default render queue.
RENDER_QUEUE_6 	
RENDER_QUEUE_7 	
RENDER_QUEUE_WORLD_GEOMETRY_2 	
RENDER_QUEUE_8 	
RENDER_QUEUE_9 	
RENDER_QUEUE_SKIES_LATE 	Penultimate queue(before overlays), used for skyboxes if rendered last.
RENDER_QUEUE_OVERLAY 	Use this queue for objects which must be rendered last e.g. overlays.
*/

void 	EmmaRenderQueueListener::renderQueueStarted (RenderQueueGroupID id, bool &skipThisQueue)
{
	if ( RENDER_QUEUE_SKIES_LATE == id )
	{
		if ( NULL == m_pEmmaShape )
		{
			m_pEmmaShape = new EmmaFooShape();
		}
		m_pEmmaShape->render(m_sceneManager);
		OutputDebugString("Emma : renderQueueStarted\n");
	}
}


void 	EmmaRenderQueueListener::renderQueueEnded (RenderQueueGroupID id, bool &repeatThisQueue)
{
	//OutputDebugString("Emma : renderQueueEnded\n");

}


void	EmmaFooShape::initializeBuffers()
{
	if ( mInitialized )
	{
		return;
	}

	mInitialized = true;


    float* mLockPtr = static_cast<float*>( 
            mMainBuf->lock(HardwareBuffer::HBL_DISCARD) );


    static float basicTexData[8] = {
        0.0, 1.0,
        1.0, 1.0,
        0.0, 0.0,
        1.0, 0.0 };

	float* pTexData;
	RGBA*  pCol;
	RGBA colour = 0xAAAAAA80;

	pTexData = basicTexData;


    // Left-top  -50, 0, 100
	// Positions
    *mLockPtr++ = -50.0f;
    *mLockPtr++ = 100.0f;
    *mLockPtr++ = 100.0f;
	// Colour
	// Convert float* to RGBA*
    pCol = static_cast<RGBA*>(static_cast<void*>(mLockPtr));
    *pCol++ = colour;
    // Update lock pointer
    mLockPtr = static_cast<float*>(static_cast<void*>(pCol));
	// Texture coords
	*mLockPtr++ = *pTexData++;
	*mLockPtr++ = *pTexData++;

	// Right-top
    *mLockPtr++ = 50.0f;
    *mLockPtr++ = 100.0f;
    *mLockPtr++ = 100.0f;
	// Colour
	// Convert float* to RGBA*
    pCol = static_cast<RGBA*>(static_cast<void*>(mLockPtr));
    *pCol++ = colour;
    // Update lock pointer
    mLockPtr = static_cast<float*>(static_cast<void*>(pCol));
	// Texture coords
	*mLockPtr++ = *pTexData++;
	*mLockPtr++ = *pTexData++;


	// Left-bottom
    *mLockPtr++ = -50.0f;
    *mLockPtr++ = 0.0f;
    *mLockPtr++ = 100.0f;
	// Colour
	// Convert float* to RGBA*
    pCol = static_cast<RGBA*>(static_cast<void*>(mLockPtr));
    *pCol++ = colour;
    // Update lock pointer
    mLockPtr = static_cast<float*>(static_cast<void*>(pCol));
	// Texture coords
	*mLockPtr++ = *pTexData++;
	*mLockPtr++ = *pTexData++;



	// Right-bottom
    *mLockPtr++ = 50.0f;
    *mLockPtr++ = 0.0f;
    *mLockPtr++ = 100.0f;
	// Colour
	// Convert float* to RGBA*
    pCol = static_cast<RGBA*>(static_cast<void*>(mLockPtr));
    *pCol++ = colour;
    // Update lock pointer
    mLockPtr = static_cast<float*>(static_cast<void*>(pCol));
	// Texture coords
	*mLockPtr++ = *pTexData++;
	*mLockPtr++ = *pTexData++;

	mBox.setExtents(Vector3(-50.0f,0.0f,100.f), Vector3(100.0f,100.0f,100.0f) );

    mMainBuf->unlock();


}
	
void	EmmaFooShape::createBuffers()
{
	if ( mCreated )
	{
		return;
	}

	mCreated = true;

    /* Allocate / reallocate vertex data
        Note that we allocate enough space for ALL the billboards in the pool, but only issue
        rendering operations for the sections relating to the active billboards
    */

    /* Alloc positions   ( 4 verts per billboard, 3 components )
                colours     ( 1 x RGBA per vertex )
                indices     ( 6 per billboard ( 2 tris ) )
                tex. coords ( 2D coords, 4 per billboard )
    */
    mVertexData = new VertexData();
    mIndexData  = new IndexData();

    mVertexData->vertexCount = mPoolSize * 4;
    mVertexData->vertexStart = 0;

    // Vertex declaration
    VertexDeclaration* decl = mVertexData->vertexDeclaration;
    VertexBufferBinding* binding = mVertexData->vertexBufferBinding;

    size_t offset = 0;
    decl->addElement(0, offset, VET_FLOAT3, VES_POSITION);
    offset += VertexElement::getTypeSize(VET_FLOAT3);
    decl->addElement(0, offset, VET_COLOUR, VES_DIFFUSE);
    offset += VertexElement::getTypeSize(VET_COLOUR);
    decl->addElement(0, offset, VET_FLOAT2, VES_TEXTURE_COORDINATES, 0);

    mMainBuf = 
        HardwareBufferManager::getSingleton().createVertexBuffer(
            decl->getVertexSize(0),
            mVertexData->vertexCount, 
            HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE);

    // bind position and diffuses
    binding->setBinding(0, mMainBuf);


    mIndexData->indexStart = 0;
    mIndexData->indexCount = mPoolSize * 6;

    mIndexData->indexBuffer = HardwareBufferManager::getSingleton().
        createIndexBuffer(HardwareIndexBuffer::IT_16BIT,
            mIndexData->indexCount,
            HardwareBuffer::HBU_STATIC_WRITE_ONLY);

    /* Create indexes (will be the same every frame)
        Using indexes because it means 1/3 less vertex transforms (4 instead of 6)

        Billboard layout relative to camera:

        2-----3
        |    /|
        |  /  |
        |/    |
        0-----1
    */

    ushort* pIdx = static_cast<ushort*>(
        mIndexData->indexBuffer->lock(0,
            mIndexData->indexBuffer->getSizeInBytes(),
            HardwareBuffer::HBL_DISCARD) );

    for(
        size_t idx, idxOff, bboard = 0;
        (int)bboard < mPoolSize;
        ++bboard )
    {
        // Do indexes
        idx    = bboard * 6;
        idxOff = bboard * 4;

        pIdx[idx] = static_cast<unsigned short>(idxOff); // + 0;, for clarity
        pIdx[idx+1] = static_cast<unsigned short>(idxOff + 1);
        pIdx[idx+2] = static_cast<unsigned short>(idxOff + 3);
        pIdx[idx+3] = static_cast<unsigned short>(idxOff + 0);
        pIdx[idx+4] = static_cast<unsigned short>(idxOff + 3);
        pIdx[idx+5] = static_cast<unsigned short>(idxOff + 2);

    }

    mIndexData->indexBuffer->unlock();

}

void	EmmaFooShape::render(SceneManager* s)
{
	// push our object into the ogre hardware buffers and render it

	createBuffers();

	initializeBuffers();
	
	renderBuffers(s);
}

void	EmmaFooShape::renderBuffers(SceneManager* s)
{
	//RenderSystem *r = Root::getSingleton().getRenderSystem();

	//Matrix4 xform = Matrix4::IDENTITY;
    //r->_setWorldMatrix(xform);

	//r->setClipPlanes

    //s->getRenderQueue()->addRenderable(this);

	//mRenderOp is in SimpleRenderable
    mRenderOp.operationType = RenderOperation::OT_TRIANGLE_LIST;
    mRenderOp.useIndexes = true;

    mRenderOp.vertexData = mVertexData;
    mRenderOp.vertexData->vertexCount = mPoolSize * 4;
    mRenderOp.vertexData->vertexStart = 0;

    mRenderOp.indexData = mIndexData;
    mRenderOp.indexData->indexCount = mPoolSize * 6;
    mRenderOp.indexData->indexStart = 0;

	//mRenderOp.srcRenderable = this;
}
