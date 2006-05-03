#! /bin/bash

#
# Copy EmmaInstaller.msi to $BUILDMASTER_DIR/YEAR/MONTH/DAY/HOUR/emma/EmmaInstaller-REVISION.msi
# Also copy UpdateRebuildTest.log to the same directory
# Also create tarball of 'contents/tests', 'contents/demos', and 'contents/applications' and put
# it into this same directory as emmaContent-REVISION.tgz
#
# XXX WARNING!  This script uses the CURRENT REVISION from svn info, not the one built into
# the installer!
#

if [ "$BUILDMASTER_DIR" == "" ] ; then
	exit -1;
fi 

# Quick and dirty "Unixification" of $BUILDMASTER_DIR
# Switch "\" to "/":
B=${BUILDMASTER_DIR//\\//}
# Don't quote spaces, but this is what would do it:
# B=${B// /\\ }
# Change drive letter "X:" to "/cygdrive/X/"
DRIVE=${B%:*}
B=${B/$DRIVE://cygdrive/$DRIVE}

if [ "$1" == "Debug" ] ; then
	DEBUG="Debug";
fi

INSTALLER=EmmaInstaller$DEBUG.msi

YYYY=`date +'%Y'`
MM=`date +'%m'`
DD=`date +'%d'`
HH=`date +'%H'`
mm=`date +'%M'`
REV=`svn info | grep 'Revision' | gawk '{print $2}'`
BRANCH=`svn info | grep 'URL' | gawk '{print $2}' | sed "s|.*/\([^/]*\)/emma|\1|g"`

echo Date: $YYYY/$MM/$DD $HH:$mm
echo Rev: $REV
echo Branch: $BRANCH

INFIX=$BRANCH-r$REV-$HH$mm
DIST_DIR=$B/$BRANCH/$YYYY/$MM/$DD/
DIST_INSTALLER=${INSTALLER%.*}-$INFIX.${INSTALLER#*.}
DIST_TEST_TARBALL=emmaContent-$INFIX.tgz
echo Copying installer to $DIST_DIR/$DIST_INSTALLER

mkdir -p "$DIST_DIR"

cp -v "$INSTALLER" "$DIST_DIR/$DIST_INSTALLER"

# Don't bother distributing tarball if debug
if [ "$DEBUG" != "" ] ; then
	exit -1;
fi 

cp -v UpdateRebuildTest.log "$DIST_DIR/UpdateRebuildTest-$REV.log"

echo Bundling tests into $DIST_DIR/$DIST_TEST_TARBALL
tar -c -z -f "$DIST_DIR/$DIST_TEST_TARBALL" --exclude=.svn content/tests content/demos content/applications

# If not dropping to ManyOne SVN, just exit cleanly
if [ "$M1DROPDIR" != "" ] ; then

	if [ "$M1DROPBRANCH" == "$BRANCH" ] ; then

##M1DROPDIR=/cygdrive/c/svn/ManyOne/Applications/trunk
# Quick and dirty "Unixification" of $M1DROPDIR
# Switch "\" to "/":
		M=${M1DROPDIR//\\//}
# Don't quote spaces, but this is what would do it:
# M=${M// /\\ }
# Change drive letter "X:" to "/cygdrive/X/"
		DRIVE=${M%:*}
		M=${M/$DRIVE://cygdrive/$DRIVE}
		M1INSTALLERDIR=client/emma
		M1UNINAVDIR=content/dswmedia/UniNavRedux

		echo "Copying installer to M1 Drop dir"
		cp -v $INSTALLER $M1DROPDIR/$M1INSTALLERDIR

		echo "Copying UniNav files to M1 Drop dir"
		cp -v content/applications/UniNav/*.ema content/applications/UniNav/*.xrc $M1DROPDIR/$M1UNINAVDIR
		cp -v content/applications/UniNav/images/* $M1DROPDIR/$M1UNINAVDIR/images
		cp -v content/applications/UniNav/backgrounds/* $M1DROPDIR/$M1UNINAVDIR/backgrounds

		cd $M1DROPDIR/$M1INSTALLERDIR
		svn commit -m "Drop of Emma installer from $BRANCH @$REV" --non-interactive

		cd $M1DROPDIR/$M1UNINAVDIR
		svn commit -m "Drop of Emma UniNav from $BRANCH @$REV" --non-interactive
		
	else 
		echo "Not dropping to ManyOne: wrong branch."
	fi
else
	echo "Not Dropping to ManyOne"
fi

echo "Done."
