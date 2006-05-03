REM EMMAEMAIL should be something like bob@bob.com, your email
IF "%EMMAEMAIL%"=="" GOTO DONE

REM EMMASMTP_SERVER should be the name of your email server to be used for sending this email
IF "%EMMASMTP_SERVER%"=="" GOTO DONE

IF NOT EXIST c:\cygwin\bin\email.exe GOTO DONE

type emma_qa.log > releaserebuild.log

type build.release.log >> releaserebuild.log

c:\cygwin\bin\email.exe -s "ReleaseRebuildTest results" -r %EMMASMTP_SERVER% -f %EMMAEMAIL% -n %EMMAEMAIL% emma3d-internal@lists.sourceforge.net < releaserebuild.log


:DONE
@echo done!