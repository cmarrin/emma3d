--[[########################################################################
#
#   Description:
#   Test of class() function
#
#   Author(s) : Chris Marrin
#
##########################################################################]]

require "luafusion"

print();
print();
print();
print("Test of class() function");
print();
print("You should see the following printed to the console:");
print("    ");
print();

Person = class(Object, function()
	function initialize(self, name, address, age)
		self.name = checkstring(name)
		self.address = checkstring(address)
		self.age = checknumber(age)
	end
	
	function show(self, indent)
		print(indent, "name=", self.name)
		print(indent, "address=", self.address)
		if age < 0 then
			print(indent, "age=unknown")
		else
			print(indent, "age=", self.age)
		end
	end
		
	name = "unknown"
	address = "unknown"
	age = -1
end

Employee = class(Person, function()
	function initialize(self, name, address, age, empid)
		self.prototype.initialize(self, name, address, age)
		self.empid = checknumber(empid)
	end
	
	function show(self, indent)
		self.prototype.show(self, indent)
		if empid < 0 then
			print(indent, "empid=unknown")
		else
			print(indent, "empid=", self.empid)
		end
	end
	
	empid = -1
end

employees = Array {
	Employee("Joe Smith", "52 Oak St.", 25, 14227)
	Employee("Susan Smith", "52 Oak St.", 24, )
	Employee("Frank Johnson", , 38, )
	Employee("Jane Doe", "1270 Wilson Ct.", 46, 25332)
}

for i = 0,employees.length do
	employees[i]:show("")
end


		
	
	
	
