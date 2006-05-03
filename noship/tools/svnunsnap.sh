#! /bin/bash
# 
# svnunsnap.sh
#
# Script that restores a previously-created "snap" file
#
# Rick Pasetto
#

E_OPTERROR=65
E_FAIL=-1

usage() {
    local prog=`basename $0`
    echo "Usage $prog [-v] [-r svn_root_dir] svn_snap_file"
    echo "   svn_root_dir = root SVN dir to snap (default is '.')"
    echo "   svn_snap_file = .tgz snapfile to restore from."
    echo "                    Note: there must be a .log file next to it!!"
    echo "   -v = verbose output"
}

# Check to make sure svn exists
if ! ( type svn > /dev/null 2>&1 ) ; then
	echo "ERROR:  Could not find svn!  Do you have it installed??"
    usage
    exit $E_OPTERROR
fi

if [ "$#" -lt 1 ]; then
    usage
    exit $E_OPTERROR
fi

while getopts ":vr:" Option
do
  case $Option in
    v     ) VERBOSE=-v;;
    r     ) SVN_ROOT_DIR=$OPTARG;;
    *     ) usage; exit $E_OPTERR;;
  esac
done
shift $(($OPTIND - 1))

SVN_SNAP_FILE=$1

if [ "$SVN_ROOT_DIR" == "" ] ; then
	SVN_ROOT_DIR=.
fi

if ! [ -e $SVN_SNAP_FILE ] ; then
	# Be nice and try appending .tgz before bailing
	# first, strip any possible extension:
	SVN_SNAP_FILE=${SVN_SNAP_FILE%.*}.tgz
fi

if ! [ -e $SVN_SNAP_FILE ] ; then
	echo "!!! Error: could not find snap file $SVN_SNAP_FILE"
	usage
    exit $E_FAIL
fi

# Grab the revision from the filename.
# XXX There has _got_ to be a better way to do this!
x=`basename $SVN_SNAP_FILE`
xx=${x#svnsnap.}
REV=${xx%%.*}

SVN_LOG_FILE=${SVN_SNAP_FILE%.*}.log

if [ "$VERBOSE" == "-v" ] ; then
    echo "SVN_ROOT_DIR=$SVN_ROOT_DIR"
    echo "SVN_SNAP_FILE=$SVN_SNAP_FILE"
    echo "SVN_LOG_FILE=$SVN_LOG_FILE"
    #echo "x=$x"
    #echo "xx=$xx"
    echo "REV=$REV"
fi

if ! [ -e $SVN_LOG_FILE ] ; then
    echo "ERROR: could not find log file $SVN_LOG_FILE"
    echo "Aborting"
    exit $E_FAIL
fi

DATE=`date +'%Y%m%d.%H%M%S'`

echo
echo "About to restore $SVN_SNAP_FILE to $SVN_ROOT_DIR"
echo "Snap file was made at revision $REV"
echo 

TMPFILE=.svnunsnap.tmp.$DATE
svn stat $SVN_ROOT_DIR | grep -v '^?' > $TMPFILE
N_OPENFILES=`cat $TMPFILE | wc -l`

if [ "$N_OPENFILES" != "0" ] ; then

    echo "Files you have open:"
    cat $TMPFILE
    echo 
    echo "WARNING: You have files open.  To restore this file,"
    echo "I need to sync to $REV.  Doing this while you have"
    echo "files open might cause problems."
    echo
	echo "Do you want to revert? [Y/n]"
	
	read -e REVERT_OK

	if [ "$REVERT_OK" == "Y" ] ; then
		svn revert -R $SVN_ROOT_DIR
	fi
fi

echo "About to sync to revision $REV.  Are you sure? [Y/n]"

read -e OK

if [ "$OK" == "Y" ] ; then 

    echo "Doing an svn update..."
    echo
    svn update -r $REV $SVN_ROOT_DIR

    if [ "$?" != "0" ] ; then 
	echo "ERROR: svn update failed.  Did you:"
	echo "    - install openssh in cygwin?"
	echo "    - put the right username in the registry for the svn tunnel?"
	echo "    - enter the right password when prompted?"
	exit $E_FAIL
    fi

    echo "Unpacking snap file..."
    echo
    tar -v -C $SVN_ROOT_DIR -x -z -f $SVN_SNAP_FILE

	echo 
    echo "Adding 'new' files..."
    grep '^A' $SVN_LOG_FILE | gawk -F'      ' '{print $2}' > $TMPFILE

    if [ "$VERBOSE" == "-v" ] ; then
		echo "+++++++++++++++++++"
		cat $TMPFILE
		echo "+++++++++++++++++++"
    fi

	N_ADDFILES=`cat $TMPFILE | wc -l`
	if [ "$N_ADDFILES" != "0" ] ; then
		pushd $SVN_ROOT_DIR >& /dev/null
		svn add --targets $TMPFILE 
		popd >& /dev/null
	else
		echo "No files to add..."
	fi

	echo 
	echo "Removing 'deleted' files..."
	grep '^D' $SVN_LOG_FILE | gawk -F'      ' '{print $2}' > $TMPFILE

    if [ "$VERBOSE" == "-v" ] ; then
		echo "-------------------"
		cat $TMPFILE
		echo "-------------------"
    fi

	N_DELFILES=`cat $TMPFILE | wc -l`
	if [ "$N_DELFILES" != "0" ] ; then
		pushd $SVN_ROOT_DIR >& /dev/null
		svn del --targets $TMPFILE 
		popd >& /dev/null
	else
		echo "No files to delete..."
	fi


	echo 
    echo "Unsnap successful!";

else

    echo "Unsnap aborted by user!!";
fi

if [ "$VERBOSE" == "-v" ] ; then
	echo "Removing $TMPFILE"
fi
rm -f $TMPFILE
