Tools

svnsnap
-------
The svnsnap tool takes a snapshot of the files you have modified or
added to the SVN repository.  Requires the svn command line tool:

http://subversion.tigris.org/files/documents/15/24487/svn-1.2.1-setup-2.exe

as well as cygwin:

http://www.cygwin.com

Here is the usage:
Usage svnsnap.sh [-v] [-s snap_dir] [-l label] svn_root_dir
   svn_root_dir = root SVN dir to snap
   -v = verbose output
   -s = directory to put snap and log file (default: svn_root_dir/snaps)
   -l = label to add to snap file

The tool creates a .tgz file and a .log file in snap_dir.

emmasnap
--------
Batch file wrapper for snapshotting your whole emma tree.  Copy this to
your Desktop for easy access

svnunsnap
---------
The svnunsnap tool takes a previously-snapped file and "restores" your
tree to that state.  It does an 'svn update' to the specific revision,
unpacks the snap file, and does an 'svn add' on all the "new" files in
the snap file.

Getting svnunsnap to work requires a bit more configuration:
0) You will need both the svn command line tool and cygwin (see
svnsnap above)

1) Add openssh to your cygwin software.  To do this,
   1a) Go to http://www.cygwin.com/ and select "Install or update now!!!"

   1b) Double click on the setup.exe icon and make all the default 
       selections until you get to "Choose a dXownload site". I always use 
       ftp://mirrors.kernel.org. But you choose whichever one you like.

   1c) When it gets to "select packages" go into Net and click the
       arrows for openssh until it says 4.1p1-1.

   1d) Click Next and wait for it to finish

2) Next, you will need to tell the command-line svn your svn username.
  (note: this is analogous to what you had to do to set up
  TorsoiseSVN)

  The easiest way is to add a registry key.  In this directory is a
  file called 'svntunnel.reg'.  Copy this file someplace, like your
  Desktop.  Open it up in a text editor, and uncomment out the lines:

#[HKEY_CURRENT_USER\Software\Tigris.org\Subversion\Config\tunnels]
#"ssh"="ssh -l <username>"

  Now, replace <username> with your SVN username and save.  Then 
  double-click the new file.

All finished!  Now you should be able to svnunsnap a
previously-snapped (tgz) file!
  


