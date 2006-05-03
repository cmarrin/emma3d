/*########################################################################
# Copyright (C) 2005		Chris Marrin	
##########################################################################
#
#   Description:
#	This is a test program which shows how an emma file is translated
#	into Javascript. This is the emma file being translated
#
#	<emma>
#		function render(rc) { print("Rendering!!!"); }
#
#		<PROTO name = "VP">
#			<field name="value" type="String">
#				<DO> print("value is '"+this.value+"'") </DO>
#			</field>
#			<n DEF="A" />
#		</PROTO>
#
#		<n name="VP">
#			<f name="value"> Something cool </f>
#		</n>
#	</emma>
#
#   Author(s) : Chris Marrin
#
########################################################################*/

print();
print();
print();
print("Simple declarative prototyping example");
print();
print("This file implements the equivalent of the following Emma");
print("XML file:");
print("    <emma>");
print("        function render(rc) { print(\"Rendering!!!\"); }");
print("");
print("        <PROTO name = \"VP\">");
print("            <field name=\"value\" type=\"String\">");
print("                <DO> print(\"value is '\"+this.value+\"'\") </DO>");
print("            </field>");
print("            <n DEF=\"A\" />");
print("        </PROTO>");
print("");
print("        <n name=\"VP\">");
print("            <f name=\"value\"> Something cool </f>");
print("        </n>");
print("    </emma>");
print();
print("You should see the following printed to the console:");
print();
print("    value is 'Something cool'");
print("    Rendering!!!");
print("    Rendering!!!");
print("    Rendering!!!");
print("    Rendering!!!");
print("    Rendering!!!");
print();
print("Start test...");
print();

// This function is just a wrapper around the actual
// generated code. The translation of the emma file above
// would generate the contents of this function (everything
// between the '//-----' marks) and then execute it to 
// generate the top-level proto. This is actually a Function
// object which can be called using new to construct an instance
// of the top-level proto. 
// <emma>

//-----
// function render(rc) { print(\"Rendering!!!\"); }");
var n=5;
function render(rc) { if (n-- > 0) print("    Rendering!!!"); }

// <PROTO name = "VP">
var VP = EmmaObject.addProto(this);

// <field name="value" type="String">
VP.prototype.value = new SFString();

// <DO> print(\"value is '\"+this.value+\"'\") </DO>");
VP.prototype.value.addEvent("print(\"    value is '\"+value+\"'\")");

VP.prototype.$initialize = function(o) {
	// <n DEF="A" />
	this.A = new Node();
	this.children = [
		this.A
	];
	$initProps(this, o);
}

function $initialize(o) {
	this.children = [
		// <n name="VP">
		new this.VP(
			{
				// <f name="value"> Something cool </f>
				value : "Something cool"
			}
		)
	];
	$initProps(this, o);
}
