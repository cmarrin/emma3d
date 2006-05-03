#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#   Node to be loaded by LoadJSNodeTest
#
#   Author(s) : Chris Marrin
#
########################################################################]]

local _proto = Node();
function _proto:preInitialize() print("    LoadNode.lua loaded (before firing intial events)!!!"); end
function _proto:initialize() print("    In LoadNode.lua after firing initial events"); end
_proto.value = SFString("initial message");
_proto.value:addEvent(function(self) print("    LoadNode.value fired, value='"..self.value.."'"); end);
return _proto