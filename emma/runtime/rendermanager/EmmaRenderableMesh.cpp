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
#include "EmmaRenderableMesh.h"
#include "EmmaRenderManager.h"
#include "EmmaIInstance.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "OgreHardwareBufferManager.h"
#include "OgreCamera.h"

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableMesh::RenderableMesh(IObject* i,RenderableType t, IRenderable* p) :
Emma::Renderable(i,t,p),
myOgreMainBuf(NULL),
myOgreIndexData(NULL),
myOgreVertexData(NULL),
myIndexNum(0),
myVertexNum(0),
myIndex(NULL),
myVertex(NULL),
myFloatsPerVertex(3)
{
	((RenderManager*)(IInstance::getIInstance()->getRenderManager()))->getOgreInstance()->addSimpleRenderable(this);
}

RenderableMesh::~RenderableMesh()
{
	if ( myMovableObject )
	{
		//Ogre deletes this when root is deleted 
		//delete myMovableObject;
		myMovableObject = NULL;
	}

	if ( myOgreVertexData )
	{
		delete myOgreVertexData;
		myOgreVertexData = NULL;
	}

	if ( myOgreIndexData )
	{
		delete myOgreIndexData;
		myOgreIndexData = NULL;
	}
	((RenderManager*)(IInstance::getIInstance()->getRenderManager()))->getOgreInstance()->removeSimpleRenderable(this);
}

ResultType
RenderableMesh::initialize()
{
	return OK;
}

ResultType RenderableMesh::finalize()
{
	delete this;
	return OK;
}

Ogre::Real RenderableMesh::getBoundingRadius(void) const
{
	return Ogre::Math::Sqrt(std::max(mBox.getMaximum().squaredLength(), mBox.getMinimum().squaredLength())); 
}

/// Implementation of Ogre::SimpleRenderable
Ogre::Real RenderableMesh::getSquaredViewDepth(const Ogre::Camera* cam) const
{
	Ogre::Vector3 vMin, vMax, vMid, vDist;
	vMin = mBox.getMinimum();
	vMax = mBox.getMaximum();
	vMid = ((vMin - vMax) * 0.5) + vMin;
	vDist = cam->getDerivedPosition() - vMid;

	return vDist.squaredLength();
}

const Ogre::Quaternion & RenderableMesh::getWorldOrientation(void) const
{
	return Ogre::Quaternion::IDENTITY;
}

const Ogre::Vector3 & RenderableMesh::getWorldPosition(void) const
{
	return Ogre::Vector3::ZERO;
}

ResultType RenderableMesh::beginFieldFiring(const char* property, const Value& value)
{
	IInstance::getIInstance()->getRenderManager()->lock();

	if ( strcmp(property, "vertex") == 0 )
	{
		if ( value.getNum() > 0 )
		{
			// make sure the vertex definition is initialized
			if ( 0 == myOgreVertexData->vertexDeclaration->getVertexSize(0) )
			{
				Value valueVD;
				if ( OK == myObject->getProperty("vertexDefinition",valueVD) )
				{
					_initializeVertexDefinition(valueVD);
				}
			}

			// if this is set properly already, if not wait until vertexDefinition fires
			if ( 0 != myOgreVertexData->vertexDeclaration->getVertexSize(0) )
			{
				if ( myVertexNum != value.getNum() )
				{
					// size change !
					_resizeVertexBuffer(value.getNum());
				}

				assert(myVertexNum>0);
				assert(value.getFloatV() != NULL);

				myVertex = const_cast<float*>(value.getFloatV());

				float* mLockPtr = static_cast<float*>( 
						myOgreMainBuf->lock(Ogre::HardwareBuffer::HBL_NORMAL) );

				memcpy(mLockPtr, myVertex, sizeof(float)*myVertexNum);

				myOgreMainBuf->unlock();

				// unfortunately, we have to update the bounding box everytime the vertex field fires...
				// this will effect the frame rate
				_recomputeBoundingBox();
			}
		}
	}
	else if ( strcmp(property, "index") == 0 )
	{
		if ( value.getNum() > 0 && myOgreIndexData ) //&& !myOgreIndexData->indexBuffer.isNull() && myOgreIndexData->indexBuffer->getSizeInBytes()>0 )
		{
			if ( myIndexNum != value.getNum() )
			{
				// size change !
				_resizeIndexBuffer(value.getNum());
			}

			//int32_t* pIdx = static_cast<int32_t*>(
			int16_t* pIdx = static_cast<int16_t*>(
				myOgreIndexData->indexBuffer->lock(0,
					myOgreIndexData->indexBuffer->getSizeInBytes(),
					Ogre::HardwareBuffer::HBL_NORMAL) );

			//memcpy(pIdx,value.getInt32V(),sizeof(int32_t)*myIndexNum);
			{
				int32_t* v = (int32_t*)(value.getInt32V());
				for (uint32_t i=0;i<myIndexNum;i++)
				{
					*pIdx = (int16_t)(*v);
					pIdx++;
					v++;
				}
			}
			myOgreIndexData->indexBuffer->unlock();
		}
	}
	else if ( strcmp(property, "vertexDefinition") == 0 )
	{
		// This is tricky, this field should fire before vertex for now
		_initializeVertexDefinition(value);
	}
	// TODO other fields

	IInstance::getIInstance()->getRenderManager()->unlock();
	return OK;
}

