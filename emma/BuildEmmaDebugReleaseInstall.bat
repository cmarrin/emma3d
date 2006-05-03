CALL InstallDependencies.bat

CALL BuildEmma.bat Debug build

CALL BuildEmma.bat Release build

CALL BuildInstaller.bat Release
