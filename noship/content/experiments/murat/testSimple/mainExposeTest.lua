#Emma V0.1 utf8 lua

--[[######################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#	This tests changing the expose (prototype) node of an Emma node
#	If working properly, you should be able to create new node type
#	(using addProto) which, by default is derived from Node. Then
#	you can change it to be derived from another Emma object type
#	(Field in this example) using setExpose.
#
#   Author(s) : Chris Marrin
#
########################################################################]]

print();
print();
print();
print("Changing exposed (prototype) Emma object example");
print("This will create two Emma objects types by instantiating Node.");
print("Then it will change the prototype of one using setExpose.");
print("Then it will create and instance of each and show that");
print("they each have different derivations");
print();
print("You should see the following printed to the console:");
print("    A = [ Emma node:A ]");
print("    B = [ Emma node:B ]");
print("    A.prototype = [ Emma node:Node ]");
print("    B.prototype = [ Emma field:Field ]");
print();
print("    does a have an 'addEvent' property? false");
print("    does b have an 'addEvent' property? true");
print();
print("Start test...");
print();

A = Node();
A:setObjectName("A");
B = Node();
B:setObjectName("B");
B.a = SFVec3f();
B.a:addEvent(function(self) end);
B.prototype = Field;
print("    A = "..A);
print("    B = "..B);
print("    A.prototype = "..A.prototype);
print("    B.prototype = "..B.prototype);
print();

a = A();
b = B();

ahasaddEvent = a["addEvent"] ~= nil;
bhasaddEvent = b["addEvent"] ~= nil;
print("    does a have an 'addEvent' property? ",ahasaddEvent);
print("    does b have an 'addEvent' property? ",bhasaddEvent);
