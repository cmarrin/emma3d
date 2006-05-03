echo off
SET FLAVOR=%1
SET STYLE=%2

if "%FLAVOR%"=="" (
	echo "Flavor not specified: using 'Release'"
	SET FLAVOR=Release
)

if "%STYLE%"=="" (
	SET STYLE=build
)

CALL "\Program Files\Microsoft Visual Studio .NET 2003\Common7\Tools\vsvars32.bat"

devenv.com emmaInstaller.sln /%STYLE% %FLAVOR%

goto :End

:Usage
	echo "Usage: %0 {Debug/Release} [build/rebuild]"
	pause

:End
