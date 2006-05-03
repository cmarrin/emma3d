#! /bin/bash
#
# Back up emma source repository
#

PATH=/bin:/usr/bin:/sbin:/usr/sbin:/usr/local/bin

if [ "$1" == "-i" ] ; then
	incremental="-i";
	echo "Performing incremental backup..." | tee backup.log
else
	echo "Rotating backups and performing full backup..." | tee backup.log
	./rotateBackups.sh /home/svn/archive | tee -a backup.log
fi

echo "PATH = $PATH"

./svndump.sh $incremental -l rick -d /home/svn/archive/ /home/svn/emma | tee -a backup.log

echo "FTPing to M1" | tee -a backup.log
ftp -i -v ftp.manyone.net < emmabackup.ftp | tee -a backup.log

mail -s "Backup on marrin.com" rick.pasetto@corp.manyone.net < backup.log