ResultType RenderableMesh::processAssets(RenderManager* r) 
{
	assert(0==myIndexNum);
	assert(0==myVertexNum);
	assert(NULL==myIndex);
	assert(NULL==myVertex);
	Value value;
	if ( OK == myObject->getProperty("index",value) )
	{
		myIndexNum = value.getNum();
		myIndex = value.getInt32V();
		if (myIndex != NULL) {
			IInstance::log(L_DEBUG,M_RENDERMANAGER, "Mesh index = %d %d %d numIndex = %d", myIndex[0], myIndex[1], myIndex[2],myIndexNum );
		}
	}
	if ( OK == myObject->getProperty("vertex",value) )
	{
		myVertexNum = value.getNum();
		myVertex = value.getFloatV();
		if (myVertex != NULL) {
			IInstance::log(L_DEBUG,M_RENDERMANAGER, "Mesh vertex = %f %f %f  color = 0x%x normals = %f %f numVertex=%d", 
				myVertex[0], myVertex[1], myVertex[2],
				*((uint32_t*) &(myVertex[3])), myVertex[4], myVertex[5],
				myVertexNum
				);
		}
	}
	if ( OK == myObject->getProperty("castShadows",value) )
	{
		setCastShadows( value.getBoolean() );
	}

	// this object implements the movableObject interface
	myMovableObject = this;

	_initializeVertexIndexData();
	_setRenderOperation();

	if ( myIndexNum < 3 || myVertexNum < 3 || myOgreVertexData->vertexCount<3 || myFloatsPerVertex<1 )
	{
		// buffers will not be created
		// set everything to zero again
		myIndexNum = myVertexNum = 0;
		return OK;
	}

	_createBuffers();
	_initializeBuffers();

	// this enables vertex colors to be used
	// this material was created by EmmaOgreInstance::initialize	
	//TODO put this back in or something like that 
	//setMaterial( r->getOgreInstance()->getOgreResourceGroupName()+"VertexColor" );

	//TODO Hack
	//setMaterial("EmmaMeshMaterial");

	return OK;
}


void	RenderableMesh::_initializeBuffers()
{
	if (myVertex == NULL) {
		return;
	}

	// copy into the vertex buffer
    float* mLockPtr = static_cast<float*>( 
            myOgreMainBuf->lock(Ogre::HardwareBuffer::HBL_NORMAL) );

	memcpy(mLockPtr,myVertex,sizeof(float)*myVertexNum);

    myOgreMainBuf->unlock();

	_recomputeBoundingBox();

	// copy into the index buffer
    //Ogre::ushort* pIdx = static_cast<Ogre::ushort*>(
    int16_t* pIdx = static_cast<int16_t*>(
        myOgreIndexData->indexBuffer->lock(0,
            myOgreIndexData->indexBuffer->getSizeInBytes(),
            Ogre::HardwareBuffer::HBL_NORMAL) );

	//memcpy(pIdx,myIndex,sizeof(int32_t)*myIndexNum);
	{
		int32_t* v = myIndex;
		for (uint32_t i=0;i<myIndexNum;i++)
		{
			*pIdx = (int16_t)(*v);
			pIdx++;
			v++;
		}
	}

    myOgreIndexData->indexBuffer->unlock();
}

