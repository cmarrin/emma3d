
Usage examples :

EmmaAutoLoader.exe
	Test all *.ema and *.lua files under 
	"..\\..\\content\\tests"
	"..\\..\\..\\content\\tests"
	"..\\..\\content\\demos"
	"..\\..\\..\\content\\demos"
	directories and its subdirectories

EmmaAutoLoader.exe c:\test
	Test all *.ema and *.lua files under c:\test directory and its subdirectories

EmmaAutoLoader.exe c:\test\directory -vr
	Test all *.ema and *.lua files under c:\test directory and its subdirectories
	and save reference images for testing against later

EmmaAutoLoader.exe c:\test\directory -vt
	Test all *.ema and *.lua files under c:\test directory and its subdirectories
	and compare screenshots with previously saved reference screenshots
