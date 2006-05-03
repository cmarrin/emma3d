#!/usr/bin/perl
use File::Find ;
require "getopts.pl" ;
# require "wait.ph" ;
use POSIX ":sys_wait_h" ;

$numCSVFilesCreated ;

@filesCreated ;

$gotFileOpen ;

$numCSVFilesCreated = 0 ;

$gotCSVFileOpen = false ;

$defaultTestRunTime = 8 ;
$testRunTimeInSecs ;
$computername = $ENV{"COMPUTERNAME"} ;
$computername =~ tr/A-Z/a-z/ ;
$machineData = "" ;
@gTests ;





my $autoLoaderCommand = "/cygdrive/c/Program Files/Emma/EmmaAutoLoader.exe" ;

$lf = "\n" ;
$usage = "CreateEmmaTests " . $lf ;
$usage = $usage . "[-i <Pathname to directory containing emma tests>]" . $lf ; 
$usage = $usage . "[-f <Pathname to file that will contain the paths to the EmmaTests>] " . $lf ;
$usage = $usage . "[-t seconds] " . $lf ;
$usage = $usage . "[-w seconds] " . $lf ;
$usage = $usage . "[-r] " . $lf ;
$usage = $usage . "[-l <logdir>] " . $lf ;
$usage = $usage . "If -i option not specified current directory is presumed " . $lf ;
$usage = $usage . "If specifying -i option specify relative to current directory" . $lf ;
$usage = $usage. "If -f option not specified output will be sent to EmmaTests.txt. " . $lf ;
$usage = $usage . "If -t option not specified each test will run for $defaultTestRunTime seconds" . $lf ;
$usage = $usage . "The -w parameter is to set the watchdog timer in seconds.  If -w parameter not specified the watchdog timer is not used" . $lf ;
$usage = $usage . "If -r option not specified tests will be created but not run.  You must specify -r command to run the tests" . $lf ;
$usage = $usage . "The -l option specifies where the log file will be copied to.  The log file will be created in the specified log directory" . $lf ;
$usage = $usage . "If the log directory is not specified the logfile will be created in the current directory " . $lf ;
$usage = $usage . "-h prints this help" . $lf ;



$pathToAppend ;
$inputDir ;
$outputFile ;
@directoriesToSearch ;
$computerFile ;
$exceptionFile ;

$exceptionFile = "" ;
$numArgs = @ARGV ;
#
&Getopts('i:f:t:w:l:hr') ;

if (defined($opt_h)){
  print $usage ;
  exit ;
}

$testRunTimeInSecs = (defined($opt_t))?$opt_t:$defaultTestRunTime ;


$inputDir = (defined($opt_i))?$opt_i:'.' ;
$outputFile = (defined($opt_f))?$opt_f:'EmmaTests.txt' ;


print ("Each test will run for $testRunTimeInSecs seconds \n") ;

my $currentDir ;
$currentDir = `pwd` ;
chop $currentDir ; # remove line feed
$outputFile = $currentDir . "/" . $outputFile ; # make output file an absolute pathname

&CreateTestsToRun($inputDir) ; # Create the tests to run passing in the input dir to use and the array in which to return the tests

print ("Exception file is $exceptionFile \n") ;

 chdir ($currentDir) ;
 
 &filterTests($exceptionFile, $outputFile) ;

if (defined($opt_r)) {
   my $watchdogTimer ;
   my $logdir ;
   
   chdir ($currentDir) ;
   
   $watchdogTimer = (defined($opt_w))?$opt_w:0 ;
   
 $logdir = (defined($opt_l))?$opt_l:'//fs1/group/staff/Rick/emmatestlogs' ;
   
   
   
   &RunTests($outputFile, $testRunTimeInSecs, $watchdogTimer,$logdir, $computerFile) ;
  
} 


