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
		// register functions
		luaL_register(L, "fusion", fusionlib);

		// TOS now has new table
		lua_pushvalue(L, -1);
		lua_setfield(L, -2, "__index");
		lua_pushvalue(L, -1);

		// we need a userdata to hold a pointer to the engine
		// so we can put an __gc metamethod on it to delete
		// the engine when we are done.
		Fusion::Engine* engine = new Fusion::Engine(L);
		engine->ref();
		void* ud = lua_newuserdata(L, sizeof(Fusion::Engine*));
		*((Fusion::Engine**) ud) = engine;

		// make the fusion table the metatable, because it has a __gc metamethod
		lua_pushvalue(L, -2);
		lua_setmetatable(L, -2);

		// and put a pointer to the ud in the table
		lua_setfield(L, -2, "__fusion");
		return 1;
	}
}

