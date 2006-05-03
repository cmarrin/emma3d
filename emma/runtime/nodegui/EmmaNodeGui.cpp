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


// cegui lua module
#include <CEGUIImageset.h>
#include <CEGUISystem.h>
#include <CEGUILogger.h>
#include <CEGUISchemeManager.h>
#include <CEGUIWindowManager.h>
#include <CEGUIWindow.h>
#include "OgreCEGUIRenderer.h"
#include "OgreCEGUIResourceProvider.h"

#include "CEGUIScriptModule.h"

#include "luascriptmodule/LuaScriptModule.h"


#include "EmmaNodeGui.h"
#include "EmmaSFString.h"
#include "EmmaValue.h"

using namespace Emma;

extern "C" {
	EMMADIRECT_EXPORT IBase* EmmaRegisterFunction(Emma::IInstance* i)
	{
		return NodeGui::newClassObject();
	}
}

ResultType
NodeGui::initializeClass()
{
	// we don't really need fields, 
	//registerField("string", "SFString");

	// we just need the existence of this node to make cegui available to lua
	// but at this point, the renderer and the emma lua engine may not yet be available

	//NOT YET _makeCEGuiAvailableToLua();

	return OK;
}

ResultType
NodeGui::finalizeClass()
{
	return OK;
}

ResultType
NodeGui::initialize(IArgs* args)
{
	callParentChangedForAllParents();
	return Node::initialize(args);
}

bool
NodeGui::fieldFiring(Field* field, Args& args)
{
	// stack: self,prop,value
	//if (args.isEqual("string", 2)) {
	//}
	return true;
}

ResultType
NodeGui::_makeCEGuiAvailableToLua()
{
	CEGUI::OgreCEGUIRenderer* mGUIRenderer=NULL;

	//CEGUI::YourRendererOfChoice* renderer = new YourRendererOfChoice;
	//mGUIRenderer = new CEGUI::OgreCEGUIRenderer(mWindow, Ogre::RENDER_QUEUE_OVERLAY, false, 3000);

	lua_State* s = NULL; //TODO getEngine()->getState();
	CEGUI::LuaScriptModule* script_module = new CEGUI::LuaScriptModule(s);

	CEGUI::System* mGUISystem = new CEGUI::System( mGUIRenderer, script_module );

	return OK;
}