# Subroutine CreateTestsToRun
# This function is passed an input directory 
# This function generates the tests in the input directory and puts them in the array gTests
sub CreateTestsToRun() {

my $l_testsToRun ;



$l_inputDir = $_[0] ;


# if we are using current directory '.' as the path we want to find the name of the current directory we are in.  
# We then will replace the . part of the
# pathname with the name of the directory we are in

my $currentDir ;
$currentDir = `pwd` ;

chop $currentDir ;

if ($l_inputDir =~ '\.') {
  
 
  
  $pathToAppend = "" ; 
}
# else use last part of the pathname of $l_inputDir as name to append
else {
   $l_inputDir =~ s!/!!g ;  # first remove any trailing slash if it exists
   $pathToAppend = $l_inputDir ;
   $pathToAppend = $pathToAppend . "/" ;
  
}


chdir($l_inputDir) ; # change to the directory set to be the input directory


push(@directoriesToSearch, '.') ;

find(\&wanted, @directoriesToSearch);

 


close OUTPUT ;

if ($gotCSVFileOpen) {
        close(EmmaURLCSVHdl) ; # close any EmmaCSV file open
}

}
sub wanted() {
 my $dirpath ;
 my $category ;
 my $filepath ;
 my @dirElements ;
 my $temp ;
 
 
  
 
 $filepath = $File::Find::name ;
    if ($filepath =~ m!exceptions/.*\.txt$!) {
      $temp = $filepath ;
      $temp =~ tr/A-Z/a-z/ ;
       
       $idx = index($temp, $computername) ; # find computername within the file found
       if ($idx >= 0) 
       {
        
        $filepath =~ s/\.\//$pathToAppend/ ;
        $exceptionFile = $filepath ;
        
      }
    }
    if ($filepath =~ m!qa\.configuration/.*\.txt$!)
    {
       
       $temp = $filepath ;
       $temp =~ tr/A-Z/a-z/ ;
       
       $idx = index($temp, $computername) ; # find computername within the file found
       if ($idx >= 0) 
       {
        
       $filepath =~ s/\.\//$pathToAppend/ ;
       $computerFile = $filepath ; 
       print ("Computer file is $computerFile \n") ;
       
        
       } # found the computer config
      
    } # found dir containing configuration
  
  
 if (/^main.*\.ema$|^main.*\.lua$/i) {
   $filepath = $File::Find::name ;
 
   $dirpath = $File::Find::dir ;
   $filepath =~ s/\.\//$pathToAppend/ ;
   push(@gTests, $filepath) ;
 
 }

}

# Function  ObtainAndAddTestsFromCategory
#  This function extracts the tests that are in $categoryValue, each test being separated by a comma
#  and adds the tests to the file whose handle is passed in $fileHandle.
#  On Entry:
#   		$catID is the id of the category
#		$categoryName is the name of the category
#		$categoryValue is the value of the category.  First category is 1.
#		$urlID is the index from which to start the url numbering.  On exit $urlID is the
#	               index of the last url.
#               This function also creates a separate text file for every five categories in which 
#                 adds the tests.  The text files are named "EmmaCSVURL<X>.txt" where <X> will be 1 for 
#                 categories 1 - 5, 2 for categories 6 to 10, 3 for categories 11 to 15, and so on.



sub ObtainAndAddTestsFromCategory() {
  local($fileHandle, $categoryValue) = @_ ;
  my @categoryTests ;
  my $categoryTest ;
  my @pathElements ;
  my $numPathElements ;
  my $testName ;
  my $comma ;
  my $outputLine ;
  
  $comma = "," ;
  
  # Get the individual tests of the category.  Each test is separated by a comma.
  @categoryTests = split(',', $categoryValue) ;
  
  foreach $categoryTest(@categoryTests) {
     
     @pathElements = split('/', $categoryTest) ; # break down the path of the test by '/'
     $numPathElements = @pathElements ;
     $testName = $pathElements[$numPathElements-1] ;
     
     # CategoryID,TestName,CategoryName,URLID,FluxURL
     
  #   $outputLine = $catID . $comma . $testName . $comma . $categoryName . $comma . $urlID . $comma . $categoryTest  ;
      
      $outputLine = qq("$autoLoaderCommand") ; # surround the path to the emmaAutoloader with ""
      $categoryTest = qq("$categoryTest") ; # surround the test with quotes
      
      $outputLine = $outputLine . " " . $categoryTest  ;
      
 #    &AddTestToCSV($catID, $outputLine) ;
      
     print ($outputLine . "\n") ;
     
  }
  
#  print ($fileHandle "Test - Category name is $categoryName Value is $categoryValue Category ID is $catID \n") ;
   

}

# Function AddTestToCSV
# This function adds the test that is passed in $outputLine to the appropriate EmmaURLCSV file.
# The EmmaURLCSV file to which the test is added is determined by the $categoryID.
# If $categoryID is 1 to 5 the test is added to EmmaURLCSV1.txt.  If $categoryID is 6 to 10 then 
# the test is added to EmmaURLCSV2.txt. If $categoryID is 11 to 15 then test is added to # EmmaURLCSV3.txt and so on.
sub AddTestToCSV() {
  local($catID, $outputLine) = @_ ;
  
  my $result ;
  my $fileIdx ;
  my $filename ;
  
  $result = int(($catID - 1)/5) ;
  $fileIdx = $result + 1 ;

  if ($numCSVFilesCreated  < $fileIdx) {  # see if need to create another file
     if ($gotCSVFileOpen) {
        close(EmmaURLCSVHdl) ;  # yes then if have previous csv file open then close it
     }
     
      $filename = "EmmaURLCSV" . $fileIdx . ".txt" ; # generate the filename
      open (EmmaURLCSVHdl, ">$filename") || die ("Could not open file $filename for writing $!") ;
      print (EmmaURLCSVHdl $header . "\n") ; #first line output header to file
      $gotCSVFileOpen = true ; # set flag that got file open so later remember to close it
      $filesCreated[$numCSVFilesCreated] = $filename ; #add name of file to array for later outputting
      $numCSVFilesCreated++ ; # add one to number of csv files created

  } # endif $numCSVFilesCreated < $fileIdx

  print (EmmaURLCSVHdl $outputLine . "\n") ; #output record to the file

} # end function


