#include "StdAfx.h"
#include "Scene.h"

#include "resource.h"

using namespace Ogre;

class RenderableMesh : public Ogre::SimpleRenderable
{
public:
	RenderableMesh()
	{
		_initialize();
	}
	virtual ~RenderableMesh()
	{
	}

	/// Implementation of Ogre::SimpleRenderable
	virtual Ogre::Real			getBoundingRadius(void) const
	{
		return Ogre::Math::Sqrt(std::max(mBox.getMaximum().squaredLength(), mBox.getMinimum().squaredLength())); 
	}

	virtual Ogre::Real			getSquaredViewDepth(const Ogre::Camera* cam) const
	{
		Ogre::Vector3 vMin, vMax, vMid, vDist;
		vMin = mBox.getMinimum();
		vMax = mBox.getMaximum();
		vMid = ((vMin - vMax) * 0.5) + vMin;
		vDist = cam->getDerivedPosition() - vMid;

		return vDist.squaredLength();
	}

	const Ogre::Quaternion &	getWorldOrientation(void) const
	{
		return Ogre::Quaternion::IDENTITY;
	}
	const Ogre::Vector3 &		getWorldPosition(void) const
	{
		return Ogre::Vector3::ZERO;
	}

private:
	void _initialize()
	{
		/*
		vertex [
			-2, 2, 0,  0.0, 0.0,
			  2, 2, 0,  1.0, 0.0,
			-2,-2, 0,  0.0, 1.0,
			  2,-2, 0,  1.0, 1.0,
		]
		index [
			0, 3, 1,
			0, 2, 3,
		]
		meshType "TRIANGLE_INDEXED"
		vertexDefinition [ "VEC3F", "POSITION", "VEC2F", "TEXTURE_COORDINATES" ]
		vertexType "HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE"
		indexType "HBU_STATIC_WRITE_ONLY"
		*/

		// create vertex and index data structures
		myOgreVertexData = new Ogre::VertexData();
		myOgreIndexData  = new Ogre::IndexData();

		myOgreVertexData->vertexStart	= 0;
		myOgreVertexData->vertexCount	= 4;

		myOgreIndexData->indexStart = 0;
		myOgreIndexData->indexCount = 6;

		size_t offset = 0;
		myOgreVertexData->vertexDeclaration->addElement(0, offset, VET_FLOAT3, VES_POSITION);
		offset += VertexElement::getTypeSize(VET_FLOAT3);
		myOgreVertexData->vertexDeclaration->addElement(0, offset, VET_FLOAT2, VES_TEXTURE_COORDINATES, 0);

		myOgreMainBuf = 
			Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
				myOgreVertexData->vertexDeclaration->getVertexSize(0),
				myOgreVertexData->vertexCount, 
				//Ogre::HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE);
				Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);

		assert(!myOgreMainBuf.isNull());

		// bind position and diffuses
		myOgreVertexData->vertexBufferBinding->setBinding(0, myOgreMainBuf);

