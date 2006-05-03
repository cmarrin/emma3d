rem 
rem Process args.
rem

SET BUILDFLAVOR1=Release
@IF "%1%"=="both" (
	SET BUILDFLAVOR2=Debug
) ELSE (
	@IF "%1%"=="debug" (
		SET BUILDFLAVOR1=Debug
	)
)
@IF "%2%"=="build" (
	SET BUILDTYPE=build
) ELSE (
	SET BUILDTYPE=rebuild
)

@echo BUILDTYPE=%BUILDTYPE%
@echo BUILDFLAVOR1=%BUILDFLAVOR1%
@echo BUILDFLAVOR2=%BUILDFLAVOR2%

del /q UpdateRebuildTest.log

@echo BUILDTYPE=%BUILDTYPE% >> UpdateRebuildTest.log
@echo BUILDFLAVOR1=%BUILDFLAVOR1% >> UpdateRebuildTest.log
@echo BUILDFLAVOR2=%BUILDFLAVOR2% >> UpdateRebuildTest.log


@echo "************** UPDATING *************" >> UpdateRebuildTest.log
@echo "" >> UpdateRebuildTest.log

CALL UpdateEmma.bat >> UpdateRebuildTest.log

@IF "%BUILDTYPE%"=="rebuild" (
	@echo "" >> UpdateRebuildTest.log
	@echo "************** InstallDependencies *************" >> UpdateRebuildTest.log
	@echo "" >> UpdateRebuildTest.log

	CALL InstallDependencies.bat >> UpdateRebuildTest.log
)

@echo "" >> UpdateRebuildTest.log
@echo "************** Building %BUILDFLAVOR1% (%BUILDTYPE%) *************" >> UpdateRebuildTest.log
@echo "" >> UpdateRebuildTest.log

CALL BuildEmma.bat %BUILDFLAVOR1% %BUILDTYPE% >> UpdateRebuildTest.log

@IF "%BUILDFLAVOR2%" NEQ "" (
	@echo "" >> UpdateRebuildTest.log
	@echo "************** Building %BUILDFLAVOR2% (%BUILDTYPE%) *************" >> UpdateRebuildTest.log
	@echo "" >> UpdateRebuildTest.log

	CALL BuildEmma.bat %BUILDFLAVOR2% %BUILDTYPE% >> UpdateRebuildTest.log
)

@echo "" >> UpdateRebuildTest.log
@echo "************** Building Docs *************" >> UpdateRebuildTest.log
@echo "" >> UpdateRebuildTest.log

CALL BuildDocs.bat >> UpdateRebuildTest.log

@echo "" >> UpdateRebuildTest.log
@echo "************** Building %BUILDFLAVOR1% Installer *************" >> UpdateRebuildTest.log
@echo "" >> UpdateRebuildTest.log

CALL BuildInstaller.bat %BUILDFLAVOR1% %BUILDTYPE% >> UpdateRebuildTest.log

@IF "%BUILDFLAVOR2%" NEQ "" (
	@echo "" >> UpdateRebuildTest.log
	@echo "************** Building %BUILDFLAVOR2% Installer *************" >> UpdateRebuildTest.log
	@echo "" >> UpdateRebuildTest.log

	CALL BuildInstaller.bat %BUILDFLAVOR2% %BUILDTYPE% >> UpdateRebuildTest.log
)

rem
rem If environment variable "BUILDMASTER_DIR" is set, call DistributeEmma.bat
rem

IF "%BUILDMASTER_DIR%"=="" GOTO SKIP_DISTRO

@echo "************** Distributing %BUILDFLAVOR1% Emma *************" >> UpdateRebuildTest.log

c:\cygwin\bin\bash.exe DistributeEmma.sh %BUILDFLAVOR1% >> UpdateRebuildTest.log
@IF "%BUILDFLAVOR2%" NEQ "" (
	@echo "************** Distributing %BUILDFLAVOR2% Emma *************" >> UpdateRebuildTest.log
	c:\cygwin\bin\bash.exe DistributeEmma.sh %BUILDFLAVOR2% >> UpdateRebuildTest.log
)

:SKIP_DISTRO

:RUN_TESTS

IF "%3%"=="notest" GOTO SKIP_TEST

@echo "" >> UpdateRebuildTest.log
@echo "************** Running tests *************" >> UpdateRebuildTest.log
@echo "" >> UpdateRebuildTest.log

rem Not piping the output of testEmma.bat to the log...it just bloats the log
CALL testEmma.bat
type emma_qa.log >> UpdateRebuildTest.log

:SKIP_TEST

:EMAIL_RESULTS

rem
rem If EMAIL and SMTP_SERVER are both set, use 'email' from cygwin to send out the results
rem

IF "%EMAIL%"=="" GOTO DONE

IF "%SMTP_SERVER%"=="" GOTO DONE

IF NOT EXIST c:\cygwin\bin\email.exe GOTO DONE

c:\cygwin\bin\email.exe -s "UpdateRebuildTest results" -r %SMTP_SERVER% -f %EMAIL% -n %EMAIL% %EMAIL% < UpdateRebuildTest.log

:DONE

@echo UpdateRebuildTest DONE!!