sub RunTests() {
my $filename ;
my $testTime ;
my $milliSecToSecFactor = 1000 ;
my $tCommand ;
my $totalErrorsFound = 0 ;
my $watchdogTimer ;
my @processes ;
my $process ;
my $localTime ;
my $logdir ;
my $sec, $min, $hour, $mday, $mon, $year, $wday, $dday, $isdst ;
my $computername ;
my $currentDir ;
my $logfilename ;
my @errors ;
my $computerFile ;
my $pid ;
my $result ;
my $startTime ;
my $finishTime ;

my $watchMemory ;
my $testShouldHaveFinished ;
my $killed ;
my $testToRun ;
my $testTimeMilli ;

my @argList ;
my $autoLoaderCommand = "/cygdrive/c/Program Files/Emma/EmmaAutoLoader.exe" ;
#my $autoLoaderCommand = qq("C:/Program Files/Emma/EmmaAutoLoader.exe") ;


$watchMemory = 5 ;
$currentDir = `pwd` ;# save current directory we will later need to cd back to this directory
chop $currentDir ; # remove line feed

$filename = $_[0] ;
$testTime = $_[1]; # get the number of seconds to run each test
$watchdogTimer = $_[2] ;
$logdir = $_[3] ;
$computerFile = $_[4] ;




@months = ('Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec') ;
($sec,$min,$hour,$mday,$mon,$year,$wday,$yday,$isdst) = localtime(time);

$year = $year + 1900 ;
$mon = $mon + 1 ; ; # month is 0 based
$mon = sprintf("%02d", $mon) ;
$mday = sprintf("%02d", $mday);
$hour = sprintf("%2d", $hour) ;




$computername = $ENV{"COMPUTERNAME"} ;

$result = mkdir $logdir unless -e $logdir ;

   
 
  chdir ($logdir) ;
  mkdir $year unless -e $year ; 
  chdir ($year) ;
  mkdir $mon unless -e $mon ;
  chdir ($mon) ;
  mkdir ($mday) ;
  chdir ($mday) ;
  mkdir ($hour) ;
  chdir ($hour) ;
  $logfilename = "EmmaLogs-$computername.txt" ;
  
  
  $presentDir = `pwd` ;
  
  chop $presentDir ;
  
  open (logfile, ">$logfilename") || die ("Could not create log file $!") ;
  
  
  chdir ($currentDir) ;
  if ($computerFile ne "") {
   open (ch, $computerFile) || (print ("Could not open file $computerFile $!")) ;
   while (<ch>)
   { 
      print (logfile $_) ;
      

   }
  }
  
   
$testTimeMilli  = $milliSecToSecFactor * $testTime ;

if ($watchdogTimer == 0) {
  $watchdogTimer = $testTime + 30 ;
}
$tCommand = "-t" . $testTimeMilli ;



print ("Debug - Watchdog timer set for $watchdogTimer seconds \n") ;


open (fh, $filename) || die ("Could not open file $filename $! \n") ;



my $lineread ;
while ($testToRun = <fh>) {
 @argList = () ; # clear the arguement list from before
 
 
 $autoloaderHeadingPrinted = 0 ;
 chomp($testToRun) ; # remove line feed
 push(@argList, $autoLoaderCommand) ;
# $testToRun = ("contentTest2/scenes/mainSensorTest.ema") ;
 push(@argList, $testToRun) ;
 push(@argList, $tCommand) ;
# $command = $command . " " . $tCommand ;
  
# $command = $command . " " . $tCommand .  " " . "&" . "\n" ; # run in background
  

 if ($pid = fork) {
# print ("Debug - In parent id of the child process is $pid \n") ;
 
 # parent here
 
  $testShouldHaveFinished = 0 ;
   print ("Waiting for child process $pid \n") ;

 
  
    $startTime = time() ;
    $finishTime = $startTime + $watchdogTimer ;
    print ("Start time is $startTime \n") ;
    print ("Test should finish by $finishTime \n") ;
     do {
        
        $waitResult = waitpid($pid, WNOHANG);
        
        if ($testShouldHaveFinished == 0) {
          $currentTime = time() ;
          if ($currentTime > $finishTime) {
             $testShouldHaveFinished = 1 ;
  #           $killed = `kill $pid ;
              $killed = kill 9, $pid ;
              
             print ("Test should have finished by now killed is $killed \n") ;
          }
        }
        
    } until $waitResult > 0;
    print ("Test returned $? \n") ;
    print ("Watch memory is $watchMemory \n") ;
   $currentTime = time() ;
   print ("Time when test finished is $currentTime \n") ;
   
 
 }
 else {
   my $ppid ;
   my $currentTime1 ;
   
   $currentTime1 = time() ;
   $ppid = getppid() ;
 #  print ("Debug - In child. id of the parent process is $ppid \n") ;
   $watchMemory = 2 ;
   print ("In child - watch memory is $watchMemory \n") ;
 #  $processID = `exec $command `;
    
#   print ("Autoloader command is $autoLoaderCommand \n") ;
    $execResult = exec (@argList) ;
     print ("Exec result is $execResult \n") ;

 
 }

 
 open(qalogfile, "emma_qa.log") ;
 if (qalogfile) {
    my $gotErrName ;
    my $testFlag ; 
    my $testName ;
    
    
    while( $lineread = <qalogfile>) {
	  next if $lineread =~ m/^\s*$/ ;
      next if $lineread =~ m/^Emma Auto Loader/i ;
      next if $lineread =~ m!files detected...loading!i ; 
      next if $lineread =~ m/Successfully/i ;
      $testFlag = 0 ; 

      if ($lineread =~ m/^0 :/) {
          $testFlag = 1 ; # set flag found test name
          
      }
     
         
      
      if ($lineread =~ m/^Error!/) {
        $gotError = 1 ;
        $totalErrorsFound++ ;
        next ; # get the error next time
        
      }
      

      # check if name contains the word content/
     if (( $lineread =~ m!content/!) ||  ($lineread =~ m!content\\!)){
       
       $stringLen = length($lineread) ;
       $idx = index($lineread, "content") ; # get line starting from content
       $lineread = substr($lineread, $idx) ;
       
     }
     if ($testFlag) {
       $testName = $lineread ;  # get name of test
       $testName =~ s!\s*$!!g ; #remove linefeeds and extra spaces
       
     }

     
     if ($gotError == 1) {
        $lineread =~ s!\s*$!!g ; # remove line feeds
      push(@errors, $lineread) ; #push for output later. Do not output it now
      $gotError = 0 ; # clear flag error
       next ;
     }
       
       
      
        
      
      
    }
   close qalogfile ;
   
   print ("$machineData \n") ;
   my $errorsInTest ;
   $errorsInTest = @errors ;
   
   if ($errorsInTest > 0) {
      print (logfile "Error! -  $testName \n") ;
      foreach  (@errors) {
	   
           print (logfile "    $_ \n") ;
           

       }  # end foreach
       
   
   }
   else {
         
         print(logfile "$testName \n") ;
    }   
   
   
    @errors = () ; 
    
     
 }

} # end while
print (logfile "Total errors found - $totalErrorsFound ") ;

#print (logfile "\n Errors Found: \n") ;
my $idx = 1 ;
# foreach(@errors) {
#  print (logfile  "$idx - $_") ;
# $idx++ ;
#}
close (logfile) ;
}# end function


