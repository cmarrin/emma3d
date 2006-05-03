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

#include "EmmaAggRenderManager.h"
#include "EmmaIRenderable2D.h"
#include "EmmaRenderable2DText.h"

extern "C" {

	EMMADIRECT_EXPORT Fusion::IObject* EmmaRegisterFunction(Emma::IInstance* i)
	{
		assert(NULL!=i);

		// Create a new instance of the rendermanager
		// and have it register itself with the instance
		Fusion::IObject* r = new Emma::AggRenderManager();
		r->initialize();
		return r;
	}

}

using namespace Emma;
using namespace Fusion;

ResultType
AggRenderManager::initializeClass()
{
	return OK;
}

ResultType
AggRenderManager::finalizeClass()
{
	return OK;
}

AggRenderManager::AggRenderManager()
{
}

AggRenderManager::~AggRenderManager()
{
}

ResultType
AggRenderManager::initialize()
{
	// RenderManager will register itself with the Instance for this thread
	assert(IInstance::getIInstance());

	//Tell this instance we are the render manager
	IInstance::getIInstance()->setRenderManager2D(this);

	return OK;
}

ResultType AggRenderManager::finalize()
{
	//Tell this instance we are going away
	IInstance::getIInstance()->setRenderManager2D(NULL);

	return OK;
}

IRenderable2D*
AggRenderManager::createRenderable(IInstance* i, IObject* obj, RenderableType t, IRenderable* parentRenderableOrRenderableGroup)
{
	//lock();

	assert( i == IInstance::getIInstance() );

	IInstance::log(L_DEBUG,M_RENDER2D, "RenderManager2D::createRenderable");

	Renderable2DText* temp = NULL;

	assert(NULL!=i);
	assert(NULL!=obj);

	switch ( t ) {
		case EMMA_TEXT2D_ASSET :
			{
				temp = new Renderable2DText(obj, t, parentRenderableOrRenderableGroup);
			}
			break;
		case EMMA_SVGINLINE_ASSET :
			{
				//temp = new Renderable2DText(obj, t, parentRenderableOrRenderableGroup);
			}
			break;
		default: 
			assert(false); 
			break;
	}

	if ( temp )
	{
		// this will load ogre assets for ogre renderables
		temp->processAssets(this);
	}

	//unlock();

	return temp;
}