/*		enum OperationType {
			/// A list of points, 1 vertex per point
            OT_POINT_LIST = 1,
			/// A list of lines, 2 vertices per line
            OT_LINE_LIST = 2,
			/// A strip of connected lines, 1 vertex per line plus 1 start vertex
            OT_LINE_STRIP = 3,
			/// A list of triangles, 3 vertices per triangle
            OT_TRIANGLE_LIST = 4,
			/// A strip of triangles, 3 vertices for the first triangle, and 1 per triangle after that 
            OT_TRIANGLE_STRIP = 5,
			/// A fan of triangles, 3 vertices for the first triangle, and 1 per triangle after that
            OT_TRIANGLE_FAN = 6
        };
*/

void RenderableMesh::_setRenderOperation()
{
	// Set the RenderOperation for this Entity
	// default is this
	mRenderOp.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
	mRenderOp.useIndexes = true;

	Value value;
	if ( OK == myObject->getProperty("meshType",value) )
	{
		String meshType = value.getString();
		if ( meshType == "POINT_LIST" ) {
			mRenderOp.operationType = Ogre::RenderOperation::OT_POINT_LIST;
			mRenderOp.useIndexes = false;
		}
		else if ( meshType == "LINE_LIST" ) {
			mRenderOp.operationType = Ogre::RenderOperation::OT_LINE_LIST;
			mRenderOp.useIndexes = false;
		}
		else if ( meshType == "LINE_STRIP" ) {
			mRenderOp.operationType = Ogre::RenderOperation::OT_LINE_STRIP;
		}
		else if ( meshType == "TRIANGLE_STRIP" ) {
			mRenderOp.operationType = Ogre::RenderOperation::OT_TRIANGLE_STRIP;
		}
		else if ( meshType == "TRIANGLE_FAN" ) {
			mRenderOp.operationType = Ogre::RenderOperation::OT_TRIANGLE_FAN;
		}
	}
    

    mRenderOp.vertexData = myOgreVertexData;
	mRenderOp.vertexData->vertexCount = myFloatsPerVertex ? (myVertexNum / myFloatsPerVertex) : 0;
    mRenderOp.vertexData->vertexStart = 0;

    mRenderOp.indexData = myOgreIndexData;
    mRenderOp.indexData->indexCount = myIndexNum;
    mRenderOp.indexData->indexStart = 0;
}
	
void	RenderableMesh::_initializeVertexIndexData()
{
    myOgreVertexData = new Ogre::VertexData();
    myOgreIndexData  = new Ogre::IndexData();

	if ( !myOgreVertexData || !myOgreIndexData )
	{
		return;
	}

	Value value;
	if ( OK == myObject->getProperty("vertexDefinition",value) )
	{
		_initializeVertexDefinition(value);
	}

    myOgreVertexData->vertexStart	= 0;
	myOgreVertexData->vertexCount	= myFloatsPerVertex ? (myVertexNum / myFloatsPerVertex) : 0;

    myOgreIndexData->indexStart = 0;
    myOgreIndexData->indexCount = myIndexNum;
}