# Function filterTests
# Purpose - To elimanate the tests that are in gTests array that are also in the exception file which is passed
#           in as a parameter and write the new set of tests out to the output file
# On entry - $executable is the command with which to run each test
#            $exceptionFile - File containing tests that are not to be run
#            $outputFile - File to which the tests to be executed are output

sub filterTests($executable, $exceptionFile, $outputFile){
 my $l_exceptionFile ;
 my $record ;
 my @fields ;
 my @exceptions ;
 my $test ;
 
 
 $l_exceptionFile = $_[0] ; # get name of exception file
 $l_outputFile = $_[1] ;
 
 
 if ($exceptionFile ne "") {# open exception file only if it is not blank {
  open (ex, $l_exceptionFile) || print ("Could not open exception file") ;
  while (<ex>) {
     s/\s*$// ;
     push (@exceptions, $_) ;
  }#end while
 
   close (ex) ;
   
   
   
   
   grep($mark{$_}++, @exceptions) ; # Create an associate array of the tests that are in the exception file
#   foreach(@exceptions) {
#     print ("$_ \n") ;
 #  }
    @gTests = grep(!$mark{$_}, @gTests) ; # get those tests that are in array gTests but are not in the exception array
 } 
    open(OUTPUT, ">$l_outputFile") || die("Could not open output file $l_outputFile for writing $!") ;
    chmod(0777, $l_outputFile) ;
    foreach $test(@gTests) {
 #     $testCommand = qq("$test") ;
     
 #     print (OUTPUT "$testCommand \n") ;
       print (OUTPUT "$test \n") ;
    }
    
    close (OUTPUT) ;
 
}


