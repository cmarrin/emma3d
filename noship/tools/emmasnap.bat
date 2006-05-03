@echo off
c:
cd c:\cygwin\bin

bash -l -i -c "c:/svn/emma/mainline/noship/tools/svnsnap.sh -v -s //fs1/rsp/svn_snaps -l %COMPUTERNAME% /cygdrive/c/svn/emma/mainline"

echo ---------------------------------------

pause
