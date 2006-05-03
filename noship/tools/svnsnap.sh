#! /bin/bash
# 
# svnsnap.sh
#
# Script that gathers up modified and added files in Subversion and
# creates a tar.gz file.
#
# Rick Pasetto
#

E_OPTERROR=65

usage() {
    local prog=`basename $0`
    echo "Usage $prog [-v] [-s snap_dir] [-l label] svn_root_dir "
    echo "   svn_root_dir = root SVN dir to snap"
    echo "   -v = verbose output"
    echo "   -s = directory to put snap and log file (default: svn_root_dir/snaps)"
    echo "   -l = label to add to snap file"
 }

# Check to make sure svn exists
if ! ( type svn > /dev/null 2>&1 ) ; then
	echo "ERROR:  Could not find svn!  Do you have it installed??"
    usage
    exit $E_OPTERROR
fi

if [ "$#" -eq 0 ]; then
    usage
    exit $E_OPTERROR
fi

while getopts ":vl:s:" Option
do
  case $Option in
    v     ) VERBOSE=-v;;
    s     ) SNAPDIR=$OPTARG;;
    l     ) LABEL=-$OPTARG;;
    *     ) usage; exit $E_OPTERR;;
  esac
done
shift $(($OPTIND - 1))

SVN_ROOT_DIR=$1
if [ "$SNAPDIR" == "" ] ; then
    SNAPDIR=$SVN_ROOT_DIR/snaps
fi

if [ "$VERBOSE" == "-v" ] ; then
    echo "SVN_ROOT_DIR=$SVN_ROOT_DIR"
    echo "SNAPDIR=$SNAPDIR"
    echo "LABEL=$LABEL"
fi

cd $SVN_ROOT_DIR

DATE=`date +'%Y%m%d.%H%M%S'`
TMPDIR=/tmp
mkdir -p $SNAPDIR
REV=`svn info | tee $LOGFILE | grep 'Revision' | gawk '{print $2}'`

LABEL=$REV.${DATE}$LABEL
TMPFILE=/tmp/svnsnap.tmp.$LABEL
SNAPFILE=$SNAPDIR/svnsnap.$LABEL.tgz
LOGFILE=$SNAPDIR/svnsnap.$LABEL.log

echo "Snapping $PWD to $SNAPFILE"
echo Revision: $REV

svn stat | grep -v '?' | tee -a $LOGFILE | grep -v '^D' | gawk -F'      ' '{print $2}' | sed -e 's|\\|/|g' > $TMPFILE

tar $VERBOSE -c -z -f $SNAPFILE --no-recursion --files-from=$TMPFILE

rm $TMPFILE