void	RenderableMesh::_initializeVertexDefinition(Value valueVertexDefinition)
{
    size_t offset = 0;
    size_t preOffset = 0;
	
	Value urlValue;

	for ( uint32_t i = 0; i < valueVertexDefinition.getNum(); i++ )
	{
		Ogre::VertexElementType vType = Ogre::VET_FLOAT1;
		Ogre::VertexElementSemantic sType = Ogre::VES_DIFFUSE;

		if ( OK == valueVertexDefinition.getProperty(i, urlValue ) )
		{
			String name = urlValue.getString();

			if ( name == "FLOAT" ) {
				vType = Ogre::VET_FLOAT1;
			}
			else if ( name == "VEC2F" ) {
				vType = Ogre::VET_FLOAT2;
			}
			else if ( name == "VEC3F" ) {
				vType = Ogre::VET_FLOAT3;
			}
			else if ( name == "VEC4F" ) {
				vType = Ogre::VET_FLOAT4;
			}
			else if ( name == "COLOR" ) {
				vType = Ogre::VET_COLOUR;
			}
			else
			{
				IInstance::log(L_ERROR,M_RENDERMANAGER, "invalid vertex element type '%s'", name.getString());
			}
			offset += Ogre::VertexElement::getTypeSize(vType);
			i++;
			if ( OK == valueVertexDefinition.getProperty(i, urlValue ) )
			{
				String s = urlValue.getString();

				if ( s == "POSITION" ) {
					sType = Ogre::VES_POSITION;
				}
				else if ( s == "BLEND_WEIGHTS" ) {
					sType = Ogre::VES_BLEND_WEIGHTS;
				}
				else if ( s == "BLEND_INDICES" ) {
					sType = Ogre::VES_BLEND_INDICES;
				}
				else if ( s == "NORMAL" ) {
					sType = Ogre::VES_NORMAL;
				}
				else if ( s == "DIFFUSE" ) {
					sType = Ogre::VES_DIFFUSE;
				}
				else if ( s == "SPECULAR" ) {
					sType = Ogre::VES_SPECULAR;
				}
				else if ( s == "TEXTURE_COORDINATES" ) {
					sType = Ogre::VES_TEXTURE_COORDINATES;
				}
				else if ( s == "BINORMAL" ) {
					sType = Ogre::VES_BINORMAL;
				}
				else if ( s == "TANGENT" ) {
					sType = Ogre::VES_TANGENT;
				}
				else
				{
					IInstance::log(L_ERROR,M_RENDERMANAGER, "invalid vertex element semantics '%s'", s.getString());
				}
				
				myOgreVertexData->vertexDeclaration->addElement(0, preOffset, vType, sType, 0 );

				preOffset = offset;
			}
		}
	}
	if ( valueVertexDefinition.getNum() > 0 )
	{
		myFloatsPerVertex = (uint32_t)myOgreVertexData->vertexDeclaration->getVertexSize(0)/sizeof(float);
		assert(myFloatsPerVertex>0);
	}
}

void	RenderableMesh::_createBuffers()
{
	myOgreMainBuf = 
        Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
            myOgreVertexData->vertexDeclaration->getVertexSize(0),
            myOgreVertexData->vertexCount, 
            Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);

	assert(!myOgreMainBuf.isNull());

    // bind position and diffuses
    myOgreVertexData->vertexBufferBinding->setBinding(0, myOgreMainBuf);

	//There are 2 types of index; 16-bit and 32-bit. They both perform the same way, except that the latter can address larger vertex buffers. If your buffer includes more than 65526 vertices, then you will need to use 32-bit indexes. Note that you should only use 32-bit indexes when you need to, since they incur more overhead than 16-bit vertices, and are not supported on some older hardware.
    myOgreIndexData->indexBuffer = 
		Ogre::HardwareBufferManager::getSingleton().
			//createIndexBuffer(Ogre::HardwareIndexBuffer::IT_32BIT,
			createIndexBuffer(Ogre::HardwareIndexBuffer::IT_16BIT,
				myOgreIndexData->indexCount,
				Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);
	assert(!myOgreIndexData->indexBuffer.isNull());
}

void RenderableMesh::setMaterialName(const String& m)
{
	IInstance::getIInstance()->getRenderManager()->lock();

	// set the right resource group name for this instance or assets won't load
	IInstance::getIInstance()->getRenderManager()->setResourceGroupActive();

	try
	{
		setMaterial( Ogre::String(m) );
		mySetMaterialName = m;
		
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Material \"%s\" not found! : %hs", m.getString(), e.getFullDescription().c_str() );
	}

	IInstance::getIInstance()->getRenderManager()->unlock();
}

String
RenderableMesh::getOverallMaterialName()
{
	return mySetMaterialName;
}


