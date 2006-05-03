//
// Timing test for garbage collection
//
// Machine				Status				Time (rel)
// -------				------				----------
// 2.8GHz P4			
// 1.7GHz P4			
//

function test() {
	print("Start test...");

	// create a large array
	var a = new Array();
	a.length = 2;
	for (var i = 0; i < 2; ++i)
		a[i] = new Object();

	// do multiple GC passes
	var tot = 0;
	var max = 0;
	var min = 1000000;
	var count = 10;
	var innerCount = 100;

	// do a couple of throwaways
	gc();
	gc();

	for (var i = 0; i < count; ++i) {
		var t = (new Date()).getTime();
		for (var j = 0; j < innerCount; ++j)
			gc();
		t = ((new Date()).getTime() - t) / innerCount;
		tot += t;
		if (t > max)
			max = t;
		if (t < min)
			min = t;
	}

	tot /= count;
	print("Test complete: avg="+tot+"ms, min="+min+"ms, max="+max+"ms");
}

test();