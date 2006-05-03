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

#include "EmmaRenderableOgreMaterialInline.h"
#include "EmmaRenderManager.h"
#include "EmmaIInstance.h"
#include "FusionIObject.h"
#include "FusionValue.h"

#include "EmmaOgreApplication.h"
#include "EmmaOgreInstance.h"

using namespace Emma;
using namespace Fusion;

RenderableOgreMaterialInline::RenderableOgreMaterialInline(IObject* i,RenderableType t, IRenderable* p) : 
RenderableOgre(i,t,p)
{
}

RenderableOgreMaterialInline::~RenderableOgreMaterialInline()
{
}

ResultType
RenderableOgreMaterialInline::initialize()
{
	return OK;
}

ResultType RenderableOgreMaterialInline::finalize()
{
	delete this;
	return OK;
}

ResultType RenderableOgreMaterialInline::beginFieldFiring(const char* property, const Value& value)
{
	if ( !strcmp(property,"assetURLs") )
	{
		Value val = value;
		// load the new urls to the material resource manager
		_loadAssetURLs(val);
	}
	else if ( !strcmp(property,"name") )
	{
		myName = value.getString();
	}
	return OK;
}

ResultType RenderableOgreMaterialInline::processAssets(RenderManager* r) 
{
	Value value;
	if ( OK == myObject->getProperty("assetURLs",value) )
	{
		// load this url to the material resource manager
		_loadAssetURLs(value);
	}

	if ( OK == myObject->getProperty("name",value) )
	{
		myName = value.getString();
	}
	return OK;
}

