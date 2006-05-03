//
// Timing test for accessing a native object
//
// Machine				Status				Time (rel)
// -------				------				----------
// 2.8GHz P4			Initial				3.58 sec
// 1.7GHz P4			Initial				5.64 sec
//

function test() {
	print("Start test...");
	var v1 = new Node();
	v1.a = new SFVec3f(1,2,3);
	v1.b = new SFVec3f(4,5,6);
	var c = new SFVec3f(10,11,12);
	var d = [7,8,9];
	var t = (new Date()).getTime();
	for (var i=0; i<1000000; ++i) {
		v1.a = d;
		v1.b = c;
		var ax = v1.a.x;
		var ay = v1.a.y;
		var az = v1.a.z;
	}
	t = (new Date()).getTime() - t;
	print("Test took "+(t/1000)+" seconds");
}

test();