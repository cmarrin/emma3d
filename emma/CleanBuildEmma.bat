CALL InstallDependencies.bat > cleanbuild.log

CALL BuildEmma.bat Debug clean >> cleanbuild.log

CALL BuildEmma.bat Release clean >> cleanbuild.log

CALL BuildEmma.bat Debug build >> cleanbuild.log

CALL BuildEmma.bat Release build >> cleanbuild.log

pause
