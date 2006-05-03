REM TODO: This doesn't work yet because it prompts for an ssh password
REM CALL UpdateEmma.bat > update.release.log

CALL InstallDependencies.bat > build.release.log

CALL BuildEmma.bat Release rebuild >> build.release.log

CALL BuildDocs.bat >> build.release.log

CALL BuildInstaller.bat Release rebuild >> build.release.log

CALL testEmma.bat release

CALL emailLogs.bat

CALL testEmmaPlugin.bat