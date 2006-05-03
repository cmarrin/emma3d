echo off

cd docs\doxygen\CDK\

CALL doxygen.bat 

cd ..\SDK

CALL doxygen.bat 

cd ..\..\..
