--[[
-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
-------------------------------------------------------------------------
]]
--#
--# genthunks.lua
--#
--# usage: lua genthunks.lua > thunks.h
--#
--# This script generates the thunks for EmmaObject.h
--#

function emitsig(f, isstatic, isvoid, p, include_typename)
	if not isvoid then
		if not isstatic then
			f:write(", ")
		end
		if include_typename then 
			f:write("typename RT")
		else
			f:write("RT")
		end
	end
	if p ~= "" then
		if not isstatic or not isvoid then
			f:write(", ")
		end
		f:write(p)
	end
end

function emit(f, isvoid, t, nparams)
	if isvoid and t == "STATIC" and nparams == 0 then
		return
	end
	
	local v = "void"
	local c = "const"
	local s = "static"
	
	if not isvoid then
		v = ""
	end
	
	if t ~= "CONST" then
		c = ""
	end
	if t ~= "STATIC" then
		s = ""
	end
	
	local p1 = ""
	local p2 = ""
	local p3 = ""
	for i = 1, nparams do
		if i > 1 then
			p1 = p1 .. ", "
			p2 = p2 .. ", "
			p3 = p3 .. ", "
		end
		
		p1 = p1 .. "typename P" .. tostring(i)
		p2 = p2 .. "P" .. tostring(i)
		p3 = p3 .. "p" .. tostring(i)
	end

	-- 
	-- emit the registerFunction template
	--
	f:write("protected:\n")
	f:write("\ttemplate<")
	if t ~= "STATIC" then
		f:write("typename Callee")
	end
	emitsig(f, t == "STATIC", isvoid, p1, true)
	f:write(">\n")
	
	f:write("\t\tFUSION_EXPORT void register")
	if t == "STATIC" then
		f:write("Static")
	end
	f:write("Function(const char* name, ")
	if isvoid then
		f:write("void")
	else
		f:write("RT")
	end
	f:write(" (")
	if t ~= "STATIC" then
		f:write("Callee::")
	end
	f:write("*func)(", p2, ")")
	if t == "CONST" then
		f:write(" const")
	end
	f:write(")\n")
	
	f:write("\t{\n")
	f:write("\t\tArgs args(getEngine());\n")
	f:write("\t\t_registerSetup(name, *((BaseFunc*) (void**) &func), args);\n")
	
	f:write("\t\targs.push(&Object::", s, v, c, "thunk<")
	if t ~= "STATIC" then
		f:write("Callee")
	end
	emitsig(f, t == "STATIC", isvoid, p2, false)
	f:write(">, 1);\n")
	
	f:write("\t\t_registerFinish(args);\n")
	f:write("\t}\n")
	f:write("\n")
	
	-- 
	-- emit the thunk
	--	
	f:write("private:\n")
	f:write("\ttemplate<")
	if t ~= "STATIC" then
		f:write("typename Callee")
	end
	emitsig(f, t == "STATIC", isvoid, p1, true)
	f:write(">\n")
	
	f:write("\tstatic int ", s, v, c, "thunk(lua_State* s)\n")
	f:write("\t{\n")
	
	f:write("\t\ttypedef ")
	if isvoid then
		f:write("void")
	else
		f:write("RT")
	end
	f:write(" (")
	if t ~= "STATIC" then
		f:write("Callee::")
	end
	f:write("*F)(", p2, ");\n")
	
	f:write("\t\tunion { F f; void* p; } u;\n")
	f:write("\t\tu.f = NULL;\n")
	f:write("\t\tu.p = _getFuncUpvalue(s);\n")
	f:write("\t\tArgs args(s);\n")
	
	if nparams > 0 then
		f:write("\t\tValue ", p3, ";\n")
		local inc = 1
		if t == "STATIC" then
			inc = 0
		end
		for i=1,nparams do
			f:write("\t\targs.get(", tostring(i+inc), ", p", tostring(i), ");\n")
		end
	end

	if t ~= "STATIC" then
		f:write("\t\tCallee *obj = _getCallee<Callee>(args, 1);\n")
	end
	f:write("\t\targs.clear();\n")
	if t ~= "STATIC" then
		f:write("\t\tif (!_checkObj(obj,args))\n")
		f:write("\t\t\treturn 0;\n")
	end
	
	f:write("\t\t")
	if not isvoid then
		f:write("RT rt = ")
	end
	if t == "STATIC" then
		f:write("(*(u.f))(")
	else
		f:write("(obj->*(u.f))(")
	end
	for i=1,nparams do
		if i > 1 then
			f:write(", ")
		end
		f:write("(P", tostring(i), ") p", tostring(i))
	end
	f:write(");\n")
		
	if isvoid then
 		f:write("\t\treturn 0;\n")
 	else
		f:write("\t\targs.push(rt);\n")
 		f:write("\t\treturn 1;\n")
 	end
	f:write("\t}\n")
	f:write("\n")
end

local f = io.stdout

for i = 0, 8 do
	emit(f, true, "MEMBER", i)
	emit(f, true, "CONST", i)
	emit(f, true, "STATIC", i)
	emit(f, false, "MEMBER", i)
	emit(f, false, "CONST", i)
	emit(f, false, "STATIC", i)
end


