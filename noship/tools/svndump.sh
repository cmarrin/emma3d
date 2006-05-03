#! /bin/bash
# 
# svndump.sh
#
# Script that dumps an entire svn tree (using svnadmin)
#
# Rick Pasetto
#

E_OPTERROR=65
E_NO_SVN_ERROR=-1
E_INVALID_DUMP_DIR=-2
E_NO_REV_FILE=-3
E_REVISION=-4

usage() {
    local prog=`basename $0`
    echo "Usage $prog [-v] [-i] [-l label] [-r last_rev] -d dump_dir svn_root_dir "
    echo "   svn_root_dir = root SVN dir to dump"
    echo "   -v = verbose output"
    echo "   -i = incremental"
    echo "   -l = label to add to dump file"
    echo "   -d = directory to put dump and log file"
    echo "   -r = force last revision to dump (instead of HEAD)"
}

# Check to make sure svnadmin exists
if ! ( type svnadmin > /dev/null 2>&1 ) ; then
    echo "ERROR:  Could not find svnadmin!  Do you have it installed??"
    usage
    exit $E_NO_SVN_ERROR
fi

if [ "$#" -eq 0 ]; then
    usage
    exit $E_OPTERROR
fi

while getopts ":vil:d:r:" Option
do
  case $Option in
    v     ) VERBOSE=-v;;
    i     ) INCREMENTAL=--incremental;;
    d     ) DUMPDIR=$OPTARG;;
    l     ) LABEL=-$OPTARG;;
    r     ) LASTREV=$OPTARG;;
    *     ) usage; exit $E_OPTERR;;
  esac
done
shift $(($OPTIND - 1))

SVN_ROOT_DIR=$1
if [ "$DUMPDIR" == "" ] ; then
	echo "ERROR: no dump dir specified"
	usage; exit $E_INVALID_DUMP_DIR
fi

DATE=`date +'%a-%Y%m%d.%H%m%S'`
TMPDIR=/tmp
mkdir -p $DUMPDIR
if [ "$LASTREV" == "" ] ; then
#	LASTREV=`svn info file:///$SVN_ROOT_DIR | grep 'Revision' | gawk '{print $2}'`
	LASTREV=`svnlook youngest $SVN_ROOT_DIR`
fi

LABEL=${DATE}$LABEL
REVFILE=$DUMPDIR/svndump.last_backup_rev

if ! [ "$INCREMENTAL" == "--incremental" ] ; then
	FIRSTREV=1
	LABEL=full.${LABEL}
	INCREMENTAL_OR_FULL_STRING="full "
else
	if [ -e $REVFILE ] ; then
		FIRSTREV=`cat $REVFILE`
	else 
		echo "ERROR: can't do incremental backup: can't find rev file $REVFILE"
		usage;
		exit $E_NO_REV_FILE
	fi
	LABEL=incr.${LABEL}
	INCREMENTAL_OR_FULL_STRING="incremental "
fi

TMPFILE=/tmp/svndump.tmp.$LABEL
DUMPFILE=$DUMPDIR/svndump.$LABEL
LOGFILE=$DUMPDIR/svndump.$LABEL.log

if [ "$VERBOSE" == "-v" ] ; then
    echo "SVN_ROOT_DIR=$SVN_ROOT_DIR"
    echo "DUMPDIR=$DUMPDIR"
    echo "LABEL=$LABEL"
	echo "TMPFILE=$TMPFILE"
	echo "DUMPFILE=$DUMPFILE"
	echo "LOGFILE=$LOGFILE"
	echo "FIRSTREV=$FIRSTREV"
	echo "LASTREV=$LASTREV"
fi

if [ "$FIRSTREV" -ge "$LASTREV" ] ; then
	echo "WARNING: First revision ($FIRSTREV) >= last revision ($LASTREV): not doing incremental backup." | tee -a $LOGFILE
	exit $E_REVISION
fi

echo "Performing ${INCREMENTAL_OR_FULL_STRING}dump of $SVN_ROOT_DIR to $DUMPFILE from $FIRSTREV to $LASTREV" | tee -a $LOGFILE

# svn info file:///$SVN_ROOT_DIR >> $LOGFILE

if [ "$VERBOSE" == "-v" ] ; then
	echo "svnadmin dump $INCREMENTAL $SVN_ROOT_DIR -r$FIRSTREV:$LASTREV 2>&1 > $DUMPFILE | tee -a $LOGFILE"
fi

svnadmin dump $INCREMENTAL $SVN_ROOT_DIR -r $FIRSTREV:$LASTREV 2>&1 > $DUMPFILE | tee -a $LOGFILE


echo "Compressing dumpfile..." | tee -a $LOGFILE

gzip --verbose -6 $DUMPFILE | tee -a $LOGFILE


# Record the last rev archived
echo $LASTREV > $REVFILE
