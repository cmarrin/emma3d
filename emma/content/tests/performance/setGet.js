//
// Timing test for accessing a native object
//
// Machine				Status				Time (dbg)	Time (rel)
// -------				------				----------	----------
// 2.8GHz P4			Using JSClass		2.4 sec		
// 2.8GHz P4			Using JSObjectOps	2.1 sec		0.8 sec
//

print("Start test...");
a = new Test();
t = (new Date()).getTime();
for (i=0; i<1000000; ++i) {
	a.thing1 = i;
	b = a.thing1;
}
t = (new Date()).getTime() - t;
print("Test took "+(t/1000)+" seconds");
