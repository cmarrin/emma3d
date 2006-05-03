CALL "\Program Files\Microsoft Visual Studio .NET 2003\Common7\Tools\vsvars32.bat"

REM Clean emma
devenv.com emma.sln /clean Release 
devenv.com emma.sln /clean Debug

REM Clean emmaInstaller (note: doesn't appear to do anything???)
devenv.com emmaInstaller.sln /clean Release
devenv.com emmaInstaller.sln /clean Debug

REM Delete emmaInstaller output files
del /q /f Setup.Exe Setup.Ini EmmaInstaller.msi InstMsiA.Exe InstMsiW.Exe

REM Delete doxygen output
del /q /s docs\doxygen\CDK\output\*.* docs\doxygen\CDK\EmmaCDK.chm
rd /q /s docs\doxygen\CDK\output
del /q /s docs\doxygen\SDK\output\*.* docs\doxygen\SDK\EmmaSDK.chm
rd /q /s docs\doxygen\SDK\output

REM Delete log files from ReleaseRebuilt.bat
del /q emma_qa.log
del /q build.log
del /q update.log
