echo off
SET FLAVOR=%1
SET TIME=%2

if "%FLAVOR%"=="" (
	echo "Flavor not specified: using default flavor 'release'"
	set FLAVOR=release
)

bin\%FLAVOR%\EmmaAutoLoader.exe content\tests %TIME%
bin\%FLAVOR%\EmmaAutoLoader.exe content\demos -m -a %TIME%
