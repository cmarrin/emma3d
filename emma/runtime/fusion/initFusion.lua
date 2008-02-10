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

--[[
#	Lua initialization script
#
#	This script is converted to a C string and compiled into
#	the Engine. It is then executed when the Engine is
#	constructed to perform Lua initialization
#
]]

-- Create a new prototype object from the passed specification
-- and return it. Calling this returned proto as a function
-- will create an instance of that proto. You can pass a table
-- to this proto, whose properties are used to initialize the
-- newly created object. Parameters are:
--
--	name	The name of the class, used for debugging
--
--	proto	The prototype from which this class is derived
--
--	init	A function that is executed when the prototype
--			is created. The created proto is passed as the
--			self pointer to this function.
--
-- The name and/or proto may be omitted. The defaults are 
-- "__unnamed__" for name and Object for proto. The init 
-- function may also be omitted, in which case no function 
-- is called when the prototype is created.
--
-- Upon construction of an instance of this proto, if the
-- proto has an initialize() function, it will be called as
-- the constructor of the instance. 

function class(_name, _proto, _init)
	local name = "__unnamed__"
	local proto = Object
	local init = nil
	
	if type(_name) == "string" then
		name = _name
		if type(_proto) == "function" then
			init = _proto
		else
			proto = _proto
			init = _init
		end
	elseif type(_name) == "function" then
		init = _name
	else
		proto = _name
		init = _proto
	end
	
	if type(name) ~= "string" then
		log("ERROR", "class ", "name must be a string")
		return nil
	end
	
	if not Object:isPrototypeOf(proto) then
		proto = Object
	end
	
	if init ~= nil and type(init) ~= "function" then
		log("ERROR", "class ", "init must be a function")
		return nil
	end
	
	local obj = proto()
	obj.__name = name
	obj.__isproto = true
	if init ~= nil then
		init(obj)
	end
	
	return obj
end

-- traverse the properties of the passed table and
-- assign their values to properties in the passed
-- object with the same name. If the object does
-- not have a property with that name, generate an
-- error
function initPropsFromTable(self,obj, t)

	if obj == nil then
		return
	end
	
	if type(t) ~= "table" then
		return
	end
	
    for p,v in pairs(t) do
		if type(p) == "string" then
			if obj[p] == nil then
				-- error, property must exist in node to be set
				log("ERROR", "engine", "'",obj.__name,"' does not have a '",p,"' property");
			else
				obj[p] = v;
			end
		end
	end
end

-- register and unregister stream handlers
__streamHandlers = { }
__streamExtMap = { }

function registerStreamHandler(ext, mimetype, obj)
	if mimetype == "" or obj == nil then
		return
	end
		
	if ext ~= "" then
		__streamExtMap[ext] = mimetype
	end
	
	__streamHandlers[mimetype] = obj
end

function getStreamHandler(mimetype, ext)
	if mimetype == "" then
		if ext == "" then
			return nil
		end
		
		mimetype = __streamExtMap[ext]
	end
	
	return __streamHandlers[mimetype]
end

-- add some things from the engine to the global namespace
package.loaded["fusion"] = __engine

Object = __engine.Object
Array = __engine.Array
Math = __engine.Math
Date = __engine.Date
File = __engine.File

Vec2f = __engine.Vec2f
Vec3f = __engine.Vec3f
Vec4f = __engine.Vec4f
Rotation = __engine.Rotation
Color3f = __engine.Color3f
Color4f = __engine.Color4f
Matrix = __engine.Matrix
FloatArray = __engine.FloatArray

print = __engine.print
log = __engine.log
debugBreak = __engine.debugBreak
parseInt = __engine.parseInt
parseFloat = __engine.parseFloat
isNaN = __engine.isNaN
isFinite = __engine.isFinite

NaN = __engine.NaN
Infinity = __engine.Infinity
undefined = __engine.undefined

-- make io a synonym for File
io = File

-- override some os functions with safe ones
os.remove = File.remove
os.rename = File.rename
os.execute = File.execute

-- add setenv to os
os.setenv = File.setenv
