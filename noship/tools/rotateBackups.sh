#! /bin/bash
# 
# rotateBackups.sh
#
# Script that rotates svn backups (dumps)
#
# All this script does is, in the given dump_dir, copy all files called
# "svndump.*" into a new directory called newBackup, remove any directory
# called "backupB", move newBackup to "backupA", move "backupA" (if it exists)
# to "backupB"
#
# Rick Pasetto
#

E_OPTERROR=65
E_INVALID_DUMP_DIR=-1
E_NO_DUMP_FILES=-2

usage() {
    local prog=`basename $0`
    echo "Usage $prog dump_dir"
    echo "   dump_dir = place where svndump.* files live"
}

if [ "$#" -eq 0 ]; then
    usage
    exit $E_OPTERROR
fi

DUMPDIR=$1
if [ "$DUMPDIR" == "" ] ; then
	echo "ERROR: no dump dir specified"
	usage; exit $E_INVALID_DUMP_DIR
fi

cd $DUMPDIR

#
# check to see if there are any files in this directory of the form svndump.*
# RSP NOTE: There has GOT to be a better way than using 'find'!!!
# 
svndumpfiles=`find . -maxdepth 1 -name svndump.\*`
if [ "$svndumpfiles" == "" ] ; then
	echo "No dump files found!  Exiting..."
	exit $E_NO_DUMP_FILES
fi

echo "Making newBackup and putting dump files in there"
rm -rvf newBackup
mkdir newBackup
mv -v svndump.* newBackup

echo "Removing 'old' backup set"
rm -rvf backupB

echo "Rotating backupA to backupB"
mv -v backupA backupB

echo "Rotating newBackup to backupA"
mv -v newBackup backupA

