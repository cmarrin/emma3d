#!/usr/bin/perl

use File::Find ;
require "getopts.pl" ;
my $outputFile ;
my $watchdogTimer ;

&Getopts('f:w:') ;
$outputFile = (defined($opt_f))?$opt_f:'EmmaTests.txt' ;
$watchdogTimer = (defined($opt_w))?$opt_w:0 ;

&RunTests($outputFile, $watchdogTimer) ;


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

my $testNum ;
my @argList ;
my $emmaExeCommand = "/cygdrive/c/Program Files/Emma/emma.exe" ;



$watchMemory = 5 ;
$currentDir = `pwd` ;# save current directory we will later need to cd back to this directory
chop $currentDir ; # remove line feed

$filename = $_[0] ;
$watchdogTimer = $_[1] ;
print ("\$watchdogTimer is $watchdogTimer \n") ;




open (fh, $filename) || die ("Could not open file $filename $! \n") ;



my $lineread ;
while ($testToRun = <fh>) {
chomp $testToRun ; 
$testToRun =~ s/\s+$//g ;
@argList = () ; # clear the arguement list from before
 
 
 print ("Test to run is $testToRun \n") ;

 $autoloaderHeadingPrinted = 0 ;
 chomp($testToRun) ; # remove line feed
 # $testToRun =~ s/\s+$//g ; #don't know why we are getting extra space at end of name
  
   
   
 push(@argList, $emmaExeCommand) ;
 # $testToRun = "content/applications/UniNav/mainUniNav.ema" ;
 push(@argList, $testToRun) ;
 
 print ("Test to run is $testToRun\n") ;
 
  

 if ($pid = fork) {

 
 # parent here
 
  $testShouldHaveFinished = 0 ;
 #  print ("Waiting for child process $pid \n") ;

     $startTime = time() ;
     $finishTime = $startTime + $watchdogTimer ;
    
      print ("\$startTime is $startTime \n") ;
      print ("\$finishTime is $finishTime \n") ;
    
    
     do {
        
        $waitResult = waitpid($pid, WNOHANG);
       
         if ($testShouldHaveFinished == 0) {
           print ("Detected watchdog \n") ;
           $currentTime = time() ;
         
           if ($currentTime > $finishTime) {
               $testShouldHaveFinished = 1 ;
  #            $killed = `kill $pid ;
               $killed = kill 9, $pid ;
              
              print ("Test should have finished by now killed is $killed \n") ;
            }
         }
       
        
    } until $waitResult > 0;
    print ("Test returned $? \n") ;
 #   print ("Watch memory is $watchMemory \n") ;
   $currentTime = time() ;
   print ("Time when test finished is $currentTime \n") ;
   
 
 }
 else {
   my $ppid ;
   my $currentTime1 ;
   
   $currentTime1 = time() ;
   $ppid = getppid() ;
   print ("Debug - In child. id of the parent process is $ppid \n") ;
   $watchMemory = 2 ;
   print ("In child - watch memory is $watchMemory \n") ;
 #  $processID = `exec $command `;
    
   
    $execResult = exec (@argList) ;

     print ("Exec result is $execResult \n") ;

 
 }
} # end while




}# end function