//
// Timing test for accessing a native object
//
// Machine				Status				Time (rel)
// -------				------				----------
// 2.8GHz P4			Initial				8.22 sec
// 1.7GHz P4			Initial				
// 2.8GHz P4			local func store	7.49 sec
// 2.8GHz P4			use JSScript		4.64 sec
//

function test() {
	print("Start test...");
	var v1 = new Node();
	v1.a = new SFVec3f(1,2,3);
	v1.b = new SFVec3f(4,5,6);
	v1.a.__event__ = "v1.b = v1.a";
	var c = new SFVec3f(10,11,12);
	var d = [7,8,9];
	var t = (new Date()).getTime();
	for (var i=0; i<1000000; ++i) {
		v1.a = d;
		v1.a = c;
	}
	t = (new Date()).getTime() - t;
	print("Test took "+(t/1000)+" seconds (v1.b="+v1.b+")");
}

test();