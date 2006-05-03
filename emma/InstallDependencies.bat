Copy ..\dependencies\lib\win32\OgreSDK\bin\Debug\*.dll bin\debug
Copy ..\dependencies\lib\win32\OgreSDK\lib\OgreMain_d.lib lib\debug
Copy ..\dependencies\lib\win32\OgreSDK\lib\OgreMain_d.pdb bin\debug
Copy ..\dependencies\lib\win32\OgreSDK\bin\Release\*.dll bin\release
Copy ..\dependencies\lib\win32\OgreSDK\lib\OgreMain.lib lib\release
Copy ..\dependencies\lib\win32\openssl-0.9.8a\out32dll\*.dll bin\debug
Copy ..\dependencies\lib\win32\openssl-0.9.8a\out32dll\*.dll bin\release
Copy ..\dependencies\bin\win32\scite\*.properties bin\debug
Copy ..\dependencies\bin\win32\scite\*.exe bin\debug
Copy ..\dependencies\bin\win32\scite\*.dll bin\debug
Copy ..\dependencies\bin\win32\scite\*.properties bin\release
Copy ..\dependencies\bin\win32\scite\*.exe bin\release
Copy ..\dependencies\bin\win32\scite\*.dll bin\release
Copy ..\dependencies\bin\win32\SDL_image-1.2.4\*.dll bin\debug
Copy ..\dependencies\bin\win32\SDL_image-1.2.4\*.dll bin\release

Copy ..\dependencies\src\luasocket-2.0\src\ltn12.lua bin\debug
Copy ..\dependencies\src\luasocket-2.0\src\socket.lua bin\debug
Copy ..\dependencies\src\luasocket-2.0\src\mime.lua bin\debug

mkdir bin\debug\socket\
Copy ..\dependencies\src\luasocket-2.0\src\http.lua bin\debug\socket\http.lua
Copy ..\dependencies\src\luasocket-2.0\src\url.lua bin\debug\socket\url.lua
Copy ..\dependencies\src\luasocket-2.0\src\tp.lua bin\debug\socket\tp.lua
Copy ..\dependencies\src\luasocket-2.0\src\ftp.lua bin\debug\socket\ftp.lua
Copy ..\dependencies\src\luasocket-2.0\src\smtp.lua bin\debug\socket\smtp.lua

Copy ..\dependencies\src\luasocket-2.0\src\ltn12.lua bin\release
Copy ..\dependencies\src\luasocket-2.0\src\socket.lua bin\release
Copy ..\dependencies\src\luasocket-2.0\src\mime.lua bin\release

mkdir bin\release\socket\
Copy ..\dependencies\src\luasocket-2.0\src\http.lua bin\release\socket\http.lua
Copy ..\dependencies\src\luasocket-2.0\src\url.lua bin\release\socket\url.lua
Copy ..\dependencies\src\luasocket-2.0\src\tp.lua bin\release\socket\tp.lua
Copy ..\dependencies\src\luasocket-2.0\src\ftp.lua bin\release\socket\ftp.lua
Copy ..\dependencies\src\luasocket-2.0\src\smtp.lua bin\release\socket\smtp.lua

Copy ..\dependencies\src\luasocket-2.0\etc\*.lua bin\debug\socket
Copy ..\dependencies\src\luasocket-2.0\etc\*.lua bin\release\socket