void RenderableMesh::setToResourceGroupMaterialName()
{
	IInstance::getIInstance()->getRenderManager()->lock();
	try {
		setMaterial( Ogre::String(IInstance::getIInstance()->getRenderManager()->getResourceGroupName() + "VertexColor" ));
	}
	catch(Ogre::Exception& e)
	{
		IInstance::log(L_ERROR,M_RENDERMANAGER, "Default vertex color material could not be set! : %hs", e.getFullDescription().c_str());
		IInstance::getIInstance()->getRenderManager()->unlock();
		return;
	}

	mySetMaterialName = IInstance::getIInstance()->getRenderManager()->getResourceGroupName() + "VertexColor";

	IInstance::getIInstance()->getRenderManager()->unlock();
}

void RenderableMesh::_resizeVertexBuffer(uint32_t n)
{
	IInstance::log(L_DEBUG,M_RENDERMANAGER, "Resizing vertex buffer from %d to %d", myVertexNum, n);
	
	//destroy the existing buffer
	if ( myVertexNum > 0 && myOgreMainBuf.getPointer() )
	{
		delete myOgreMainBuf.getPointer();
		myOgreMainBuf.setNull();
	}

	myVertexNum = n;

	// create the new buffer
	myOgreVertexData->vertexCount	= myFloatsPerVertex ? (myVertexNum / myFloatsPerVertex) : 0;
    myOgreVertexData->vertexStart	= 0;

    myOgreMainBuf = 
        Ogre::HardwareBufferManager::getSingleton().createVertexBuffer(
            myOgreVertexData->vertexDeclaration->getVertexSize(0),
            myOgreVertexData->vertexCount, 
            Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);

    // bind position and diffuses
    myOgreVertexData->vertexBufferBinding->setBinding(0, myOgreMainBuf);

	assert(!myOgreMainBuf.isNull());

	_setRenderOperation();
}

void RenderableMesh::_resizeIndexBuffer(uint32_t n)
{
	IInstance::log(L_DEBUG,M_RENDERMANAGER, "Resizing index buffer from %d to %d", myIndexNum, n);

	//destroy the existing buffer
	if ( myOgreIndexData->indexBuffer.getPointer() )
	{
		myOgreIndexData->indexBuffer->unlock();
		myOgreIndexData->indexBuffer.setNull();
	}

	myIndexNum = n;

	// create the new buffer
    myOgreIndexData->indexCount = myIndexNum;
    myOgreIndexData->indexStart = 0;

    myOgreIndexData->indexBuffer = 
		Ogre::HardwareBufferManager::getSingleton().createIndexBuffer(
							//Ogre::HardwareIndexBuffer::IT_32BIT,
							Ogre::HardwareIndexBuffer::IT_16BIT,
							myOgreIndexData->indexCount,
							Ogre::HardwareBuffer::HBU_STATIC_WRITE_ONLY);

	assert(!myOgreIndexData->indexBuffer.isNull());

	_setRenderOperation();
}


void RenderableMesh::_recomputeBoundingBox()
{
	// go through the vertices and set the bounding box for this mesh
	Ogre::Real minx=100000.0f, miny=100000.0f, minz=100000.0f, maxx=-100000.0f, maxy=-100000.0f, maxz=-100000.0f;

	uint32_t iv = 0;

	float* v = static_cast<float*>( myOgreMainBuf->lock(Ogre::HardwareBuffer::HBL_NORMAL) );

	for ( uint32_t i=0; i<myOgreVertexData->vertexCount; i++ )
	{
		if ( v[iv]   < minx ) minx = v[iv];
		if ( v[iv]   > maxx ) maxx = v[iv];
		if ( v[iv+1] < miny ) miny = v[iv+1];
		if ( v[iv+1] > maxy ) maxy = v[iv+1];
		if ( v[iv+2] < minz ) minz = v[iv+2];
		if ( v[iv+2] > maxz ) maxz = v[iv+2];

		iv += myFloatsPerVertex;
	}

	myOgreMainBuf->unlock();

	mBox.setExtents(Ogre::Vector3(minx,miny,minz), Ogre::Vector3(maxx, maxy, maxz) );
	IInstance::log(L_DEBUG,M_RENDERMANAGER, "Mesh min,max %f, %f, %f, %f, %f, %f",minx,miny,minz,maxx, maxy, maxz );
}
