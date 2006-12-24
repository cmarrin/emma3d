/*
 *  bundle.c
 *  fusion
 *
 *  Created by Chris Marrin on 12/14/06.
 *  Copyright 2006 __MyCompanyName__. All rights reserved.
 *
 */
 
extern "C" {
	#include "lua.h"
	#include "lualib.h"
	#include "lauxlib.h"
}

#include "FusionEngine.h"

// Global Lua functions
static int _gcFusion(lua_State* L)
{
	// stack: table
	lua_getfield(L, -1, "__fusion");
	Fusion::Engine** engine = static_cast<Fusion::Engine**>(lua_touserdata(L, -1));
	if (engine != NULL) {
		(*engine)->unref();
	}
	lua_pop(L, 2);
	return 0;
}

static const luaL_reg fusionlib[] = {
	{"__gc", _gcFusion },
	{NULL, NULL}
};

extern "C" {
	// Exported function
	FUSION_EXPORT int luaopen_fusion (lua_State *L) {
		Fusion::Args args(L);
		Fusion::Engine* engine = Fusion::Engine::createEngine(L);
		args.push(engine);
		return 1;
	}
}

