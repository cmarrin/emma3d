//
// Timing test for accessing a native object
//
// Machine				Status				Time (rel)
// -------				------				----------
// 2.8GHz P4			Using JSClass		2.17 sec
// 1.7GHz P4			Using JSClass		4.01 sec
// 1.7GHz P4			Using ObjectOps		3.95 sec
// 1.7GHz P4			EcValue optimiz.	3.45 sec
// 2.8GHz P4			SFVec3f optimiz.	2.23 sec
// 1.7GHz P4			SFVec3f optimiz.	4.26 sec
//
// This test took around 6.2 seconds in Blendo!

function test() {
	print("Start test...");
	var a = new SFVec3f();
	var t = (new Date()).getTime();
	for (var i=0; i<1000000; ++i) {
		a.x = i; a.y = i+1; a.z = i+2;
		var ax = a.x;
		var ay = a.y;
		var az = a.z;
	}
	t = (new Date()).getTime() - t;
	print("Test took "+(t/1000)+" seconds");
}

test();