		myOgreIndexData->indexBuffer = 
			Ogre::HardwareBufferManager::getSingleton().
				createIndexBuffer(Ogre::HardwareIndexBuffer::IT_32BIT, //TODO IT_16BIT
					myOgreIndexData->indexCount,
					Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
		assert(!myOgreIndexData->indexBuffer.isNull());

		// fill the index buffer
		{
			static int pIndex[] = {
							0, 3, 1,
							0, 2, 3 };

			ushort* pIdx = static_cast<ushort*>(
				myOgreIndexData->indexBuffer->lock(0,
					myOgreIndexData->indexBuffer->getSizeInBytes(),
					HardwareBuffer::HBL_DISCARD) );

			memcpy(pIdx,pIndex,sizeof(int)*6);
			myOgreIndexData->indexBuffer->unlock();
		}


		// fill the vertex buffer
		{
			static float basicTexData[8] = {
				0.0, 1.0,
				1.0, 1.0,
				0.0, 0.0,
				1.0, 0.0 };

			float* pTexData;
			pTexData = basicTexData;

			float* mLockPtr = static_cast<float*>(myOgreMainBuf->lock(HardwareBuffer::HBL_DISCARD) );

			// Left-top 
			*mLockPtr++ = -20.0f;
			*mLockPtr++ = 20.0f;
			*mLockPtr++ = 0.0f;
			// Texture coords
			*mLockPtr++ = *pTexData++;
			*mLockPtr++ = *pTexData++;

			// Right-top
			*mLockPtr++ = 20.0f;
			*mLockPtr++ = 20.0f;
			*mLockPtr++ = 0.0f;
			// Texture coords
			*mLockPtr++ = *pTexData++;
			*mLockPtr++ = *pTexData++;


			// Left-bottom
			*mLockPtr++ = -20.0f;
			*mLockPtr++ = -20.0f;
			*mLockPtr++ = 0.0f;
			// Texture coords
			*mLockPtr++ = *pTexData++;
			*mLockPtr++ = *pTexData++;



			// Right-bottom
			*mLockPtr++ = 20.0f;
			*mLockPtr++ = -20.0f;
			*mLockPtr++ = 0.0f;
			// Texture coords
			*mLockPtr++ = *pTexData++;
			*mLockPtr++ = *pTexData++;

			mBox.setExtents(Vector3(-20.0f,-20.0f,0.f), Vector3(20.0f,20.0f,0.0f) );
			
			myOgreMainBuf->unlock();
		}




		// set render operation
		mRenderOp.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
		mRenderOp.useIndexes = true;

		mRenderOp.vertexData = myOgreVertexData;
		mRenderOp.vertexData->vertexCount = myOgreVertexData->vertexCount;
		mRenderOp.vertexData->vertexStart = 0;

		mRenderOp.indexData = myOgreIndexData;
		mRenderOp.indexData->indexCount = myOgreIndexData->indexCount;
		mRenderOp.indexData->indexStart = 0;

	}

	Ogre::HardwareVertexBufferSharedPtr		myOgreMainBuf;
	Ogre::IndexData*						myOgreIndexData;
	Ogre::VertexData*						myOgreVertexData;

};



CScene::CScene(void)
{
}

CScene::~CScene(void)
{
    // I'm sure I need to be deleting some things, but I'm not 
    // that familiar with Ogre memory management, yet.
}

//
// Name :         CScene::CreateScene(Ogre::SceneManager *pSceneManager)
// Description :  Create an Ogre scene.  I'm creating a simple scene with
//                a robot and a ninja. Both start walking.
//
void CScene::CreateScene(Ogre::SceneManager *mSceneMgr)
{
	/*
	RenderableMesh* m = new RenderableMesh();

    // Set up a material for the mesh
    MaterialPtr skyMat = MaterialManager::getSingleton().create("SkyMat",
        ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

    // Use a cloudy sky
    TextureUnitState* t = skyMat->getTechnique(0)->getPass(0)->createTextureUnitState("clouds.jpg");

	// Scroll the clouds
    //t->setScrollAnimation(0.15, 0);

    m->setMaterial("SkyMat");


    // Add entity to the root scene node
    //SceneNode* node = 
      //  mSceneMgr->getRootSceneNode()->createChildSceneNode(Vector3(30, 0, 0));

    //node->attachObject(m);
	*/





	
        Entity *ent = mSceneMgr->createEntity("fish", "turquoisediscus.mesh");

        // Set up a material for the skydome
        //MaterialPtr skyMat = MaterialManager::getSingleton().create("SkyMat",
        //    ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		// Perform no dynamic lighting on the sky
        //skyMat->setLightingEnabled(false);
        // Use a cloudy sky
        //TextureUnitState* t = skyMat->getTechnique(0)->getPass(0)->createTextureUnitState("clouds.jpg");
        // Scroll the clouds
        //t->setScrollAnimation(0.15, 0);

        // System will automatically set no depth write

        // Create a skydome
        //mSceneMgr->setSkyDome(true, "SkyMat", -5, 2);

        //ent->setMaterialName("SkyMat");

        // Add entity to the root scene node
        SceneNode* nodeFish = 
            mSceneMgr->getRootSceneNode()->createChildSceneNode(Vector3(0, 0, 0));

		nodeFish->setScale(200.0,200.0,200.0);

        nodeFish->attachObject(ent);
		
		mSceneMgr->setAmbientLight(ColourValue(0.5,0.5,0.5));

        Light* l;
        l = mSceneMgr->createLight("WhiteLight");
        l->setPosition(0,0,500);
        l->setDiffuseColour(1.0,1.0,1.0);

}

//
// Name :         CScene::frameStarted(const FrameEvent& evt)
// Description :  The callback function to indicate a new frame is started.
//

bool CScene::frameStarted(const FrameEvent& evt)
{
    return true;
}