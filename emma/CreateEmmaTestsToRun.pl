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





my $emmaExeCommand = "/cygdrive/c/Program Files/Emma/Emma.exe" ;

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




my $currentDir ;
$currentDir = `pwd` ;
chop $currentDir ; # remove line feed
$outputFile = $currentDir . "/" . $outputFile ; # make output file an absolute pathname

&CreateTestsToRun($inputDir) ; # Create the tests to run passing in the input dir to use and the array in which to return the tests

print ("Exception file is $exceptionFile \n") ;

 chdir ($currentDir) ;
 
 &filterTests($exceptionFile, $outputFile) ;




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
      
      $outputLine = qq("$emmaExeCommand") ; # surround the path to the emmaexe with ""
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
      
      
       print (OUTPUT "$test\n" ) ;
       
    }
    
    close (OUTPUT) ;
 
}


