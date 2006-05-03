REM TODO: This doesn't work yet because it prompts for an ssh password
REM CALL UpdateEmma.bat > update.debug.log

CALL InstallDependencies.bat > build.debug.log

CALL BuildEmma.bat Debug rebuild >> build.debug.log

CALL BuildDocs.bat >> build.debug.log

CALL BuildInstaller.bat Debug rebuild >> build.debug.log

CALL testEmma.bat debug

CALL testEmmaPlugin.bat

REM type update.debug.log build.debug.log emma_qa.log > all.log

REM sh email -s all.log -r smtp.corp.manyone.net -f rick.pasetto@corp.manyone.net -n "Rick Pasetto" < all.log

REM pause
