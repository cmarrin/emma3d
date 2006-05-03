///////////////////////////////////////////////////////////////////////////////
// File:        steprefs.cpp
// Purpose:     StyledTextEditor Preferences/Styles/Languages initialization
// Maintainer:
// Created:     2003-04-04
// RCS-ID:      $Id: steprefs.cpp,v 1.88 2004/07/24 20:07:37 john Exp $
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

/*
Code below marked with this copyright is under this license.
"Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>"

License for Scintilla and SciTE

Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>

All Rights Reserved

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in
supporting documentation.

NEIL HODGSON DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS
SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
AND FITNESS, IN NO EVENT SHALL NEIL HODGSON BE LIABLE FOR ANY
SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE
OR PERFORMANCE OF THIS SOFTWARE.
*/

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
    #pragma implementation "steprefs.h"
#endif

// For compilers that support precompilation, includes <wx/wx.h>.
#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

// for all others, include the necessary headers
#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include "stedit/steprefs.h"
#include "stedit/stedit.h"
#include "stedit/pairarr.h"
#include "wx/tokenzr.h"
#include "wx/config.h"
#include "wx/textfile.h"

// Visual C debug memory leak check code
#if defined(__VISUALC__)
    #ifdef _DEBUG
    #define new DEBUG_NEW
    #endif
#endif // __VISUALC__

#define LONG_TO_WXCOLOUR(c) wxColour((unsigned char)((c)&0xFF), \
                                     (unsigned char)((c>>8)&0xFF), \
                                     (unsigned char)((c>>16)&0xFF))

#define WXCOLOUR_TO_LONG(c) ((long(c.Blue())<<16)|(long(c.Green())<<8)|(long(c.Red())))

DECLARE_PAIRED_DATA_ARRAYS(int, wxArrayInt, wxString, wxArrayString, wxSTEPairArrayIntString, class)
DEFINE_PAIRED_DATA_ARRAYS(int, wxString, wxSTEPairArrayIntString)

//----------------------------------------------------------------------------
// keywordlists
//----------------------------------------------------------------------------

// Ada
const wxChar* AdaWordlist1 =
    _T("abort abstract accept access aliased all array at begin body case " 
       "constant declare delay delta digits do else elsif end entry "
       "exception exit for function generic goto if in is limited loop " 
       "new null of others out package pragma private procedure protected " 
       "raise range record renames requeue return reverse select separate " 
       "subtype tagged task terminate then type until use when while with " 
       "abs and mod not or rem xor");

// Apache
wxChar* ApacheWordlist1 =
    _T("accessconfig accessfilename action addalt addaltbyencoding "
       "addaltbytype addcharset adddefaultcharset adddescription "
       "addencoding addhandler addicon addiconbyencoding addiconbytype "
       "addlanguage addmodule addmoduleinfo addtype agentlog alias aliasmatch "
       "allow allowconnect allowoverride anonymous anonymous_authoritative "
       "anonymous_logemail anonymous_mustgiveemail anonymous_nouserid "
       "anonymous_verifyemail authauthoritative authdbauthoritative "
       "authdbgroupfile authdbmauthoritative authdbmgroupfile authdbmgroupfile "
       "authdbuserfile authdbmuserfile authdigestfile authgroupfile authname "
       "authtype authuserfile bindaddress browsermatch browsermatchnocase "
       "bs2000account cachedefaultexpire cachedirlength cachedirlevels "
       "cacheforcecompletion cachegcinterval cachelastmodifiedfactor "
       "cachemaxexpire cachenegotiateddocs cacheroot cachesize checkspelling "
       "clearmodulelist contentdigest cookieexpires cookielog cookielog "
       "cookietracking coredumpdirectory customlog defaulticon defaultlanguage "
       "defaulttype define deny directory directorymatch directoryindex "
       "documentroot errordocument errorlog example expiresactive "
       "expiresbytype expiresdefault extendedstatus fancy indexing files "
       "filesmatch forcetype group header headername hostnamelookups "
       "identitycheck ifdefine ifmodule imapbase imapdefault imapmenu include "
       "indexignore indexoptions keepalive keepalivetimeout languagepriority "
       "limit limitexcept limitrequestbody limitrequestfields "
       "limitrequestfieldsize limitrequestline listen listenbacklog loadfile "
       "loadmodule location locationmatch lockfile logformat loglevel "
       "maxclients maxkeepaliverequests maxrequestsperchild maxspareservers "
       "metadir metafiles metasuffix mimemagicfile minspareservers mmapfile "
       "namevirtualhost nocache options order passenv pidfile port proxyblock "
       "proxydomain proxypass proxypassreverse proxyreceivebuffersize "
       "proxyremote proxyrequests proxyvia qsc readmename redirect "
       "redirectmatch redirectpermanent redirecttemp refererignore refererlog "
       "removehandler require resourceconfig rewritebase rewritecond "
       "rewriteengine rewritelock rewritelog rewriteloglevel rewritemap "
       "rewriteoptions rewriterule rlimitcpu rlimitmem rlimitnproc satisfy "
       "scoreboardfile script scriptalias scriptaliasmatch "
       "scriptinterpretersource scriptlog scriptlogbuffer scriptloglength "
       "sendbuffersize serveradmin serveralias servername serverpath "
       "serverroot serversignature servertokens servertype setenv setenvif "
       "setenvifnocase sethandler singlelisten startservers threadsperchild "
       "timeout transferlog typesconfig unsetenv usecanonicalname user userdir "
       "virtualhost virtualdocumentroot virtualdocumentrootip "
       "virtualscriptalias virtualscriptaliasip xbithack from all");

wxChar* ApacheWordlist2 =
    _T("on off standalone inetd force-response-1.0 downgrade-1.0 "
       "nokeepalive indexes includes followsymlinks none "
       "x-compress x-gzip");

// Assembler
wxChar* AsmWordlist1 =
    _T("aaa aad aam aas adc add and call cbw clc cld cli cmc cmp cmps "
       "cmpsb cmpsw cwd daa das dec div esc hlt idiv imul in inc int into "
       "iret ja jae jb jbe jc jcxz je jg jge jl jle jmp jna jnae jnb jnbe "
       "jnc jne jng jnge jnl jnle jno jnp jns jnz jo jp jpe jpo js jz "
       "lahf lds lea les lods lodsb lodsw loop loope loopew loopne "
       "loopnew loopnz loopnzw loopw loopz loopzw mov movs movsb movsw "
       "mul neg nop not or out pop popf push pushf rcl rcr ret retf retn "
       "rol ror sahf sal sar sbb scas scasb scasw shl shr stc std sti "
       "stos stosb stosw sub test wait xchg xlat xlatb xor bound enter "
       "ins insb insw leave outs outsb outsw popa pusha pushw arpl lar "
       "lsl sgdt sidt sldt smsw str verr verw clts lgdt lidt lldt lmsw "
       "ltr bsf bsr bt btc btr bts cdq cmpsd cwde insd iretd iretdf "
       "iretf jecxz lfs lgs lodsd loopd looped loopned loopnzd loopzd "
       "lss movsd movsx movzx outsd popad popfd pushad pushd pushfd scasd "
       "seta setae setb setbe setc sete setg setge setl setle setna "
       "setnae setnb setnbe setnc setne setng setnge setnl setnle setno "
       "setnp setns setnz seto setp setpe setpo sets setz shld shrd stosd "
       "bswap cmpxchg invd  invlpg  wbinvd  xadd lock rep repe repne "
       "repnz repz");
wxChar* AsmWordlist2 =
    _T("f2xm1 fabs fadd faddp fbld fbstp fchs fclex fcom fcomp fcompp "
       "fdecstp fdisi fdiv fdivp fdivr fdivrp feni ffree fiadd ficom "
       "ficomp fidiv fidivr fild fimul fincstp finit fist fistp fisub "
       "fisubr fld fld1 fldcw fldenv fldenvw fldl2e fldl2t fldlg2 fldln2 "
       "fldpi fldz fmul fmulp fnclex fndisi fneni fninit fnop fnsave "
       "fnsavew fnstcw fnstenv fnstenvw fnstsw fpatan fprem fptan frndint "
       "frstor frstorw fsave fsavew fscale fsqrt fst fstcw fstenv fstenvw "
       "fstp fstsw fsub fsubp fsubr fsubrp ftst fwait fxam fxch fxtract "
       "fyl2x fyl2xp1 fsetpm fcos fldenvd fnsaved fnstenvd fprem1 frstord "
       "fsaved fsin fsincos fstenvd fucom fucomp fucompp");
wxChar* AsmWordlist3 =
    _T("ah al ax bh bl bp bx ch cl cr0 cr2 cr3 cs cx dh di dl dr0 dr1 dr2 "
       "dr3 dr6 dr7 ds dx eax ebp ebx ecx edi edx es esi esp fs gs si sp "
       "ss st tr3 tr4 tr5 tr6 tr7");
wxChar* AsmWordlist4 =
    _T(".186 .286 .286c .286p .287 .386 .386c .386p .387 .486 .486p .8086 "
       ".8087 .alpha .break .code .const .continue .cref .data .data?  "
       ".dosseg .else .elseif .endif .endw .err .err1 .err2 .errb .errdef "
       ".errdif .errdifi .erre .erridn .erridni .errnb .errndef .errnz "
       ".exit .fardata .fardata? .if .lall .lfcond .list .listall .listif "
       ".listmacro .listmacroall  .model .no87 .nocref .nolist .nolistif "
       ".nolistmacro .radix .repeat .sall .seq .sfcond .stack .startup "
       ".tfcond .type .until .untilcxz .while .xall .xcref .xlist alias "
       "align assume catstr comm comment db dd df dosseg dq dt dup dw "
       "echo else elseif elseif1 elseif2 elseifb elseifdef elseifdif "
       "elseifdifi elseife elseifidn elseifidni elseifnb elseifndef end "
       "endif endm endp ends eq  equ even exitm extern externdef extrn "
       "for forc ge goto group gt high highword if if1 if2 ifb ifdef "
       "ifdif ifdifi ife  ifidn ifidni ifnb ifndef include includelib "
       "instr invoke irp irpc label le length lengthof local low lowword "
       "lroffset lt macro mask mod .msfloat name ne offset opattr option "
       "org %out page popcontext proc proto ptr public purge pushcontext "
       "record repeat rept seg segment short size sizeof sizestr struc "
       "struct substr subtitle subttl textequ this title type typedef "
       "union while width");
wxChar* AsmWordlist5 =
    _T("$ ? @b @f addr basic byte c carry? dword far far16 fortran fword "
       "near near16 overflow? parity? pascal qword real4 real8 real10 "
       "sbyte sdword sign? stdcall sword syscall tbyte vararg word zero? "
       "flat near32 far32 abs all assumes at casemap common compact cpu "
       "dotname emulator epilogue error export expr16 expr32 farstack "
       "flat forceframe huge language large listing ljmp loadds m510 "
       "medium memory nearstack nodotname noemulator nokeyword noljmp "
       "nom510 none nonunique nooldmacros nooldstructs noreadonly "
       "noscoped nosignextend nothing notpublic oldmacros oldstructs "
       "os_dos para private prologue radix  readonly req scoped setif2 "
       "smallstack tiny use16 use32 uses");

// Active Server Pages
wxChar* AspWordlist1 =
    _T("a abbr acronym address applet area b base basefont bdo big "
       "blockquote body br button caption center cite code col colgroup "
       "dd del dfn dir div dl dt em fieldset font form frame frameset h1 "
       "h2 h3 h4 h5 h6 head hr html i iframe img input ins isindex kbd "
       "label legend li link map menu meta noframes noscript object ol "
       "optgroup option p param pre q s samp script select small span "
       "strike strong style sub sup table tbody td textarea tfoot th "
       "thead title tr tt u ul var xml xmlns");
wxChar* AspWordlist2 =
    _T("abbr accept-charset accept accesskey action align alink alt "
       "archive axis background bgcolor border cellpadding cellspacing "
       "char charoff charset checked cite class classid clear codebase "
       "codetype color cols colspan compact content coords data datafld "
       "dataformatas datapagesize datasrc datetime declare defer dir "
       "disabled enctype event face for frame frameborder headers height "
       "href hreflang hspace http-equiv id ismap label lang language "
       "leftmargin link longdesc marginwidth marginheight maxlength media "
       "method multiple name nohref noresize noshade nowrap object onblur "
       "onchange onclick ondblclick onfocus onkeydown onkeypress onkeyup "
       "onload onmousedown onmousemove onmouseover onmouseout onmouseup "
       "onreset onselect onsubmit onunload profile prompt readonly rel "
       "rev rows rowspan rules scheme scope selected shape size span src "
       "standby start style summary tabindex target text title topmargin "
       "type usemap valign value valuetype version vlink vspace width "
       "text password checkbox radio submit reset file hidden image");

// Avenue
wxChar* AveWordlist1 =
    _T("nil true false else for if while then elseif end av self in exit");

// Baan (11)
wxChar* BaanWordlist1 =
    _T("");

// Bash (12)
wxChar* BashWordlist1 =
    _T("alias ar asa awk banner basename bash bc bdiff break bunzip2 "
       "bzip2 cal calendar case cat cc cd chmod cksum clear cmp col comm "
       "compress continue cp cpio crypt csplit ctags cut date dc dd "
       "declare deroff dev df diff diff3 dircmp dirname do done du echo "
       "ed egrep elif else env esac eval ex exec exit expand export expr "
       "false fc fgrep fi file find fmt fold for function functions "
       "getconf getopt getopts grep gres hash head help history iconv id "
       "if in integer jobs join kill local lc let line ln logname look "
       "ls m4 mail mailx make man mkdir more mt mv newgrp nl nm nohup "
       "ntps od pack paste patch pathchk pax pcat perl pg pr print printf "
       "ps pwd read readonly red return rev rm rmdir sed select set sh "
       "shift size sleep sort spell split start stop strings strip stty "
       "sum suspend sync tail tar tee test then time times touch tr trap "
       "true tsort tty type typeset ulimit umask unalias uname uncompress "
       "unexpand uniq unpack unset until uudecode uuencode vi vim vpax "
       "wait wc whence which while who wpaste wstart xargs zcat");

// Batch (13)
wxChar* BatchWordlist1 =
    _T("rem set if exist errorlevel for in do break call chcp cd chdir "
       "choice cls country ctty date del erase dir echo exit goto loadfix "
       "loadhigh mkdir md move path pause prompt rename ren rmdir rd shift "
       "time type ver verify vol com con lpt nul");

// Bullant (14)
wxChar* BullantWordlist1 =
    _T("abstract all ancestor and application assert attributes author "
       "begin callback class concrete config constants construct continue "
       "depends description downcast driver elif else ensures error "
       "exception exposure extension false fatal final function generics "
       "glyph help hidden host immutable in inherits is kernel label "
       "leave library locals mutable none not null obsolete options or "
       "other parameters peer private public raise reason restricted "
       "retry return returns rollback route security self settings "
       "severity step task test transaction true unknown varying warning "
       "when method end if until while trap case debug for foreach lock "
       "boolean character character$ date date$ datetime datetime$ float "
       "hex$ identifier identifier$ integer interval interval$ money "
       "money$ raw raw$ string tick tick$ time time$ version version$");

// C++
wxChar* CppWordlist1 =
    _T("and and_eq asm auto bitand bitor bool break case catch char class "
       "compl const const_cast continue default delete do double "
       "dynamic_cast else enum explicit export extern false float "
       "for friend goto if inline int long mutable namespace new not "
       "not_eq operator or or_eq private protected public register "
       "reinterpret_cast return short signed sizeof static static_cast "
       "struct switch template this throw true try typedef typeid "
       "typename union unsigned using virtual void volatile wchar_t while "
       "xor xor_eq");
wxChar* CppWordlist2 =
    _T("file");
wxChar* CppWordlist3 =
    _T("a addindex addtogroup anchor arg attention author b brief bug c "
       "class code date def defgroup deprecated dontinclude e em endcode "
       "endhtmlonly endif endlatexonly endlink endverbatim enum example "
       "exception f$ f[ f] file fn hideinitializer htmlinclude htmlonly "
       "if image include ingroup internal invariant interface latexonly "
       "li line link mainpage name namespace nosubgrouping note overload "
       "p page par param post pre ref relates remarks return retval sa "
       "section see showinitializer since skip skipline struct subsection "
       "test throw todo typedef union until var verbatim verbinclude "
       "version warning weakgroup $ @ \\ & < > # { }");

// CS
wxChar* CsWordlist1 =
    _T("abstract as base bool break byte case catch char checked class "
       "const continue decimal default delegate do double else enum event "
       "explicit extern false finally fixed float for foreach goto if "
       "implicit in int interface internal is lock long namespace new "
       "null object operator out override params private protected public "
       "readonly ref return sbyte sealed short sizeof stackalloc static "
       "string struct switch this throw true try typeof uint ulong "
       "unchecked unsafe ushort using virtual void while");

// CSS
wxChar* CssWordlist1 =
    _T("left right top bottom position font-family font-style font-variant "
       "font-weight font-size font color background-color background-image "
       "background-repeat background-attachment background-position background "
       "word-spacing letter-spacing text-decoration vertical-align text-transform "
       "text-align text-indent line-height margin-top margin-right margin-bottom "
       "margin-left margin padding-top padding-right padding-bottom padding-left "
       "padding border-top-width border-right-width border-bottom-width "
       "border-left-width border-width border-top border-right border-bottom "
       "border-left border border-color border-style width height float clear "
       "display white-space list-style-type list-style-image list-style-position "
       "list-style");
wxChar* CssWordlist2 =
    _T("first-letter first-line active link visited");

// Diff (patch)

// Eiffel
wxChar* EiffelWordlist1 =
    _T("alias all and any as bit boolean check class character clone "
       "create creation current debug deferred div do double else elseif "
       "end ensure equal expanded export external false feature forget "
       "from frozen general if implies indexing infix inherit inspect "
       "integer invariant is language like local loop mod name nochange "
       "none not obsolete old once or platform pointer prefix precursor "
       "real redefine rename require rescue result retry select separate "
       "string strip then true undefine unique until variant void when "
       "xor");

// Errorlist

// Escript
wxChar* EscriptWordlist1 =
    _T("basic basicio boats cfgfile file http npc os uo util accessible "
       "addmenuitem appendconfigfileelem applyconstraint applydamage "
       "applyrawdamage assignrecttoweatherregion append baseskilltorawskill "
       "boatfromitem broadcast ban cdbl cint cstr checklineofsight checklosat "
       "checkskill consumemana consumereagents consumesubstance createaccount "
       "createitematlocation createiteminbackpack createitemininventory "
       "createitemincontainer createmenu createmultiatlocation "
       "createnpcfromtemplate createrootiteminstoragearea createstoragearea "
       "clear_script_profile_counters close damage destroyitem destroymulti "
       "destroyrootiteminstoragearea detach disableevents disconnectclient "
       "distance disable enableevents enumerateitemsincontainer "
       "enumerateonlinecharacters equipfromtemplate equipitem "
       "eraseglobalproperty eraseobjproperty enable enabled erase "
       "events_waiting exists findconfigelem findobjtypeincontainer "
       "findrootiteminstoragearea findstoragearea fclose find fopen fread "
       "fseek ftell fwrite gamestat getamount getcommandhelp getconfigint "
       "getconfigintkeys getconfigmaxintkey getconfigreal getconfigstring "
       "getconfigstringkeys getconfigstringarray getelemproperty "
       "getequipmentbylayer getglobalproperty getharvestdifficulty "
       "getmapinfo getmenuobjtypes getobjproperty getobjtype getobjtypebyname "
       "getproperty getrawskill getregionstring getskill getspelldifficulty "
       "getstandingheight getworldheight grantprivilege harvestresource "
       "healdamage hex islegalmove insert keys listequippeditems "
       "listghostsnearlocation listhostiles listitemsatlocation "
       "listitemsnearlocation listitemsnearlocationoftype "
       "listmobilesinlineofsight listmobilesnearlocation "
       "listmobilesnearlocationex listobjectsinbox loadtusscpfile "
       "left len log_profile lower makeboundingbox move moveboat "
       "moveboatrelative movecharactertolocation moveitemtocontainer "
       "moveitemtolocation move_offline_mobiles openpaperdoll open pack "
       "performaction playlightningbolteffect playmovingeffect "
       "playmovingeffectxyz playobjectcenteredeffect playsoundeffect "
       "playsoundeffectprivate playstationaryeffect printtextabove "
       "printtextaboveprivate packages polcore position print queryparam "
       "randomdiceroll randomint rawskilltobaseskill readconfigfile readgameclock "
       "releaseitem registerforspeechevents registeritemwithboat requestinput "
       "reserveitem restartscript resurrect revokeprivilege runawayfrom "
       "runawayfromlocation runtoward runtowardlocation reverse "
       "run_script_to_completion saveworldstate selectmenuitem2 self "
       "sendbuywindow senddialoggump sendevent sendopenspecialcontainer "
       "sendpacket sendsellwindow sendskillwindow sendstringastipwindow "
       "sendsysmessage sendtextentrygump setanchor setglobalproperty "
       "setname setobjproperty setopponent setproperty setrawskill "
       "setregionlightlevel setregionweatherlevel setscriptcontroller "
       "setwarmode shutdown speakpowerwords splitwords startspelleffect "
       "subtractamount systemfindboatbyserial systemfindobjectbyserial "
       "say set_critical set_debug set_priority set_priority_divide "
       "set_script_option setcmdlevel setdex setint setlightlevel setmaster "
       "setname setpassword setstr shrink size sleep sleepms sort spendgold "
       "squelch start_script syslog system_rpm target targetcoordinates "
       "targetmultiplacement turnawayfrom turnawayfromlocation turnboat "
       "turntoward turntowardlocation toggle unloadconfigfile unpack unban "
       "unload_scripts upper walkawayfrom walkawayfromlocation walktoward "
       "walktowardlocation wander writehtml writehtmlraw wait_for_event "
       "movechar_forcelocation moveitem_forcelocation moveitem_normal "
       "scriptopt_debug scriptopt_no_interrupt scriptopt_no_runaway "
       "te_cancel_disable te_cancel_enable te_style_disable te_style_normal "
       "te_style_numerical tgtopt_check_los tgtopt_harmful tgtopt_helpful "
       "tgtopt_neutral tgtopt_nocheck_los setprop getprop");
wxChar* EscriptWordlist2 =
    _T("array const dictionary global local var and default in next not "
       "or return to include use enum");
wxChar* EscriptWordlist3 =
    _T("while for endfor function program endprogram endfunction foreach "
       "case else elseif if endcase endenum endforeach endif endwhile");

// Fortran
wxChar* FortranWordlist1 =
    _T("allocatable allocate assignment backspace block blockdata call "
       "case character close common complex contains continue cycle data "
       "deallocate default dimension direct do double doubleprecision "
       "elemental else elseif elsewhere end endblock endblockdata enddo "
       "endfile endforall endfunction endif endinterface endmodule "
       "endprogram endselect endsubroutine endtype endwhere entry "
       "equivalence err exist exit external forall format formatted "
       "function go goto if implicit in inout include inquire integer "
       "intent interface intrinsic iolength iostat kind len logical "
       "module namelist none null nullify only open operator optional "
       "parameter pointer position precision print private procedure "
       "program public pure out read readwrite real rec recursive result "
       "return rewind save select selectcase sequence sequential stat "
       "status stop subroutine target then to type unformatted unit use "
       "where while write");
wxChar* FortranWordlist2 =
    _T("abs achar acos acosd adjustl adjustr aimag aimax0 aimin0 aint "
       "ajmax0 ajmin0 akmax0 akmin0 all allocated alog alog10 amax0 amax1 "
       "amin0 amin1 amod anint any asin asind associated atan atan2 "
       "atan2d atand bitest bitl bitlr bitrl bjtest bit_size bktest break "
       "btest cabs ccos cdabs cdcos cdexp cdlog cdsin cdsqrt ceiling cexp "
       "char clog cmplx conjg cos cosd cosh count cpu_time cshift csin "
       "csqrt dabs dacos dacosd dasin dasind datan datan2 datan2d datand "
       "date date_and_time dble dcmplx dconjg dcos dcosd dcosh dcotan "
       "ddim dexp dfloat dflotk dfloti dflotj digits dim dimag dint dlog "
       "dlog10 dmax1 dmin1 dmod dnint dot_product dprod dreal dsign dsin "
       "dsind dsinh dsqrt dtan dtand dtanh eoshift epsilon errsns exp "
       "exponent float floati floatj floatk floor fraction free huge iabs "
       "iachar iand ibclr ibits ibset ichar idate idim idint idnint ieor "
       "ifix iiabs iiand iibclr iibits iibset iidim iidint iidnnt iieor "
       "iifix iint iior iiqint iiqnnt iishft iishftc iisign ilen imax0 "
       "imax1 imin0 imin1 imod index inint inot int int1 int2 int4 int8 "
       "iqint iqnint ior ishft ishftc isign isnan izext jiand jibclr "
       "jibits jibset jidim jidint jidnnt jieor jifix jint jior jiqint "
       "jiqnnt jishft jishftc jisign jmax0 jmax1 jmin0 jmin1 jmod jnint "
       "jnot jzext kiabs kiand kibclr kibits kibset kidim kidint kidnnt "
       "kieor kifix kind kint kior kishft kishftc kisign kmax0 kmax1 "
       "kmin0 kmin1 kmod knint knot kzext lbound leadz len len_trim "
       "lenlge lge lgt lle llt log log10 logical lshift malloc matmul "
       "max max0 max1 maxexponent maxloc maxval merge min min0 min1 "
       "minexponent minloc minval mod modulo mvbits nearest nint not "
       "nworkers number_of_processors pack popcnt poppar precision "
       "present product radix random random_number random_seed range real "
       "repeat reshape rrspacing rshift scale scan secnds "
       "selected_int_kind selected_real_kind set_exponent shape sign sin "
       "sind sinh size sizeof sngl snglq spacing spread sqrt sum "
       "system_clock tan tand tanh tiny transfer transpose trim ubound "
       "unpack verify");

// HTML
wxChar* HtmlWordlist1 =
    _T("a abbr acronym address applet area b base basefont bdo big "
       "blockquote body br button caption center cite code col colgroup "
       "dd del dfn dir div dl dt em fieldset font form frame frameset h1 "
       "h2 h3 h4 h5 h6 head hr html i iframe img input ins isindex kbd "
       "label legend li link map menu meta noframes noscript object ol "
       "optgroup option p param pre q s samp script select small span "
       "strike strong style sub sup table tbody td textarea tfoot th "
       "thead title tr tt u ul var xml xmlns");
wxChar* HtmlWordlist2 =
    _T("abbr accept-charset accept accesskey action align alink alt "
       "archive axis background bgcolor border cellpadding cellspacing "
       "char charoff charset checked cite class classid clear codebase "
       "codetype color cols colspan compact content coords data datafld "
       "dataformatas datapagesize datasrc datetime declare defer dir "
       "disabled enctype event face for frame frameborder headers height "
       "href hreflang hspace http-equiv id ismap label lang language "
       "leftmargin link longdesc marginwidth marginheight maxlength media "
       "method multiple name nohref noresize noshade nowrap object onblur "
       "onchange onclick ondblclick onfocus onkeydown onkeypress onkeyup "
       "onload onmousedown onmousemove onmouseover onmouseout onmouseup "
       "onreset onselect onsubmit onunload profile prompt readonly rel "
       "rev rows rowspan rules scheme scope selected shape size span src "
       "standby start style summary tabindex target text title topmargin "
       "type usemap valign value valuetype version vlink vspace width "
       "text password checkbox radio submit reset file hidden image");

// IDL
wxChar* IdlWordlist1 =
    _T("aggregatable allocate appobject arrays async async_uuid "
       "uto_handle bindable boolean broadcast byte byte_count call_as "
       "callback char coclass code comm_status const context_handle "
       "context_handle_noserialize context_handle_serialize control "
       "cpp_quote custom decode default defaultbind defaultcollelem "
       "defaultvalue defaultvtable dispinterface displaybind dllname "
       "double dual enable_allocate encode endpoint entry enum "
       "error_status_t explicit_handle fault_status first_is float "
       "handle_t heap helpcontext helpfile helpstring helpstringcontext "
       "helpstringdll hidden hyper id idempotent ignore iid_as "
       "iid_is immediatebind implicit_handle import importlib in include "
       "in_line int __int64 __int3264 interface last_is lcid length_is "
       "library licensed local long max_is maybe message methods "
       "midl_pragma midl_user_allocate midl_user_free min_is module "
       "ms_union ncacn_at_dsp ncacn_dnet_nsp ncacn_http ncacn_ip_tcp "
       "ncacn_nb_ipx ncacn_nb_nb ncacn_nb_tcp ncacn_np ncacn_spx "
       "ncacn_vns_spp ncadg_ip_udp ncadg_ipx ncadg_mq ncalrpc nocode "
       "nonbrowsable noncreatable nonextensible notify object odl "
       "oleautomation optimize optional out out_of_line pipe "
       "pointer_default pragma properties propget propput propputref ptr "
       "public range readonly ref represent_as requestedit restricted "
       "retval shape short signed size_is small source "
       "strict_context_handle string struct switch switch_is switch_type "
       "transmit_as typedef uidefault union unique unsigned user_marshal "
       "usesgetlasterror uuid v1_enum vararg version void wchar_t "
       "wire_marshal");

// Java
wxChar* JavaWordlist1 =
    _T("abstract assert boolean break byte case catch char class const "
       "continue default do double else extends final finally float for "
       "future generic goto if implements import inner instanceof int "
       "interface long native new null outer package private protected "
       "public rest return short static super switch synchronized this "
       "throw throws transient try var void volatile while");

// Javascript
wxChar* JavascriptWordlist1 =
    _T("abstract boolean break byte case catch char class const continue "
       "debugger default delete do double else enum export extends final "
       "finally float for function goto if implements import in "
       "instanceof int interface long native new package private "
       "protected public return short static super switch synchronized "
       "this throw throws transient try typeof var void volatile while "
       "with");

// Latex

// Lisp
wxChar* LispWordlist1 =
    _T("not defun + - * / = < > <= >= princ eval apply funcall quote "
       "identity function complement backquote lambda set setq setf defun "
       "defmacro gensym make symbol intern symbol name symbol value "
       "symbol plist get getf putprop remprop hash make array aref car "
       "cdr caar cadr cdar cddr caaar caadr cadar caddr cdaar cdadr cddar "
       "cdddr caaaar caaadr caadar caaddr cadaar cadadr caddar cadddr "
       "cdaaar cdaadr cdadar cdaddr cddaar cddadr cdddar cddddr cons list "
       "append reverse last nth nthcdr member assoc subst sublis nsubst "
       "nsublis remove length list length mapc mapcar mapl maplist mapcan "
       "mapcon rplaca rplacd nconc delete atom symbolp numberp boundp "
       "null listp consp minusp zerop plusp evenp oddp eq eql equal cond "
       "case and or let l if prog prog1 prog2 progn go return do dolist "
       "dotimes catch throw error cerror break continue errset baktrace "
       "evalhook truncate float rem min max abs sin cos tan expt exp sqrt "
       "random logand logior logxor lognot bignums logeqv lognand lognor "
       "logorc2 logtest logbitp logcount integer length nil");

// Lout
wxChar* LoutWordlist1 =
    _T("@OptGall @Filter @FilterIn @FilterOut @FilterErr @FontDef @Family "
       "@Face @Name @Metrics @ExtraMetrics @Mapping @Recode @Common @Rump "
       "@Meld @Insert @OneOf @Next @Plus @Minus @Wide @High @HShift @VShift "
       "@BeginHeaderComponent @EndHeaderComponent @SetHeaderComponent "
       "@ClearHeaderComponent @OneCol @OneRow @HScale @VScale @HCover "
       "@VCover @Scale @KernShrink @HContract @VContract @HLimited @VLimited "
       "@HExpand @VExpand @StartHVSpan @StartHSpan @StartVSpan @HSpan @VSpan "
       "@PAdjust @HAdjust @VAdjust @Rotate @Background @IncludeGraphic "
       "@SysIncludeGraphic @Graphic @LinkSource @LinkDest @URLLink "
       "@PlainGraphic @Verbatim @RawVerbatim @Case @Yield @BackEnd @Char "
       "@Font @Space @YUnit @ZUnit @Break @Underline @SetColour @SetColor "
       "@SetTexture @Outline @Language @CurrLang @CurrFamily @CurrFace "
       "@CurrYUnit @CurrZUnit @LEnv @LClos @LUse @LEO @Open @Use @NotRevealed "
       "@Tagged @Database @SysDatabase @Include @SysInclude "
       "@IncludeGraphicRepeated @PrependGraphic @SysIncludeGraphicRepeated "
       "@SysPrependGraphic @Target @Null @PageLabel @Galley @ForceGalley "
       "@LInput @Split @Tag @Key @Optimize @Merge @Enclose @Begin @End "
       "@Moment @Second @Minute @Hour @Day @Month @Year @Century @WeekDay "
       "@YearDay @DaylightSaving @@A @@B @@C @@D @@E @@V");
wxChar* LoutWordlist2 =
    _T("&&& && & ^// ^/ ^|| ^| ^& // / || |");
wxChar* LoutWordlist3 =
    _T("def langdef force horizontally into extend import export precedence "
       "associativity left right body macro named compulsory following "
       "preceding foll_or_prec now");

// Lua
wxChar* LuaWordlist1 =
    _T("and break do else elseif end false for function if "
       "in local nil not or repeat return then true until while");

wxChar* LuaWordlist2 =
    _T("_VERSION assert collectgarbage dofile error gcinfo loadfile loadstring "
       "print tonumber tostring type unpack ")
    _T("_G getfenv getmetatable ipairs loadlib next pairs pcall rawegal rawget "
       "rawset require setfenv setmetatable xpcall string table math coroutine "
       "io os debug");

// lua 4
//    _T("_ALERT _ERRORMESSAGE _INPUT _PROMPT _OUTPUT _STDERR _STDIN _STDOUT "
//       "call dostring foreach foreachi getn globals newtype rawget rawset "
//       "require sort tinsert tremove")
// old lua 4
//    _T("ALERT _ERRORMESSAGE _INPUT _PROMPT _OUTPUT _STDERR _STDIN _STDOUT "
//       "_VERSION assert call collectgarbage dofile dostring error foreach "
//       "foreachi gcinfo getn globals loadfile loadstring newtype print "
//       "rawget rawset require sort tonumber tostring tinsert tremove type "
//       "unpack");

wxChar* LuaWordlist3 =
    _T("string.byte string.char string.dump string.find string.len "
       "string.lower string.rep string.sub string.upper string.format "
       "string.gfind string.gsub table.concat table.foreach table.foreachi "
       "table.getn table.sort table.insert table.remove table.setn math.abs "
       "math.acos math.asin math.atan math.atan2 math.ceil math.cos math.deg "
       "math.exp math.floor math.frexp math.ldexp math.log math.log10 math.max "
       "math.min math.mod math.pi math.rad math.random math.randomseed "
       "math.sin math.sqrt math.tan");

// lua 4
//    _T("abs acos asin atan atan2 ceil cos deg exp floor format frexp gsub "
//       "ldexp log log10 max min mod rad random randomseed sin sqrt strbyte "
//       "strchar strfind strlen strlower strrep strsub strupper tan");

wxChar* LuaWordlist4 =
    _T("coroutine.create coroutine.resume coroutine.status coroutine.wrap "
       "coroutine.yield io.close io.flush io.input io.lines io.open io.output "
       "io.read io.tmpfile io.type io.write io.stdin io.stdout io.stderr "
       "os.clock os.date os.difftime os.execute os.exit os.getenv os.remove "
       "os.rename os.setlocale os.time os.tmpname");

// lua 4
//    _T("openfile closefile readfrom writeto appendto remove rename flush seek "
//       "tmpfile tmpname read write clock date difftime execute exit getenv "
//       "setlocale time");

// Makefile

// MatLab
wxChar* MatLabWordlist1 =
    _T("break case catch continue else elseif end for function global if "
       "otherwise persistent return switch try while");

// MMIX Assembler
wxChar* MmixalWordlist1 =
    _T("2ADDU 4ADDU 8ADDU 16ADDU ADD ADDU AND ANDNH ANDNL ANDNMH ANDNML "
       "BDIF BEV BN BNN BNP BNZ BOD BP BSPEC BYTE BZ CMP CMPU CSEV CSN "
       "CSNN CSNP CSNZ CSOD CSP CSWAP CSZ DIV DIVU ESPEC EXPR FADD FCMP "
       "FCMPE FDIV FEQL FEQLE FIX FIXU FLOT FLOTU FMUL FREM FSQRT FSUB "
       "FUN FUNE GET GETA GO GREG I_BIT INCH INCL INCMH INCML IS JMP LDA "
       "LDB LDBU LDHT LDO LDOU LDSF LDT LDTU LDUNC LDVTS LDW LDWU LOC "
       "LOCAL MOR MUL MULU MUX MXOR NAND NEG NEGU NNIX NOR NXOR O_BIT "
       "OCTA ODIF OR ORH ORL ORMH ORML ORN PBEV PBN PBNN PBNP PBNZ PBOD "
       "PBP PBZ POP PREFIX PREGO PRELD PREST PUSHGO PUSHJ PUT RESUME SAVE "
       "SET SETH SETL SETMH SETML SFLOT SFLOTU SL SLU SR SRU STB STBU "
       "STCO STHT STO STOU STSF STT STTU STUNC STW STWU SUB SUBU SWYM "
       "SYNC SYNCD TDIF TETRA TRAP TRIP UNSAVE WDIF WYDEXOR ZSEV ZSN ZSNN "
       "ZSNP ZSNZ ZSOD ZSP ZSZ");

wxChar* MmixalWordlist2 =
    _T("rA rB rC rD rE rF rG rH rI rJ rK rL rM rN rO rP rQ rR rS rT rU rV "
       "rW rX rY rZ rBB rTT rWW rXX rYY rZZ");

wxChar* MmixalWordlist3 =
    _T("@ Text_Segment Data_Segment Pool_Segment Stack_Segment "
       "StdErr StdIn StdOut Fopen Fclose Fread Fwrite Fgets Fputs Fgetws "
       "Fputws Ftell Fseek TextRead TextWrite BinaryRead BinaryWrite "
       "BinaryReadWrite");

// NNCron
wxChar* NNCronWordlist1 =
    _T("AGAIN ALLOT AND Action BEGIN CASE COMPARE CONSTANT CREATE DO Days "
       "ELSE ENDCASE ENDOF EVAL-SUBST EVALUATE FALSE Hours I IF LEAVE "
       "LOOP Minutes Months NOT OF OFF ON OR PAD REPEAT Rule SET THEN "
       "TRUE Time UNTIL VALUE VARIABLE WHILE WeekDays Years");
wxChar* NNCronWordlist2 =
    _T("</JScript> </SCRIPT> </VBScript> <JScript> <VBScript> ACCESS-DATE "
       "BEEP CALL_DIAL CALL_HANGUP CHAR CLIPBOARD CONSOLE CREATION-DATE "
       "CUR-DATE DATE- DATE-INTERVAL DELAY DIAL DIR-CREATE DIR-DELETE "
       "DIR-EMPTY DIR-SIZE Day@ Domain ERR-MSG EXIST FILE-ACCESS-DATE "
       "FILE-APPEND FILE-COPY FILE-CREATE FILE-CREATION-DATE FILE-CROP "
       "FILE-DATE FILE-DELETE FILE-EMPTY FILE-EXIST FILE-MOVE FILE-RENAME "
       "FILE-SIZE FILE-WRITE FILE-WRITE-DATE FOR-CHILD-WINDOWS FOR-FILES "
       "FOR-WINDOWS FREE-SPACE GET-CUR-TIME GET-REG GET-VER GetTickCount "
       "HANGUP HIDE-ICON HINT HINT-OFF HINT-POS HINT-SIZE HINTW "
       "HOST-EXIST Hour@ IDLE INTERVAL IS-ARCHIVE IS-DIR IS-HIDDEN "
       "IS-READONLY IS-SYSTEM KILL LAUNCH LOG LOGGEDON LOGOFF LogonBatch "
       "LogonInteractive LogonNetwork MOUSE-LBCLK MOUSE-LBDCLK MOUSE-LBDN "
       "MOUSE-LBUP MOUSE-MOVE MOUSE-MOVER MOUSE-MOVEW MOUSE-RBCLK "
       "MOUSE-RBDCLK MOUSE-RBDN MOUSE-RBUP MSG Min@ Mon@ "
       "MonitorResponseTime NHOST-EXIST No ONLINE PAUSE PLAY-SOUND "
       "PLAY-SOUNDW POP3-CHECK POWEROFF PROC-EXIST PROC-TIME PURGE-OLD "
       "PURGE-OLDA PURGE-OLDW Password QSTART-APP QSTART-APPW QUERY QUIT "
       "RASDomain RASError RASPassword RASPhone RASSecPassword RASUser "
       "RE-ALL RE-MATCH REBOOT REG-DELETE-KEY REG-DELETE-VALUE REG-DWORD "
       "REG-SZ REMINDER RUN SEND-KEYS SEND-KEYS-DELAY SHOW-ICON SHUTDOWN "
       "START-APP START-APPW START-QUIT START-TIME Sec@ SecPassword THINT "
       "THINTW TimeSec@ TMSG TQUERY User WDay@ WIN-ACTIVATE WIN-ACTIVE "
       "WIN-CLICK WIN-CLOSE WIN-EXIST WIN-HIDE WIN-HWND WIN-MAXIMIZE "
       "WIN-MINIMIZE WIN-MOVE WIN-MOVER WIN-RESTORE WIN-SEND-KEYS "
       "WIN-SHOW WIN-TERMINATE WIN-TOPMOST WIN-VER WIN-WAIT WINAPI "
       "WRITE-DATE WatchClipboard WatchConnect WatchDir WatchDisconnect "
       "WatchDriveInsert WatchDriveRemove WatchFile WatchProc "
       "WatchProcStop WatchWinActivate WatchWinCreate WatchWinDestroy "
       "WatchWindow WinNT Year@ Yes");
wxChar* NNCronWordlist3 =
    _T("ALL AboveNormalPriority AsService BelowNormalPriority FILESONLY "
       "HighPriority IdlePriority LoadProfile NoActive NoDel NoLog "
       "NoRunAs NormalPriority OnceADay OnceAHour OnceAMonth OnceAWeek "
       "RECURSIVE RealtimePriority RunOnce SWHide ShowMaximized "
       "ShowMinimized ShowNoActivate ShowNormal StartIn StartPos "
       "StartSize TODEPTH WATCH-CHANGE-ATTRIBUTES WATCH-CHANGE-DIR-NAME "
       "WATCH-CHANGE-FILE-NAME WATCH-CHANGE-LAST-WRITE "
       "WATCH-CHANGE-SECURITY WATCH-CHANGE-SIZE WaitFor WatchSubtree "
       "WithoutProfile");

// NSIS
wxChar* NSISWordlist1 =
    _T("What Abort AddSize AllowRootDirInstall AutoCloseWindow BGGradient "
       "BrandingText BringToFront CRCCheck Call CallInstDLL Caption "
       "ClearErrors CompletedText ComponentText CopyFiles CreateDirectory "
       "CreateShortCut Delete DeleteINISec DeleteINIStr DeleteRegKey "
       "DeleteRegValue DetailPrint DetailsButtonText DirShow DirText "
       "DisabledBitmap EnabledBitmap EnumRegKey EnumRegValue Exch Exec "
       "ExecShell ExecWait ExpandEnvStrings File FileClose FileErrorText "
       "FileOpen FileRead FileReadByte FileSeek FileWrite FileWriteByte "
       "FindClose FindFirst FindNext FindWindow Function FunctionEnd "
       "GetCurrentAddress GetDLLVersionLocal GetDllVersion GetFileTime "
       "GetFileTimeLocal GetFullPathName GetFunctionAddress GetLabelAddress "
       "GetTempFileName Goto HideWindow Icon IfErrors IfFileExists "
       "IfRebootFlag InstProgressFlags InstType InstallButtonText "
       "InstallColors InstallDir InstallDirRegKey IntCmp IntCmpU IntFmt "
       "IntOp IsWindow LicenseData LicenseText MessageBox MiscButtonText "
       "Name OutFile Pop Push Quit RMDir ReadEnvStr ReadINIStr ReadRegDword "
       "ReadRegStr Reboot RegDLL Rename Return SearchPath Section "
       "SectionDivider SectionEnd SectionIn SendMessage SetAutoClose "
       "SetCompress SetDatablockOptimize SetDateSave SetDetailsPrint "
       "SetDetailsView SetErrors SetFileAttributes SetOutPath SetOverwrite "
       "SetRebootFlag ShowInstDetails ShowUninstDetails SilentInstall "
       "SilentUnInstall Sleep SpaceTexts StrCmp StrCpy StrLen SubCaption "
       "UnRegDLL UninstallButtonText UninstallCaption UninstallEXEName "
       "UninstallIcon UninstallSubCaption UninstallText WindowIcon "
       "WriteINIStr WriteRegBin WriteRegDword WriteRegExpandStr "
       "WriteRegStr WriteUninstaller SectionGetFlags SectionSetFlags "
       "SectionSetText SectionGetText LogText LogSet CreateFont "
       "SetShellVarContext SetStaticBkColor SetBrandingImage PluginDir "
       "SubSectionEnd SubSection CheckBitmap ChangeUI SetFont "
       "AddBrandingImage XPStyle LangString !define !undef !ifdef !ifndef "
       "!endif !else !macro !echo !warning !error !verbose !macroend "
       "!insertmacro !system !include !cd !packhdr");
wxChar* NSISWordlist2 =
    _T("$0 $1 $2 $3 $4 $5 $6 $7 $8 $9 $R0 $R1 $R2 $R3 $R4 $R5 $R6 $R7 $R8 "
       "$R9 $CMDLINE $DESKTOP $EXEDIR $HWNDPARENT $INSTDIR $OUTDIR "
       "$PROGRAMFILES ${NSISDIR} $\n $\r $QUICKLAUNCH $SMPROGRAMS $SMSTARTUP "
       "$STARTMENU $SYSDIR $TEMP $WINDIR");
wxChar* NSISWordlist3 =
    _T("ARCHIVE FILE_ATTRIBUTE_ARCHIVE FILE_ATTRIBUTE_HIDDEN "
       "FILE_ATTRIBUTE_NORMAL FILE_ATTRIBUTE_OFFLINE FILE_ATTRIBUTE_READONLY "
       "FILE_ATTRIBUTE_SYSTEM FILE_ATTRIBUTE_TEMPORARY HIDDEN HKCC HKCR HKCU "
       "HKDD HKEY_CLASSES_ROOT HKEY_CURRENT_CONFIG HKEY_CURRENT_USER "
       "HKEY_DYN_DATA HKEY_LOCAL_MACHINE HKEY_PERFORMANCE_DATA HKEY_USERS "
       "HKLM HKPD HKU IDABORT IDCANCEL IDIGNORE IDNO IDOK IDRETRY IDYES "
       "MB_ABORTRETRYIGNORE MB_DEFBUTTON1 MB_DEFBUTTON2 MB_DEFBUTTON3 "
       "MB_DEFBUTTON4 MB_ICONEXCLAMATION MB_ICONINFORMATION MB_ICONQUESTION "
       "MB_ICONSTOP MB_OK MB_OKCANCEL MB_RETRYCANCEL MB_RIGHT "
       "MB_SETFOREGROUND MB_TOPMOST MB_YESNO MB_YESNOCANCEL NORMAL OFFLINE "
       "READONLY SW_SHOWMAXIMIZED SW_SHOWMINIMIZED SW_SHOWNORMAL SYSTEM "
       "TEMPORARY auto colored false force hide ifnewer nevershow normal off "
       "on show silent silentlog smooth true try");
wxChar* NSISWordlist4 =
    _T("MyFunction MySomethingElse");

// Pascal
wxChar* PascalWordlist1 =
    _T("program const type var begin end array set packed record string "
       "if then else while for to downto do with repeat until case of "
       "goto exit label procedure function nil file and or not xor div "
       "mod unit uses implementation interface external asm inline object "
       "constructor destructor virtual far assembler near inherited "
       "stdcall cdecl library export exports end. class ansistring raise "
       "try except on index name finally resourcestring false true "
       "initialization finalization override overload");

// Perl
wxChar* PerlWordlist1 =
    _T("NULL __FILE__ __LINE__ __PACKAGE__ __DATA__ __END__ AUTOLOAD "
       "BEGIN CORE DESTROY END EQ GE GT INIT LE LT NE CHECK abs accept "
       "alarm and atan2 bind binmode bless caller chdir chmod chomp chop "
       "chown chr chroot close closedir cmp connect continue cos crypt "
       "dbmclose dbmopen defined delete die do dump each else elsif "
       "endgrent endhostent endnetent endprotoent endpwent endservent eof "
       "eq eval exec exists exit exp fcntl fileno flock for foreach fork "
       "format formline ge getc getgrent getgrgid getgrnam gethostbyaddr "
       "gethostbyname gethostent getlogin getnetbyaddr getnetbyname "
       "getnetent getpeername getpgrp getppid getpriority getprotobyname "
       "getprotobynumber getprotoent getpwent getpwnam getpwuid "
       "getservbyname getservbyport getservent getsockname getsockopt "
       "glob gmtime goto grep gt hex if index int ioctl join keys kill "
       "last lc lcfirst le length link listen local localtime lock log "
       "lstat lt m map mkdir msgctl msgget msgrcv msgsnd my ne next no "
       "not oct open opendir or ord our pack package pipe pop pos print "
       "printf prototype push q qq qr quotemeta qu qw qx rand read "
       "readdir readline readlink readpipe recv redo ref rename require "
       "reset return reverse rewinddir rindex rmdir s scalar seek "
       "seekdir select semctl semget semop send setgrent sethostent "
       "setnetent setpgrp setpriority setprotoent setpwent setservent "
       "setsockopt shift shmctl shmget shmread shmwrite shutdown sin "
       "sleep socket socketpair sort splice split sprintf sqrt srand "
       "stat study sub substr symlink syscall sysopen sysread sysseek "
       "system syswrite tell telldir tie tied time times tr truncate uc "
       "ucfirst umask undef unless unlink unpack unshift untie until use "
       "utime values vec wait waitpid wantarray warn while write x xor "
       "y");

// PHP
wxChar* PhpWordlist1 =
    _T("a abbr acronym address applet area b base basefont bdo big "
       "blockquote body br button caption center cite code col colgroup "
       "dd del dfn dir div dl dt em fieldset font form frame frameset h1 "
       "h2 h3 h4 h5 h6 head hr html i iframe img input ins isindex kbd "
       "label legend li link map menu meta noframes noscript object ol "
       "optgroup option p param pre q s samp script select small span "
       "strike strong style sub sup table tbody td textarea tfoot th "
       "thead title tr tt u ul var xml xmlns");
wxChar* PhpWordlist2 =
    _T("abbr accept-charset accept accesskey action align alink alt "
       "archive axis background bgcolor border cellpadding cellspacing "
       "char charoff charset checked cite class classid clear codebase "
       "codetype color cols colspan compact content coords data datafld "
       "dataformatas datapagesize datasrc datetime declare defer dir "
       "disabled enctype event face for frame frameborder headers height "
       "href hreflang hspace http-equiv id ismap label lang language "
       "leftmargin link longdesc marginwidth marginheight maxlength media "
       "method multiple name nohref noresize noshade nowrap object onblur "
       "onchange onclick ondblclick onfocus onkeydown onkeypress onkeyup "
       "onload onmousedown onmousemove onmouseover onmouseout onmouseup "
       "onreset onselect onsubmit onunload profile prompt readonly rel "
       "rev rows rowspan rules scheme scope selected shape size span src "
       "standby start style summary tabindex target text title topmargin "
       "type usemap valign value valuetype version vlink vspace width "
       "text password checkbox radio submit reset file hidden image");

// PL-SQL
wxChar* PLSqlWordlist1 =
    _T("all alter and any array as asc at authid avg begin between binary_integer "
       "body boolean bulk by char char_base check close cluster collect comment "
       "commit compress connect constant create current currval cursor date day "
       "declare decimal default delete desc distinct do drop else elsif end "
       "exception exclusive execute exists exit extends false fetch float for "
       "forall from function goto group having heap hour if immediate in index "
       "indicator insert integer interface intersect interval into is isolation "
       "java level like limited lock long loop max min minus minute mlslabel mod "
       "mode month natural naturaln new nextval nocopy not nowait null number "
       "number_base ocirowid of on opaque open operator option or order "
       "organization others out package partition pctfree pls_integer positive "
       "positiven pragma prior private procedure public raise range raw real record "
       "ref release return reverse rollback row rowid rownum rowtype savepoint "
       "second select separate set share smallint space sql sqlcode sqlerrm start "
       "stddev subtype successful sum synonym sysdate table then time timestamp to "
       "trigger true type uid union unique update use user validate values varchar "
       "varchar2 variance view when whenever where while with work write year zone");

// POV-Ray
wxChar* PovrayWordlist1 =
    _T("declare local include undef fopen fclose read write default version "
       "case range break debug error warning if ifdef ifndef switch while "
       "macro else end");
wxChar* PovrayWordlist2 =
    _T("camera light_source light_group object blob sphere cylinder box cone "
       "sor height_field julia_fractal lathe prism sphere_sweep superellipsoid "
       "text torus bicubic_patch disc mesh mesh2 polygon triangle "
       "smooth_triangle plane poly cubic quartic quadric isosurface parametric "
       "union intersection difference merge function array spline "
       "vertex_vectors normal_vectors uv_vectors face_indices normal_indices "
       "uv_indices texture texture_list interior_texture texture_map "
       "material_map image_map color_map colour_map pigment_map normal_map "
       "slope_map bump_map density_map pigment normal material interior finish "
       "reflection irid slope pigment_pattern image_pattern warp media "
       "scattering density background fog sky_sphere rainbow global_settings "
       "radiosity photons pattern transform looks_like projected_through "
       "contained_by clipped_by bounded_by");
wxChar* PovrayWordlist3 =
    _T("linear_spline quadratic_spline cubic_spline natural_spline "
       "bezier_spline b_spline read write append inverse open perspective "
       "orthographic fisheye ultra_wide_angle omnimax panoramic spherical "
       "spotlight jitter circular orient media_attenuation media_interaction "
       "shadowless parallel refraction collect pass_through global_lights "
       "hierarchy sturm smooth gif tga iff pot png pgm ppm jpeg tiff sys "
       "ttf quaternion hypercomplex linear_sweep conic_sweep type "
       "all_intersections split_union cutaway_textures no_shadow no_image "
       "no_reflection double_illuminate hollow uv_mapping all use_index "
       "use_color use_colour no_bump_scale conserve_energy fresnel average "
       "agate boxed bozo bumps cells crackle cylindrical density_file dents "
       "facets granite leopard marble onion planar quilted radial ripples "
       "spotted waves wood wrinkles solid use_alpha interpolate magnet "
       "noise_generator toroidal ramp_wave triangle_wave sine_wave "
       "scallop_wave cubic_wave poly_wave once map_type method fog_type "
       "hf_gray_16 charset ascii utf8 rotate scale translate matrix location "
       "right up direction sky angle look_at aperture blur_samples "
       "focal_point confidence variance radius falloff tightness point_at "
       "area_light adaptive fade_distance fade_power threshold strength "
       "water_level tolerance max_iteration precision slice u_steps v_steps "
       "flatness inside_vector accuracy max_gradient evaluate max_trace "
       "precompute target ior dispersion dispersion_samples caustics color "
       "colour rgb rgbf rgbt rgbft red green blue filter transmit gray hf "
       "fade_color fade_colour quick_color quick_colour brick checker hexagon "
       "brick_size mortar bump_size ambient diffuse brilliance crand phong "
       "phong_size metallic specular roughness reflection_exponent exponent "
       "thickness gradient spiral1 spiral2 agate_turb form metric offset df3 "
       "coords size mandel exterior julia control0 control1 altitude "
       "turbulence octaves omega lambda repeat flip black-hole orientation "
       "dist_exp major_radius frequency phase intervals samples ratio "
       "absorption emission aa_threshold aa_level eccentricity extinction "
       "distance turb_depth fog_offset fog_alt width arc_angle falloff_angle "
       "adc_bailout ambient_light assumed_gamma irid_wavelength "
       "number_of_waves always_sample brigthness count error_bound "
       "gray_threshold load_file low_error_factor max_sample minimum_reuse "
       "nearest_count pretrace_end pretrace_start recursion_limit save_file "
       "spacing gather max_trace_level autostop expand_thresholds");
wxChar* PovrayWordlist4 =
    _T("x y z t u v yes no true false on off clock clock_delta clock_on "
       "final_clock final_frame frame_number image_height image_width "
       "initial_clock initial_frame pi version");
wxChar* PovrayWordlist5 =
    _T("abs acos acosh asc asin asinh atan atanh atan2 ceil cos cosh defined "
       "degrees dimensions dimension_size div exp file_exists floor inside "
       "int ln log max min mod pow prod radians rand seed select sin sinh "
       "sqrt strcmp strlen sum tan tanh val vdot vlength min_extent "
       "max_extent trace vaxis_rotate vcross vrotate vnormalize vturbulence "
       "chr concat str strlwr strupr substr vstr sqr cube reciprocal pwr");

// Properties

// PostScript
wxChar* PSWordlist1 =
    _T("$error = == FontDirectory StandardEncoding UserObjects abs add "
       "aload anchorsearch and arc arcn arcto array ashow astore atan "
       "awidthshow begin bind bitshift bytesavailable cachestatus ceiling "
       "charpath clear cleardictstack cleartomark clip clippath closefile "
       "closepath concat concatmatrix copy copypage cos count countdictstack "
       "countexecstack counttomark currentcmykcolor currentcolorspace "
       "currentdash currentdict currentfile currentflat currentfont "
       "currentgray currenthsbcolor currentlinecap currentlinejoin "
       "currentlinewidth currentmatrix currentmiterlimit currentpagedevice "
       "currentpoint currentrgbcolor currentscreen currenttransfer cvi cvlit "
       "cvn cvr cvrs cvs cvx def defaultmatrix definefont dict dictstack div "
       "dtransform dup echo end eoclip eofill eq erasepage errordict exch "
       "exec execstack executeonly executive exit exp false file fill "
       "findfont flattenpath floor flush flushfile for forall ge get "
       "getinterval grestore grestoreall gsave gt idetmatrix idiv "
       "idtransform if ifelse image imagemask index initclip initgraphics "
       "initmatrix inustroke invertmatrix itransform known kshow le length "
       "lineto ln load log loop lt makefont mark matrix maxlength mod moveto "
       "mul ne neg newpath noaccess nor not null nulldevice or pathbbox "
       "pathforall pop print prompt pstack put putinterval quit rand rcheck "
       "rcurveto read readhexstring readline readonly readstring rectstroke "
       "repeat resetfile restore reversepath rlineto rmoveto roll rotate "
       "round rrand run save scale scalefont search setblackgeneration "
       "setcachedevice setcachelimit setcharwidth setcolorscreen "
       "setcolortransfer setdash setflat setfont setgray sethsbcolor "
       "setlinecap setlinejoin setlinewidth setmatrix setmiterlimit "
       "setpagedevice setrgbcolor setscreen settransfer setvmthreshold show "
       "showpage sin sqrt srand stack start status statusdict stop stopped "
       "store string stringwidth stroke strokepath sub systemdict token "
       "token transform translate true truncate type ueofill "
       "undefineresource userdict usertime version vmstatus wcheck where "
       "widthshow write writehexstring writestring xcheck xor");
wxChar* PSWordlist2 =
    _T("GlobalFontDirectory ISOLatin1Encoding SharedFontDirectory UserObject "
       "arct colorimage cshow currentblackgeneration currentcacheparams "
       "currentcmykcolor currentcolor currentcolorrendering "
       "currentcolorscreen currentcolorspace currentcolortransfer "
       "currentdevparams currentglobal currentgstate currenthalftone "
       "currentobjectformat currentoverprint currentpacking "
       "currentpagedevice currentshared currentstrokeadjust "
       "currentsystemparams currentundercolorremoval currentuserparams "
       "defineresource defineuserobject deletefile execform execuserobject "
       "filenameforall fileposition filter findencoding findresource gcheck "
       "globaldict glyphshow gstate ineofill infill instroke inueofill "
       "inufill inustroke languagelevel makepattern packedarray printobject "
       "product realtime rectclip rectfill rectstroke renamefile "
       "resourceforall resourcestatus revision rootfont scheck selectfont "
       "serialnumber setbbox setblackgeneration setcachedevice2 "
       "setcacheparams setcmykcolor setcolor setcolorrendering "
       "setcolorscreen setcolorspace setcolortranfer setdevparams "
       "setfileposition setglobal setgstate sethalftone setobjectformat "
       "setoverprint setpacking setpagedevice setpattern setshared "
       "setstrokeadjust setsystemparams setucacheparams setundercolorremoval "
       "setuserparams setvmthreshold shareddict startjob uappend ucache "
       "ucachestatus ueofill ufill undef undefinefont undefineresource "
       "undefineuserobject upath ustroke ustrokepath vmreclaim writeobject "
       "xshow xyshow yshow");
wxChar* PSWordlist3 =
    _T("cliprestore clipsave composefont currentsmoothness "
       "findcolorrendering setsmoothness shfill");
wxChar* PSWordlist4 =
    _T(".begintransparencygroup .begintransparencymask .bytestring "
       ".charboxpath .currentaccuratecurves .currentblendmode "
       ".currentcurvejoin .currentdashadapt .currentdotlength "
       ".currentfilladjust2 .currentlimitclamp .currentopacityalpha "
       ".currentoverprintmode .currentrasterop .currentshapealpha "
       ".currentsourcetransparent .currenttextknockout "
       ".currenttexturetransparent .dashpath .dicttomark "
       ".discardtransparencygroup .discardtransparencymask "
       ".endtransparencygroup .endtransparencymask .execn .filename "
       ".filename .fileposition .forceput .forceundef .forgetsave "
       ".getbitsrect .getdevice .inittransparencymask .knownget .locksafe "
       ".makeoperator .namestring .oserrno .oserrorstring .peekstring "
       ".rectappend .runandhide .setaccuratecurves .setblendmode "
       ".setcurvejoin .setdashadapt .setdebug .setdefaultmatrix "
       ".setdotlength .setfilladjust2 .setlimitclamp .setmaxlength "
       ".setopacityalpha .setoverprintmode .setrasterop .setsafe "
       ".setshapealpha .setsourcetransparent .settextknockout "
       ".settexturetransparent .stringbreak .stringmatch .tempfile "
       ".type1decrypt .type1encrypt .type1execchar .unread arccos arcsin "
       "copydevice copyscanlines currentdevice finddevice findlibfile "
       "findprotodevice flushpage getdeviceprops getenv makeimagedevice "
       "makewordimagedevice max min putdeviceprops setdevice");

// Python --
wxChar* PythonWordlist1 =
    _T("and assert break class continue def del elif else except exec "
       "finally for from global if import in is lambda None not or pass "
       "print raise return try while yield");

// RC
wxChar* RCWordlist1 =
    _T("ACCELERATORS ALT AUTO3STATE AUTOCHECKBOX AUTORADIOBUTTON BEGIN "
       "BITMAP BLOCK BUTTON CAPTION CHARACTERISTICS CHECKBOX CLASS "
       "COMBOBOX CONTROL CTEXT CURSOR DEFPUSHBUTTON DIALOG DIALOGEX "
       "DISCARDABLE EDITTEXT END EXSTYLE FONT GROUPBOX ICON LANGUAGE "
       "LISTBOX LTEXT MENU MENUEX MENUITEM MESSAGETABLE POPUP PUSHBUTTON "
       "RADIOBUTTON RCDATA RTEXT SCROLLBAR SEPARATOR SHIFT STATE3 "
       "STRINGTABLE STYLE TEXTINCLUDE VALUE VERSION VERSIONINFO VIRTKEY");

// Ruby
wxChar* RubyWordlist1 =
    _T("__FILE__ and def end in or self unless __LINE__ begin defined? "
       "ensure module redo super until BEGIN break do false next rescue "
       "then when END case else for nil retry true while alias class "
       "elsif if not return undef yield");

// Scriptol
wxChar* ScriptolWordlist1 =
    _T("act action alias always and array as bool boolean break by byte "
       "class case catch const constant continue dyn def define dict do "
       "double echo else elsif end enum error false file for float forever "
       "function globak gtk in if ifdef import include int integer java "
       "javax let long match mod nil not natural null number or print "
       "protected public real return redo scan script scriptol sol short "
       "super static step until using var text then this true try void "
       "volatile while when undef zero");

// SQL
wxChar* SqlWordlist1 =
    _T("absolute action add admin after aggregate alias all allocate alter and any "
       "are array as asc assertion at authorization before begin binary bit blob "
       "boolean both breadth by call cascade cascaded case cast catalog char "
       "character check class clob close collate collation column commit completion "
       "connect connection constraint constraints constructor continue corresponding "
       "create cross cube current current_date current_path current_role "
       "current_time current_timestamp current_user cursor cycle data date day "
       "deallocate dec decimal declare default deferrable deferred delete depth "
       "deref desc describe descriptor destroy destructor deterministic dictionary "
       "diagnostics disconnect distinct domain double drop dynamic each else end "
       "end-exec equals escape every except exception exec execute external false "
       "fetch first float for foreign found from free full function general get "
       "global go goto grant group grouping having host hour identity if ignore "
       "immediate in indicator initialize initially inner inout input insert int "
       "integer intersect interval into is isolation iterate join key language "
       "large last lateral leading left less level like limit local localtime "
       "localtimestamp locator map match minute modifies modify module month names "
       "national natural nchar nclob new next no none not null numeric object of "
       "off old on only open operation option or order ordinality out outer output "
       "pad parameter parameters partial path postfix precision prefix preorder "
       "prepare preserve primary prior privileges procedure public read reads real "
       "recursive ref references referencing relative restrict result return returns "
       "revoke right role rollback rollup routine row rows savepoint schema scroll "
       "scope search second section select sequence session session_user set sets "
       "size smallint some| space specific specifictype sql sqlexception sqlstate "
       "sqlwarning start state statement static structure system_user table "
       "temporary terminate than then time timestamp timezone_hour timezone_minute "
       "to trailing transaction translation treat trigger true under union unique "
       "unknown unnest update usage user using value values varchar variable varying "
       "view when whenever where with without work write year zone");

// TCL
wxChar* TclWordlist1 =
    _T("after append array auto_execok auto_import auto_load "
       "auto_load_index auto_qualify beep binary break case catch cd "
       "clock close concat continue dde default echo else elseif encoding "
       "eof error eval exec exit expr fblocked fconfigure fcopy file "
       "fileevent flush for foreach format gets glob global history if "
       "incr info interp join lappend lindex linsert list llength load "
       "lrange lreplace lsearch lsort namespace open package pid "
       "pkg_mkIndex proc puts pwd read regexp regsub rename resource "
       "return scan seek set socket source split string subst switch "
       "tclLog tclMacPkgSearch tclPkgSetup tclPkgUnknown tell time trace "
       "unknown unset update uplevel upvar variable vwait while bell bind "
       "bindtags button canvas checkbutton console destroy entry event "
       "focus font frame grab grid image label listbox menu menubutton "
       "message pack place radiobutton raise scale scrollbar text tk "
       "tkwait toplevel winfo wm tkButtonDown tkButtonEnter "
       "tkButtonInvoke tkButtonLeave tkButtonUp tkCancelRepeat "
       "tkCheckRadioInvoke tkDarken tkEntryAutoScan tkEntryBackspace "
       "tkEntryButton1 tkEntryClosestGap tkEntryInsert tkEntryKeySelect "
       "tkEntryMouseSelect tkEntryNextWord tkEntryPaste "
       "tkEntryPreviousWord tkEntrySeeInsert tkEntrySetCursor "
       "tkEntryTranspose tkEventMotifBindings tkFDGetFileTypes "
       "tkFirstMenu tkFocusGroup_Destroy tkFocusGroup_In tkFocusGroup_Out "
       "tkFocusOK tkListboxAutoScan tkListboxBeginExtend "
       "tkListboxBeginSelect tkListboxBeginToggle tkListboxCancel "
       "tkListboxDataExtend tkListboxExtendUpDown tkListboxMotion "
       "tkListboxSelectAll tkListboxUpDown tkMbButtonUp tkMbEnter "
       "tkMbLeave tkMbMotion tkMbPost tkMenuButtonDown tkMenuDownArrow "
       "tkMenuDup tkMenuEscape tkMenuFind tkMenuFindName tkMenuFirstEntry "
       "tkMenuInvoke tkMenuLeave tkMenuLeftArrow tkMenuMotion "
       "tkMenuNextEntry tkMenuNextMenu tkMenuRightArrow tkMenuUnpost "
       "tkMenuUpArrow tkMessageBox tkPostOverPoint tkRecolorTree "
       "tkRestoreOldGrab tkSaveGrabInfo tkScaleActivate "
       "tkScaleButton2Down tkScaleButtonDown tkScaleControlPress "
       "tkScaleDrag tkScaleEndDrag tkScaleIncrement tkScreenChanged "
       "tkScrollButton2Down tkScrollButtonDown tkScrollButtonUp "
       "tkScrollByPages tkScrollByUnits tkScrollDrag tkScrollEndDrag "
       "tkScrollSelect tkScrollStartDrag tkScrollToPos tkScrollTopBottom "
       "tkTabToWindow tkTearOffMenu tkTextAutoScan tkTextButton1 "
       "tkTextClosestGap tkTextInsert tkTextKeyExtend tkTextKeySelect "
       "tkTextNextPara tkTextNextPos tkTextNextWord tkTextPaste "
       "tkTextPrevPara tkTextPrevPos tkTextResetAnchor tkTextScrollPages "
       "tkTextSelectTo tkTextSetCursor tkTextTranspose tkTextUpDownLine "
       "tkTraverseToMenu tkTraverseWithinMenu tk_bisque "
       "tk_chooseColor tk_dialog tk_focusFollowsMouse tk_focusNext "
       "tk_focusPrev tk_getOpenFile tk_getSaveFile tk_messageBox "
       "tk_optionMenu tk_popup tk_setPalette tk_textCopy tk_textCut "
       "tk_textPaste");

// Text

// Visual Basic
wxChar* VbWordlist1 =
    _T("addhandler addressof andalso alias and ansi as assembly auto "
       "boolean byref byte byval call case catch cbool cbyte cchar cdate "
       "cdec cdbl char cint class clng cobj const cshort csng cstr ctype "
       "date decimal declare default delegate dim do double each else "
       "elseif end enum erase error event exit false finally for friend "
       "function get gettype goto  handles if implements imports in "
       "inherits integer interface is let lib like long loop me mod "
       "module mustinherit mustoverride mybase myclass namespace new next "
       "not nothing notinheritable notoverridable object on option "
       "optional or orelse overloads overridable overrides paramarray "
       "preserve private property protected public raiseevent readonly "
       "redim rem removehandler resume return select set shadows shared "
       "short single static step stop string structure sub synclock then "
       "throw to true try typeof unicode until variant when while with "
       "withevents writeonly xor");

// VB-Script
wxChar* VbsWordlist1 =
    _T("and begin case call continue do each else elseif end erase error "
       "event exit false for function get gosub goto if implement in load "
       "loop lset me mid new next not nothing on or property raiseevent "
       "rem resume return rset select set stop sub then to true unload "
       "until wend while with withevents attribute alias as boolean byref "
       "byte byval const compare currency date declare dim double enum "
       "explicit friend global integer let lib long module object option "
       "optional preserve private property public redim single static "
       "string type variant");

// XML

#define STE_LexerWords_(a,b) { a, b }

#define STELexerWords_ADA_COUNT 1
STE_LexerWords STELexerWords_ADA[] = { STE_LexerWords_(1, AdaWordlist1) };
#define STELexerWords_CONF_COUNT 2
STE_LexerWords STELexerWords_CONF[] = { STE_LexerWords_(1, ApacheWordlist1),
                                        STE_LexerWords_(1, ApacheWordlist2) };
#define STELexerWords_ASM_COUNT 5
STE_LexerWords STELexerWords_ASM[] = { STE_LexerWords_(1, AsmWordlist1),
                                       STE_LexerWords_(1, AsmWordlist2),
                                       STE_LexerWords_(1, AsmWordlist3),
                                       STE_LexerWords_(1, AsmWordlist4),
                                       STE_LexerWords_(1, AsmWordlist5) };
#define STELexerWords_ASP_COUNT 2
STE_LexerWords STELexerWords_ASP[] = { STE_LexerWords_(1, AspWordlist1),
                                       STE_LexerWords_(1, AspWordlist2) };
#define STELexerWords_AVE_COUNT 1
STE_LexerWords STELexerWords_AVE[] = { STE_LexerWords_(1, AveWordlist1) };
#define STELexerWords_BAAN_COUNT 1
STE_LexerWords STELexerWords_BAAN[] = { STE_LexerWords_(1, BaanWordlist1) };
#define STELexerWords_BASH_COUNT 1
STE_LexerWords STELexerWords_BASH[] = { STE_LexerWords_(1, BashWordlist1) };
#define STELexerWords_BATCH_COUNT 1
STE_LexerWords STELexerWords_BATCH[] = { STE_LexerWords_(1, BatchWordlist1) };
#define STELexerWords_BULLANT_COUNT 1
STE_LexerWords STELexerWords_BULLANT[] = { STE_LexerWords_(1, BullantWordlist1) };
#define STELexerWords_CPP_COUNT 3
STE_LexerWords STELexerWords_CPP[] = { STE_LexerWords_(1, CppWordlist1),
                                       STE_LexerWords_(1, CppWordlist2),
                                       STE_LexerWords_(1, CppWordlist3) };
#define STELexerWords_CS_COUNT 1
STE_LexerWords STELexerWords_CS[] = { STE_LexerWords_(1, CsWordlist1) };
#define STELexerWords_CSS_COUNT 2
STE_LexerWords STELexerWords_CSS[] = { STE_LexerWords_(1, CssWordlist1),
                                       STE_LexerWords_(1, CssWordlist2) };
#define STELexerWords_EIFFEL_COUNT 1
STE_LexerWords STELexerWords_EIFFEL[] = { STE_LexerWords_(1, EiffelWordlist1) };
#define STELexerWords_ESCRIPT_COUNT 3
STE_LexerWords STELexerWords_ESCRIPT[] = { STE_LexerWords_(1, EscriptWordlist1),
                                           STE_LexerWords_(1, EscriptWordlist2),
                                           STE_LexerWords_(1, EscriptWordlist3) };
#define STELexerWords_FORTRAN_COUNT 2
STE_LexerWords STELexerWords_FORTRAN[] = { STE_LexerWords_(1, FortranWordlist1),
                                           STE_LexerWords_(1, FortranWordlist2) };
#define STELexerWords_HTML_COUNT 2
STE_LexerWords STELexerWords_HTML[] = { STE_LexerWords_(1, HtmlWordlist1),
                                        STE_LexerWords_(1, HtmlWordlist2) };
#define STELexerWords_IDL_COUNT 1
STE_LexerWords STELexerWords_IDL[] = { STE_LexerWords_(1, IdlWordlist1) };
#define STELexerWords_JAVA_COUNT 1
STE_LexerWords STELexerWords_JAVA[] = { STE_LexerWords_(1, JavaWordlist1) };
#define STELexerWords_JAVASCRIPT_COUNT 1
STE_LexerWords STELexerWords_JAVASCRIPT[] = { STE_LexerWords_(1, JavascriptWordlist1) };
#define STELexerWords_LISP_COUNT 1
STE_LexerWords STELexerWords_LISP[] = { STE_LexerWords_(1, LispWordlist1) };
#define STELexerWords_LOUT_COUNT 3
STE_LexerWords STELexerWords_LOUT[] = { STE_LexerWords_(1, LoutWordlist1),
                                        STE_LexerWords_(1, LoutWordlist2),
                                        STE_LexerWords_(1, LoutWordlist3) };
#define STELexerWords_LUA_COUNT 4
STE_LexerWords STELexerWords_LUA[] = { STE_LexerWords_(1, LuaWordlist1),
                                       STE_LexerWords_(1, LuaWordlist2),
                                       STE_LexerWords_(1, LuaWordlist3),
                                       STE_LexerWords_(1, LuaWordlist4) };
#define STELexerWords_MATLAB_COUNT 1
STE_LexerWords STELexerWords_MATLAB[] = { STE_LexerWords_(1, MatLabWordlist1) };
#define STELexerWords_MMIXAL_COUNT 3
STE_LexerWords STELexerWords_MMIXAL[] = { STE_LexerWords_(1, MmixalWordlist1),
                                          STE_LexerWords_(1, MmixalWordlist2),
                                          STE_LexerWords_(1, MmixalWordlist3) };
#define STELexerWords_NNCRONTAB_COUNT 3
STE_LexerWords STELexerWords_NNCRONTAB[] = { STE_LexerWords_(1, NNCronWordlist1),
                                             STE_LexerWords_(1, NNCronWordlist2),
                                             STE_LexerWords_(1, NNCronWordlist3) };
#define STELexerWords_NSIS_COUNT 4
STE_LexerWords STELexerWords_NSIS[] = { STE_LexerWords_(1, NSISWordlist1),
                                        STE_LexerWords_(1, NSISWordlist2),
                                        STE_LexerWords_(1, NSISWordlist3),
                                        STE_LexerWords_(1, NSISWordlist4) };
#define STELexerWords_PASCAL_COUNT 1
STE_LexerWords STELexerWords_PASCAL[] = { STE_LexerWords_(1, PascalWordlist1) };
#define STELexerWords_PERL_COUNT 1
STE_LexerWords STELexerWords_PERL[] = { STE_LexerWords_(1, PerlWordlist1) };
#define STELexerWords_PHP_COUNT 2
STE_LexerWords STELexerWords_PHP[] = { STE_LexerWords_(1, PhpWordlist1),
                                       STE_LexerWords_(1, PhpWordlist2) };
#define STELexerWords_PLSQL_COUNT 1
STE_LexerWords STELexerWords_PLSQL[] = { STE_LexerWords_(1, PLSqlWordlist1) };
#define STELexerWords_POV_COUNT 5
STE_LexerWords STELexerWords_POV[] = { STE_LexerWords_(1, PovrayWordlist1),
                                       STE_LexerWords_(1, PovrayWordlist2),
                                       STE_LexerWords_(1, PovrayWordlist3),
                                       STE_LexerWords_(1, PovrayWordlist4),
                                       STE_LexerWords_(1, PovrayWordlist5) };
#define STELexerWords_PS_COUNT 4
STE_LexerWords STELexerWords_PS[] = { STE_LexerWords_(1, PSWordlist1),
                                      STE_LexerWords_(1, PSWordlist2),
                                      STE_LexerWords_(1, PSWordlist3),
                                      STE_LexerWords_(1, PSWordlist4) };
#define STELexerWords_PYTHON_COUNT 1
STE_LexerWords STELexerWords_PYTHON[] = { STE_LexerWords_(1, PythonWordlist1) };
#define STELexerWords_RC_COUNT 1
STE_LexerWords STELexerWords_RC[] = { STE_LexerWords_(1, RCWordlist1) };
#define STELexerWords_RUBY_COUNT 1
STE_LexerWords STELexerWords_RUBY[] = { STE_LexerWords_(1, RubyWordlist1) };
#define STELexerWords_SCRIPTOL_COUNT 1
STE_LexerWords STELexerWords_SCRIPTOL[] = { STE_LexerWords_(1, ScriptolWordlist1) };
#define STELexerWords_SQL_COUNT 1
STE_LexerWords STELexerWords_SQL[] = { STE_LexerWords_(1, SqlWordlist1) };
#define STELexerWords_TCL_COUNT 1
STE_LexerWords STELexerWords_TCL[] = { STE_LexerWords_(1, TclWordlist1) };
#define STELexerWords_VB_COUNT 1
STE_LexerWords STELexerWords_VB[] = { STE_LexerWords_(1, VbWordlist1) };
#define STELexerWords_VBSCRIPT_COUNT 1
STE_LexerWords STELexerWords_VBSCRIPT[] = { STE_LexerWords_(1, VbsWordlist1) };

//----------------------------------------------------------------------------
// STELexerStyles_XXX are a simple mapping between Scintilla's lexer styles
// and the StyledTextEditorStyles styles. Since Scintilla uses only a few of
// the different state the STE tries to create only 31 of them and map the 
// different lexers to use them. 
//
//----------------------------------------------------------------------------

#define STELexerStyles_TEXT_COUNT 1
int STELexerStyles_TEXT[STELexerStyles_TEXT_COUNT] = {
    STE_STYLE_TEXT
};

#define STELexerStyles_PYTHON_COUNT 14
int STELexerStyles_PYTHON[STELexerStyles_PYTHON_COUNT] = {
    // Lexical states for SCLEX_PYTHON
    STE_STYLE_TEXT,             // wxSTC_P_DEFAULT 0
    STE_STYLE_COMMENTLINE,      // wxSTC_P_COMMENTLINE 1
    STE_STYLE_NUMBER,           // wxSTC_P_NUMBER 2
    STE_STYLE_STRING,           // wxSTC_P_STRING 3
    STE_STYLE_CHARACTER,        // wxSTC_P_CHARACTER 4
    STE_STYLE_WORD1,            // wxSTC_P_WORD 5
    STE_STYLE_TEXT,             // wxSTC_P_TRIPLE 6
    STE_STYLE_TEXT,             // wxSTC_P_TRIPLEDOUBLE 7
    STE_STYLE_TEXT,             // wxSTC_P_CLASSNAME 8
    STE_STYLE_TEXT,             // wxSTC_P_DEFNAME 9
    STE_STYLE_OPERATOR,         // wxSTC_P_OPERATOR 10
    STE_STYLE_IDENTIFIER,       // wxSTC_P_IDENTIFIER 11
    STE_STYLE_TEXT,             // wxSTC_P_COMMENTBLOCK 12
    STE_STYLE_STRINGEOL         // wxSTC_P_STRINGEOL 13
};

#define STELexerStyles_CPP_COUNT 20
int STELexerStyles_CPP[STELexerStyles_CPP_COUNT] = {
    // Lexical states for SCLEX_CPP
    STE_STYLE_TEXT,              // wxSTC_C_DEFAULT 0
    STE_STYLE_COMMENT,           // wxSTC_C_COMMENT 1
    STE_STYLE_COMMENTLINE,       // wxSTC_C_COMMENTLINE 2
    STE_STYLE_COMMENTDOC,        // wxSTC_C_COMMENTDOC 3
    STE_STYLE_NUMBER,            // wxSTC_C_NUMBER 4
    STE_STYLE_WORD1,             // wxSTC_C_WORD 5
    STE_STYLE_STRING,            // wxSTC_C_STRING 6
    STE_STYLE_CHARACTER,         // wxSTC_C_CHARACTER 7
    STE_STYLE_UUID,              // wxSTC_C_UUID 8
    STE_STYLE_PREPROCESSOR,      // wxSTC_C_PREPROCESSOR 9
    STE_STYLE_OPERATOR,          // wxSTC_C_OPERATOR 10
    STE_STYLE_IDENTIFIER,        // wxSTC_C_IDENTIFIER 11
    STE_STYLE_STRINGEOL,         // wxSTC_C_STRINGEOL 12
    STE_STYLE_TEXT,              // wxSTC_C_VERBATIM 13
    STE_STYLE_REGEX,             // wxSTC_C_REGEX 14
    STE_STYLE_COMMENT_SPECIAL,   // wxSTC_C_COMMENTLINEDOC 15
    STE_STYLE_WORD2,             // wxSTC_C_WORD2 16
    STE_STYLE_WORD3,             // wxSTC_C_COMMENTDOCKEYWORD 17
    STE_STYLE_ERROR,             // wxSTC_C_COMMENTDOCKEYWORDERROR 18
    STE_STYLE_TEXT               // wxSTC_C_GLOBALCLASS 19
};

#define STELexerStyles_HTML_COUNT 128
int STELexerStyles_HTML[STELexerStyles_HTML_COUNT] = {
    // Lexical states for SCLEX_HTML, SCLEX_XML
    STE_STYLE_TEXT,           // wxSTC_H_DEFAULT 0
    STE_STYLE_TEXT,           // wxSTC_H_TAG 1
    STE_STYLE_TEXT,           // wxSTC_H_TAGUNKNOWN 2
    STE_STYLE_TEXT,           // wxSTC_H_ATTRIBUTE 3
    STE_STYLE_UNDEFINED,      // wxSTC_H_ATTRIBUTEUNKNOWN 4
    STE_STYLE_NUMBER,         // wxSTC_H_NUMBER 5
    STE_STYLE_STRING,         // wxSTC_H_DOUBLESTRING 6
    STE_STYLE_STRING,         // wxSTC_H_SINGLESTRING 7
    STE_STYLE_TEXT,           // wxSTC_H_OTHER 8
    STE_STYLE_COMMENT,        // wxSTC_H_COMMENT 9
    STE_STYLE_LABEL,          // wxSTC_H_ENTITY 10
    // XML and ASP
    STE_STYLE_TEXT,           // wxSTC_H_TAGEND 11
    STE_STYLE_TEXT,           // wxSTC_H_XMLSTART 12
    STE_STYLE_TEXT,           // wxSTC_H_XMLEND 13
    STE_STYLE_SCRIPT,         // wxSTC_H_SCRIPT 14
    STE_STYLE_TEXT,           // wxSTC_H_ASP 15
    STE_STYLE_TEXT,           // wxSTC_H_ASPAT 16
    STE_STYLE_TEXT,           // wxSTC_H_CDATA 17
    STE_STYLE_TEXT,           // wxSTC_H_QUESTION 18
    // More HTML
    STE_STYLE_VALUE,          // wxSTC_H_VALUE 19
    // X-Code
    STE_STYLE_COMMENT,        // wxSTC_H_XCCOMMENT 20
    // SGML
    STE_STYLE_TEXT,           // wxSTC_H_SGML_DEFAULT 21
    STE_STYLE_COMMAND,        // wxSTC_H_SGML_COMMAND 22
    STE_STYLE_TEXT,           // wxSTC_H_SGML_1ST_PARAM 23
    STE_STYLE_STRING,         // wxSTC_H_SGML_DOUBLESTRING 24
    STE_STYLE_STRING,         // wxSTC_H_SGML_SIMPLESTRING 25
    STE_STYLE_ERROR,          // wxSTC_H_SGML_ERROR 26
    STE_STYLE_TEXT,           // wxSTC_H_SGML_SPECIAL 27
    STE_STYLE_LABEL,          // wxSTC_H_SGML_ENTITY 28
    STE_STYLE_COMMENT,        // wxSTC_H_SGML_COMMENT 29
    STE_STYLE_COMMENT,        // wxSTC_H_SGML_1ST_PARAM_COMMENT 30
    STE_STYLE_TEXT,           // wxSTC_H_SGML_BLOCK_DEFAULT 31
    
    -1,-1,-1,-1,-1,-1,-1,-1,  // skip Scintilla's predefined GUI styles
    
    // Embedded Javascript
    STE_STYLE_TEXT,           // wxSTC_HJ_START 40
    STE_STYLE_TEXT,           // wxSTC_HJ_DEFAULT 41
    STE_STYLE_COMMENT,        // wxSTC_HJ_COMMENT 42
    STE_STYLE_COMMENTLINE,    // wxSTC_HJ_COMMENTLINE 43
    STE_STYLE_COMMENTDOC,     // wxSTC_HJ_COMMENTDOC 44
    STE_STYLE_NUMBER,         // wxSTC_HJ_NUMBER 45
    STE_STYLE_WORD1,          // wxSTC_HJ_WORD 46
    STE_STYLE_WORD2,          // wxSTC_HJ_KEYWORD 47
    STE_STYLE_STRING,         // wxSTC_HJ_DOUBLESTRING 48
    STE_STYLE_STRING,         // wxSTC_HJ_SINGLESTRING 49
    STE_STYLE_NUMBER,         // wxSTC_HJ_SYMBOLS 50
    STE_STYLE_STRINGEOL,      // wxSTC_HJ_STRINGEOL 51
    STE_STYLE_REGEX,          // wxSTC_HJ_REGEX 52
    -1,-1,
    // ASP Javascript
    STE_STYLE_TEXT,           // wxSTC_HJA_START 55
    STE_STYLE_TEXT,           // wxSTC_HJA_DEFAULT 56
    STE_STYLE_COMMENT,        // wxSTC_HJA_COMMENT 57
    STE_STYLE_COMMENTLINE,    // wxSTC_HJA_COMMENTLINE 58
    STE_STYLE_COMMENTDOC,     // wxSTC_HJA_COMMENTDOC 59
    STE_STYLE_NUMBER,         // wxSTC_HJA_NUMBER 60
    STE_STYLE_WORD1,          // wxSTC_HJA_WORD 61
    STE_STYLE_WORD2,          // wxSTC_HJA_KEYWORD 62
    STE_STYLE_STRING,         // wxSTC_HJA_DOUBLESTRING 63
    STE_STYLE_STRING,         // wxSTC_HJA_SINGLESTRING 64
    STE_STYLE_NUMBER,         // wxSTC_HJA_SYMBOLS 65
    STE_STYLE_STRINGEOL,      // wxSTC_HJA_STRINGEOL 66
    STE_STYLE_REGEX,          // wxSTC_HJA_REGEX 67
    -1,-1,
    // Embedded VBScript
    STE_STYLE_TEXT,           // wxSTC_HB_START 70
    STE_STYLE_TEXT,           // wxSTC_HB_DEFAULT 71
    STE_STYLE_COMMENTLINE,    // wxSTC_HB_COMMENTLINE 72
    STE_STYLE_NUMBER,         // wxSTC_HB_NUMBER 73
    STE_STYLE_WORD1,          // wxSTC_HB_WORD 74
    STE_STYLE_STRING,         // wxSTC_HB_STRING 75
    STE_STYLE_IDENTIFIER,     // wxSTC_HB_IDENTIFIER 76
    STE_STYLE_STRINGEOL,      // wxSTC_HB_STRINGEOL 77
    -1,-1,
    // ASP VBScript
    STE_STYLE_TEXT,           // wxSTC_HBA_START 80
    STE_STYLE_TEXT,           // wxSTC_HBA_DEFAULT 81
    STE_STYLE_COMMENTLINE,    // wxSTC_HBA_COMMENTLINE 82
    STE_STYLE_NUMBER,         // wxSTC_HBA_NUMBER 83
    STE_STYLE_WORD1,          // wxSTC_HBA_WORD 84
    STE_STYLE_STRING,         // wxSTC_HBA_STRING 85
    STE_STYLE_IDENTIFIER,     // wxSTC_HBA_IDENTIFIER 86
    STE_STYLE_STRINGEOL,      // wxSTC_HBA_STRINGEOL 87
    -1,-1,
    // Embedded Python
    STE_STYLE_TEXT,           // wxSTC_HP_START 90
    STE_STYLE_TEXT,           // wxSTC_HP_DEFAULT 91
    STE_STYLE_COMMENTLINE,    // wxSTC_HP_COMMENTLINE 92
    STE_STYLE_NUMBER,         // wxSTC_HP_NUMBER 93
    STE_STYLE_STRING,         // wxSTC_HP_STRING 94
    STE_STYLE_CHARACTER,      // wxSTC_HP_CHARACTER 95
    STE_STYLE_WORD1,          // wxSTC_HP_WORD 96
    STE_STYLE_NUMBER,         // wxSTC_HP_TRIPLE 97
    STE_STYLE_NUMBER,         // wxSTC_HP_TRIPLEDOUBLE 98
    STE_STYLE_LABEL,          // wxSTC_HP_CLASSNAME 99
    STE_STYLE_LABEL,          // wxSTC_HP_DEFNAME 100
    STE_STYLE_OPERATOR,       // wxSTC_HP_OPERATOR 101
    STE_STYLE_IDENTIFIER,     // wxSTC_HP_IDENTIFIER 102
    -1,-1,
    // ASP Python
    STE_STYLE_TEXT,           // wxSTC_HPA_START 105
    STE_STYLE_TEXT,           // wxSTC_HPA_DEFAULT 106
    STE_STYLE_COMMENTLINE,    // wxSTC_HPA_COMMENTLINE 107
    STE_STYLE_NUMBER,         // wxSTC_HPA_NUMBER 108
    STE_STYLE_STRING,         // wxSTC_HPA_STRING 109
    STE_STYLE_CHARACTER,      // wxSTC_HPA_CHARACTER 110
    STE_STYLE_WORD1,          // wxSTC_HPA_WORD 111
    STE_STYLE_NUMBER,         // wxSTC_HPA_TRIPLE 112
    STE_STYLE_NUMBER,         // wxSTC_HPA_TRIPLEDOUBLE 113
    STE_STYLE_LABEL,          // wxSTC_HPA_CLASSNAME 114
    STE_STYLE_LABEL,          // wxSTC_HPA_DEFNAME 115
    STE_STYLE_OPERATOR,       // wxSTC_HPA_OPERATOR 116
    STE_STYLE_IDENTIFIER,     // wxSTC_HPA_IDENTIFIER 117
    // PHP
    STE_STYLE_TEXT,           // wxSTC_HPHP_DEFAULT 118
    STE_STYLE_STRING,         // wxSTC_HPHP_HSTRING 119
    STE_STYLE_STRING,         // wxSTC_HPHP_SIMPLESTRING 120
    STE_STYLE_WORD1,          // wxSTC_HPHP_WORD 121
    STE_STYLE_NUMBER,         // wxSTC_HPHP_NUMBER 122
    STE_STYLE_VALUE,          // wxSTC_HPHP_VARIABLE 123
    STE_STYLE_COMMENT,        // wxSTC_HPHP_COMMENT 124
    STE_STYLE_COMMENTLINE,    // wxSTC_HPHP_COMMENTLINE 125
    STE_STYLE_VALUE,          // wxSTC_HPHP_HSTRING_VARIABLE 126
    STE_STYLE_OPERATOR        // wxSTC_HPHP_OPERATOR 127
};

#define STELexerStyles_PERL_COUNT 31
int STELexerStyles_PERL[STELexerStyles_PERL_COUNT] = {
    // Lexical states for SCLEX_PERL
    STE_STYLE_TEXT,                // wxSTC_PL_DEFAULT 0
    STE_STYLE_ERROR,               // wxSTC_PL_ERROR 1
    STE_STYLE_COMMENTLINE,         // wxSTC_PL_COMMENTLINE 2
    STE_STYLE_COMMENT,             // wxSTC_PL_POD 3
    STE_STYLE_NUMBER,              // wxSTC_PL_NUMBER 4
    STE_STYLE_WORD1,               // wxSTC_PL_WORD 5
    STE_STYLE_STRING,              // wxSTC_PL_STRING 6
    STE_STYLE_CHARACTER,           // wxSTC_PL_CHARACTER 7
    STE_STYLE_PUNCTUATION,         // wxSTC_PL_PUNCTUATION 8
    STE_STYLE_PREPROCESSOR,        // wxSTC_PL_PREPROCESSOR 9
    STE_STYLE_OPERATOR,            // wxSTC_PL_OPERATOR 10
    STE_STYLE_IDENTIFIER,          // wxSTC_PL_IDENTIFIER 11
    STE_STYLE_TEXT,                // wxSTC_PL_SCALAR 12
    STE_STYLE_TEXT,                // wxSTC_PL_ARRAY 13
    STE_STYLE_TEXT,                // wxSTC_PL_HASH 14
    STE_STYLE_TEXT,                // wxSTC_PL_SYMBOLTABLE 15
    STE_STYLE_REGEX,               // wxSTC_PL_REGEX 17
    STE_STYLE_TEXT,                // wxSTC_PL_REGSUBST 18
    STE_STYLE_TEXT,                // wxSTC_PL_LONGQUOTE 19
    STE_STYLE_TEXT,                // wxSTC_PL_BACKTICKS 20
    STE_STYLE_TEXT,                // wxSTC_PL_DATASECTION 21
    STE_STYLE_TEXT,                // wxSTC_PL_HERE_DELIM 22
    STE_STYLE_TEXT,                // wxSTC_PL_HERE_Q 23
    STE_STYLE_TEXT,                // wxSTC_PL_HERE_QQ 24
    STE_STYLE_TEXT,                // wxSTC_PL_HERE_QX 25
    STE_STYLE_TEXT,                // wxSTC_PL_STRING_Q 26
    STE_STYLE_TEXT,                // wxSTC_PL_STRING_QQ 27
    STE_STYLE_TEXT,                // wxSTC_PL_STRING_QX 28
    STE_STYLE_TEXT,                // wxSTC_PL_STRING_QR 29
    STE_STYLE_TEXT                 // wxSTC_PL_STRING_QW 30
};

#define STELexerStyles_VB_COUNT 13
int STELexerStyles_VB[STELexerStyles_VB_COUNT] = {
    // Lexical states for SCLEX_VB, SCLEX_VBSCRIPT, SCLEX_POWERBASIC
    STE_STYLE_TEXT,                  // wxSTC_B_DEFAULT 0
    STE_STYLE_COMMENT,               // wxSTC_B_COMMENT 1
    STE_STYLE_NUMBER,                // wxSTC_B_NUMBER 2
    STE_STYLE_WORD1,                 // wxSTC_B_KEYWORD 3
    STE_STYLE_STRING,                // wxSTC_B_STRING 4
    STE_STYLE_PREPROCESSOR,          // wxSTC_B_PREPROCESSOR 5
    STE_STYLE_OPERATOR,              // wxSTC_B_OPERATOR 6
    STE_STYLE_IDENTIFIER,            // wxSTC_B_IDENTIFIER 7
    STE_STYLE_TEXT,                  // wxSTC_B_DATE 8
    STE_STYLE_STRINGEOL,             // wxSTC_B_STRINGEOL 9
    STE_STYLE_WORD2,                 // wxSTC_B_KEYWORD2 10
    STE_STYLE_WORD3,                 // wxSTC_B_KEYWORD3 11
    STE_STYLE_WORD4                  // wxSTC_B_KEYWORD4 12
};

#define STELexerStyles_PROPERTIES_COUNT 5
int STELexerStyles_PROPERTIES[STELexerStyles_PROPERTIES_COUNT] = {
    // Lexical states for SCLEX_PROPERTIES
    STE_STYLE_TEXT,               // wxSTC_PROPS_DEFAULT 0
    STE_STYLE_COMMENT,            // wxSTC_PROPS_COMMENT 1
    STE_STYLE_COMMAND,            // wxSTC_PROPS_SECTION 2
    STE_STYLE_OPERATOR,           // wxSTC_PROPS_ASSIGNMENT 3
    STE_STYLE_VALUE               // wxSTC_PROPS_DEFVAL 4
};

#define STELexerStyles_LATEX_COUNT 5
int STELexerStyles_LATEX[STELexerStyles_LATEX_COUNT] = {
    // Lexical states for SCLEX_LATEX
    STE_STYLE_TEXT,            // wxSTC_L_DEFAULT 0
    STE_STYLE_COMMAND,         // wxSTC_L_COMMAND 1
    STE_STYLE_LABEL,           // wxSTC_L_TAG 2
    STE_STYLE_OPERATOR,        // wxSTC_L_MATH 3
    STE_STYLE_COMMENT          // wxSTC_L_COMMENT 4
};

#define STELexerStyles_LUA_COUNT 20
int STELexerStyles_LUA[STELexerStyles_LUA_COUNT] = {
    // Lexical states for SCLEX_LUA
    STE_STYLE_TEXT,              // wxSTC_LUA_DEFAULT 0
    STE_STYLE_COMMENT,           // wxSTC_LUA_COMMENT 1
    STE_STYLE_COMMENTLINE,       // wxSTC_LUA_COMMENTLINE 2
    STE_STYLE_COMMENTDOC,        // wxSTC_LUA_COMMENTDOC 3
    STE_STYLE_NUMBER,            // wxSTC_LUA_NUMBER 4
    STE_STYLE_WORD1,             // wxSTC_LUA_WORD 5
    STE_STYLE_STRING,            // wxSTC_LUA_STRING 6
    STE_STYLE_CHARACTER,         // wxSTC_LUA_CHARACTER 7
    STE_STYLE_STRING,            // wxSTC_LUA_LITERALSTRING 8
    STE_STYLE_PREPROCESSOR,      // wxSTC_LUA_PREPROCESSOR 9
    STE_STYLE_OPERATOR,          // wxSTC_LUA_OPERATOR 10
    STE_STYLE_IDENTIFIER,        // wxSTC_LUA_IDENTIFIER 11
    STE_STYLE_STRINGEOL,         // wxSTC_LUA_STRINGEOL 12
    STE_STYLE_WORD2,             // wxSTC_LUA_WORD2 13
    STE_STYLE_WORD3,             // wxSTC_LUA_WORD3 14
    STE_STYLE_WORD4,             // wxSTC_LUA_WORD4 15
    STE_STYLE_WORD5,             // wxSTC_LUA_WORD5 16
    STE_STYLE_WORD6,             // wxSTC_LUA_WORD6 17
    STE_STYLE_WORD6,             // wxSTC_LUA_WORD7 18
    STE_STYLE_WORD6              // wxSTC_LUA_WORD8 19
};

#define STELexerStyles_ERRORLIST_COUNT 19
int STELexerStyles_ERRORLIST[STELexerStyles_ERRORLIST_COUNT] = {
    // Lexical states for SCLEX_ERRORLIST
    STE_STYLE_TEXT,  // wxSTC_ERR_DEFAULT 0
    STE_STYLE_TEXT,  // wxSTC_ERR_PYTHON 1
    STE_STYLE_TEXT,  // wxSTC_ERR_GCC 2
    STE_STYLE_TEXT,  // wxSTC_ERR_MS 3
    STE_STYLE_TEXT,  // wxSTC_ERR_CMD 4
    STE_STYLE_TEXT,  // wxSTC_ERR_BORLAND 5
    STE_STYLE_TEXT,  // wxSTC_ERR_PERL 6
    STE_STYLE_TEXT,  // wxSTC_ERR_NET 7
    STE_STYLE_TEXT,  // wxSTC_ERR_LUA 8
    STE_STYLE_TEXT,  // wxSTC_ERR_CTAG 9
    STE_STYLE_TEXT,  // wxSTC_ERR_DIFF_CHANGED 10
    STE_STYLE_TEXT,  // wxSTC_ERR_DIFF_ADDITION 11
    STE_STYLE_TEXT,  // wxSTC_ERR_DIFF_DELETION 12
    STE_STYLE_TEXT,  // wxSTC_ERR_DIFF_MESSAGE 13
    STE_STYLE_TEXT,  // wxSTC_ERR_PHP 14
    STE_STYLE_TEXT,  // wxSTC_ERR_ELF 15
    STE_STYLE_TEXT,  // wxSTC_ERR_IFC 16
    STE_STYLE_TEXT,  // wxSTC_ERR_IFORT 17
    STE_STYLE_TEXT   // wxSTC_ERR_ABSF 18
};

#define STELexerStyles_BATCH_COUNT 8
int STELexerStyles_BATCH[STELexerStyles_BATCH_COUNT] = {
    // Lexical states for SCLEX_BATCH
    STE_STYLE_TEXT,       // wxSTC_BAT_DEFAULT 0
    STE_STYLE_COMMENT,    // wxSTC_BAT_COMMENT 1
    STE_STYLE_WORD1,      // wxSTC_BAT_WORD 2
    STE_STYLE_LABEL,      // wxSTC_BAT_LABEL 3
    STE_STYLE_TEXT,       // wxSTC_BAT_HIDE 4
    STE_STYLE_COMMAND,    // wxSTC_BAT_COMMAND 5
    STE_STYLE_IDENTIFIER, // wxSTC_BAT_IDENTIFIER 6
    STE_STYLE_OPERATOR    // wxSTC_BAT_OPERATOR 7
};

#define STELexerStyles_MAKEFILE_COUNT 10
int STELexerStyles_MAKEFILE[STELexerStyles_MAKEFILE_COUNT] = {
    // Lexical states for SCLEX_MAKEFILE
    STE_STYLE_TEXT,           // wxSTC_MAKE_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_MAKE_COMMENT 1
    STE_STYLE_PREPROCESSOR,   // wxSTC_MAKE_PREPROCESSOR 2
    STE_STYLE_IDENTIFIER,     // wxSTC_MAKE_IDENTIFIER 3
    STE_STYLE_OPERATOR,       // wxSTC_MAKE_OPERATOR 4
    STE_STYLE_STRING,         // wxSTC_MAKE_TARGET 5
    -1,-1,-1,
    STE_STYLE_STRINGEOL       // wxSTC_MAKE_IDEOL 9
};

#define STELexerStyles_DIFF_COUNT 7
int STELexerStyles_DIFF[STELexerStyles_DIFF_COUNT] = {
    // Lexical states for SCLEX_DIFF
    STE_STYLE_TEXT,           // wxSTC_DIFF_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_DIFF_COMMENT 1
    STE_STYLE_COMMAND,        // wxSTC_DIFF_COMMAND 2
    STE_STYLE_PREPROCESSOR,   // wxSTC_DIFF_HEADER 3
    STE_STYLE_NUMBER,         // wxSTC_DIFF_POSITION 4
    STE_STYLE_ERROR,          // wxSTC_DIFF_DELETED 5
    STE_STYLE_COMMAND         // wxSTC_DIFF_ADDED 6
};

#define STELexerStyles_CONF_COUNT 10
int STELexerStyles_CONF[STELexerStyles_CONF_COUNT] = {
    // Lexical states for SCLEX_CONF (Apache Configuration Files Lexer)
    STE_STYLE_TEXT,       // wxSTC_CONF_DEFAULT 0
    STE_STYLE_COMMENT,    // wxSTC_CONF_COMMENT 1
    STE_STYLE_NUMBER,     // wxSTC_CONF_NUMBER 2
    STE_STYLE_IDENTIFIER, // wxSTC_CONF_IDENTIFIER 3
    STE_STYLE_TEXT,       // wxSTC_CONF_EXTENSION 4
    STE_STYLE_PARAMETER,  // wxSTC_CONF_PARAMETER 5
    STE_STYLE_STRING,     // wxSTC_CONF_STRING 6
    STE_STYLE_OPERATOR,   // wxSTC_CONF_OPERATOR 7
    STE_STYLE_TEXT,       // wxSTC_CONF_IP 8
    STE_STYLE_COMMENT     // wxSTC_CONF_DIRECTIVE 9
};

#define STELexerStyles_AVE_COUNT 17
int STELexerStyles_AVE[STELexerStyles_AVE_COUNT] = {
    // Lexical states for SCLEX_AVE, Avenue
    STE_STYLE_TEXT,          // wxSTC_AVE_DEFAULT 0
    STE_STYLE_COMMENT,       // wxSTC_AVE_COMMENT 1
    STE_STYLE_NUMBER,        // wxSTC_AVE_NUMBER 2
    STE_STYLE_WORD1,         // wxSTC_AVE_WORD 3
    STE_STYLE_STRING,        // wxSTC_AVE_STRING 6
    STE_STYLE_NUMBER,        // wxSTC_AVE_ENUM 7
    STE_STYLE_STRINGEOL,     // wxSTC_AVE_STRINGEOL 8
    STE_STYLE_IDENTIFIER,    // wxSTC_AVE_IDENTIFIER 9
    STE_STYLE_OPERATOR,      // wxSTC_AVE_OPERATOR 10
    STE_STYLE_WORD1,         // wxSTC_AVE_WORD1 11
    STE_STYLE_WORD2,         // wxSTC_AVE_WORD2 12
    STE_STYLE_WORD3,         // wxSTC_AVE_WORD3 13
    STE_STYLE_WORD4,         // wxSTC_AVE_WORD4 14
    STE_STYLE_WORD5,         // wxSTC_AVE_WORD5 15
    STE_STYLE_WORD6          // wxSTC_AVE_WORD6 16
};

#define STELexerStyles_ADA_COUNT 12
int STELexerStyles_ADA[STELexerStyles_ADA_COUNT] = {
    // Lexical states for SCLEX_ADA
    STE_STYLE_TEXT,             // wxSTC_ADA_DEFAULT 0
    STE_STYLE_WORD1,            // wxSTC_ADA_WORD 1
    STE_STYLE_IDENTIFIER,       // wxSTC_ADA_IDENTIFIER 2
    STE_STYLE_NUMBER,           // wxSTC_ADA_NUMBER 3
    STE_STYLE_DELIMITER,        // wxSTC_ADA_DELIMITER 4
    STE_STYLE_CHARACTER,        // wxSTC_ADA_CHARACTER 5
    STE_STYLE_CHARACTEREOL,     // wxSTC_ADA_CHARACTEREOL 6
    STE_STYLE_STRING,           // wxSTC_ADA_STRING 7
    STE_STYLE_STRINGEOL,        // wxSTC_ADA_STRINGEOL 8
    STE_STYLE_LABEL,            // wxSTC_ADA_LABEL 9
    STE_STYLE_COMMENTLINE,      // wxSTC_ADA_COMMENTLINE 10
    STE_STYLE_ERROR             // wxSTC_ADA_ILLEGAL 11
};

#define STELexerStyles_BAAN_COUNT 11
int STELexerStyles_BAAN[STELexerStyles_BAAN_COUNT] = {
    // Lexical states for SCLEX_BAAN
    STE_STYLE_TEXT,              // wxSTC_BAAN_DEFAULT 0
    STE_STYLE_COMMENT,           // wxSTC_BAAN_COMMENT 1
    STE_STYLE_COMMENTDOC,        // wxSTC_BAAN_COMMENTDOC 2
    STE_STYLE_NUMBER,            // wxSTC_BAAN_NUMBER 3
    STE_STYLE_WORD1,             // wxSTC_BAAN_WORD 4
    STE_STYLE_STRING,            // wxSTC_BAAN_STRING 5
    STE_STYLE_PREPROCESSOR,      // wxSTC_BAAN_PREPROCESSOR 6
    STE_STYLE_OPERATOR,          // wxSTC_BAAN_OPERATOR 7
    STE_STYLE_IDENTIFIER,        // wxSTC_BAAN_IDENTIFIER 8
    STE_STYLE_STRINGEOL,         // wxSTC_BAAN_STRINGEOL 9
    STE_STYLE_WORD2              // wxSTC_BAAN_WORD2 10
};

#define STELexerStyles_LISP_COUNT 11
int STELexerStyles_LISP[STELexerStyles_LISP_COUNT] = {
    // Lexical states for SCLEX_LISP
    STE_STYLE_TEXT,               // wxSTC_LISP_DEFAULT 0
    STE_STYLE_COMMENT,            // wxSTC_LISP_COMMENT 1
    STE_STYLE_NUMBER,             // wxSTC_LISP_NUMBER 2
    STE_STYLE_WORD1,              // wxSTC_LISP_KEYWORD 3
    -1,-1,
    STE_STYLE_STRING,             // wxSTC_LISP_STRING 6
    -1,
    STE_STYLE_STRINGEOL,          // wxSTC_LISP_STRINGEOL 8
    STE_STYLE_IDENTIFIER,         // wxSTC_LISP_IDENTIFIER 9
    STE_STYLE_OPERATOR            // wxSTC_LISP_OPERATOR 10
};

#define STELexerStyles_EIFFEL_COUNT 9
int STELexerStyles_EIFFEL[STELexerStyles_EIFFEL_COUNT] = {
    // Lexical states for SCLEX_EIFFEL and SCLEX_EIFFELKW
    STE_STYLE_TEXT,            // wxSTC_EIFFEL_DEFAULT 0
    STE_STYLE_COMMENTLINE,     // wxSTC_EIFFEL_COMMENTLINE 1
    STE_STYLE_NUMBER,          // wxSTC_EIFFEL_NUMBER 2
    STE_STYLE_WORD1,           // wxSTC_EIFFEL_WORD 3
    STE_STYLE_STRING,          // wxSTC_EIFFEL_STRING 4
    STE_STYLE_CHARACTER,       // wxSTC_EIFFEL_CHARACTER 5
    STE_STYLE_OPERATOR,        // wxSTC_EIFFEL_OPERATOR 6
    STE_STYLE_IDENTIFIER,      // wxSTC_EIFFEL_IDENTIFIER 7
    STE_STYLE_STRINGEOL        // wxSTC_EIFFEL_STRINGEOL 8
};

#define STELexerStyles_NNCRONTAB_COUNT 11
int STELexerStyles_NNCRONTAB[STELexerStyles_NNCRONTAB_COUNT] = {
    // Lexical states for SCLEX_NNCRONTAB (nnCron crontab Lexer)
    STE_STYLE_TEXT,         // wxSTC_NNCRONTAB_DEFAULT 0
    STE_STYLE_COMMENT,      // wxSTC_NNCRONTAB_COMMENT 1
    STE_STYLE_TEXT,         // wxSTC_NNCRONTAB_TASK 2
    STE_STYLE_TEXT,         // wxSTC_NNCRONTAB_SECTION 3
    STE_STYLE_WORD1,        // wxSTC_NNCRONTAB_KEYWORD 4
    STE_STYLE_OPERATOR,     // wxSTC_NNCRONTAB_MODIFIER 5
    STE_STYLE_OPERATOR,     // wxSTC_NNCRONTAB_ASTERISK 6
    STE_STYLE_NUMBER,       // wxSTC_NNCRONTAB_NUMBER 7
    STE_STYLE_STRING,       // wxSTC_NNCRONTAB_STRING 8
    STE_STYLE_LABEL,        // wxSTC_NNCRONTAB_ENVIRONMENT 9
    STE_STYLE_IDENTIFIER    // wxSTC_NNCRONTAB_IDENTIFIER 10
};

#define STELexerStyles_FORTH_COUNT 12
int STELexerStyles_FORTH[STELexerStyles_FORTH_COUNT] = {
    // Lexical states for SCLEX_FORTH (Forth Lexer)
    STE_STYLE_TEXT,           // wxSTC_FORTH_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_FORTH_COMMENT 1
    STE_STYLE_COMMENTLINE,    // wxSTC_FORTH_COMMENT_ML 2
    STE_STYLE_IDENTIFIER,     // wxSTC_FORTH_IDENTIFIER 3
    STE_STYLE_COMMAND,        // wxSTC_FORTH_CONTROL 4
    STE_STYLE_WORD1,          // wxSTC_FORTH_KEYWORD 5
    STE_STYLE_WORD2,          // wxSTC_FORTH_DEFWORD 6
    STE_STYLE_WORD3,          // wxSTC_FORTH_PREWORD1 7
    STE_STYLE_WORD4,          // wxSTC_FORTH_PREWORD2 8
    STE_STYLE_NUMBER,         // wxSTC_FORTH_NUMBER 9
    STE_STYLE_STRING,         // wxSTC_FORTH_STRING 10
    STE_STYLE_LABEL           // wxSTC_FORTH_LOCALE 11
};

#define STELexerStyles_MATLAB_COUNT 9
int STELexerStyles_MATLAB[STELexerStyles_MATLAB_COUNT] = {
    // Lexical states for SCLEX_MATLAB
    STE_STYLE_TEXT,          // wxSTC_MATLAB_DEFAULT 0
    STE_STYLE_COMMENT,       // wxSTC_MATLAB_COMMENT 1
    STE_STYLE_COMMAND,       // wxSTC_MATLAB_COMMAND 2
    STE_STYLE_NUMBER,        // wxSTC_MATLAB_NUMBER 3
    STE_STYLE_WORD1,         // wxSTC_MATLAB_KEYWORD 4
    // single quoted string
    STE_STYLE_STRING,        // wxSTC_MATLAB_STRING 5
    STE_STYLE_OPERATOR,      // wxSTC_MATLAB_OPERATOR 6
    STE_STYLE_IDENTIFIER,    // wxSTC_MATLAB_IDENTIFIER 7
    STE_STYLE_STRING         // wxSTC_MATLAB_DOUBLEQUOTESTRING 8
};

#define STELexerStyles_SCRIPTOL_COUNT 16
int STELexerStyles_SCRIPTOL[STELexerStyles_SCRIPTOL_COUNT] = {
    // Lexical states for SCLEX_SCRIPTOL
    STE_STYLE_TEXT,           // wxSTC_SCRIPTOL_DEFAULT 0
    STE_STYLE_TEXT,           // wxSTC_SCRIPTOL_WHITE 1
    STE_STYLE_COMMENTLINE,    // wxSTC_SCRIPTOL_COMMENTLINE 2
    STE_STYLE_PARAMETER,      // wxSTC_SCRIPTOL_PERSISTENT 3
    STE_STYLE_COMMAND,        // wxSTC_SCRIPTOL_CSTYLE 4
    STE_STYLE_COMMENTDOC,     // wxSTC_SCRIPTOL_COMMENTBLOCK 5
    STE_STYLE_NUMBER,         // wxSTC_SCRIPTOL_NUMBER 6
    STE_STYLE_STRING,         // wxSTC_SCRIPTOL_STRING 7
    STE_STYLE_CHARACTER,      // wxSTC_SCRIPTOL_CHARACTER 8
    STE_STYLE_STRINGEOL,      // wxSTC_SCRIPTOL_STRINGEOL 9
    STE_STYLE_WORD1,          // wxSTC_SCRIPTOL_KEYWORD 10
    STE_STYLE_OPERATOR,       // wxSTC_SCRIPTOL_OPERATOR 11
    STE_STYLE_IDENTIFIER,     // wxSTC_SCRIPTOL_IDENTIFIER 12
    STE_STYLE_NUMBER,         // wxSTC_SCRIPTOL_TRIPLE 13
    STE_STYLE_LABEL,          // wxSTC_SCRIPTOL_CLASSNAME 14
    STE_STYLE_PREPROCESSOR    // wxSTC_SCRIPTOL_PREPROCESSOR 15
};

#define STELexerStyles_ASM_COUNT 15
int STELexerStyles_ASM[STELexerStyles_ASM_COUNT] = {
    // Lexical states for SCLEX_ASM
    STE_STYLE_TEXT,           // wxSTC_ASM_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_ASM_COMMENT 1
    STE_STYLE_NUMBER,         // wxSTC_ASM_NUMBER 2
    STE_STYLE_STRING,         // wxSTC_ASM_STRING 3
    STE_STYLE_OPERATOR,       // wxSTC_ASM_OPERATOR 4
    STE_STYLE_IDENTIFIER,     // wxSTC_ASM_IDENTIFIER 5
    STE_STYLE_WORD1,          // wxSTC_ASM_CPUINSTRUCTION 6
    STE_STYLE_WORD2,          // wxSTC_ASM_MATHINSTRUCTION 7
    STE_STYLE_WORD3,          // wxSTC_ASM_REGISTER 8
    STE_STYLE_WORD4,          // wxSTC_ASM_DIRECTIVE 9
    STE_STYLE_WORD5,          // wxSTC_ASM_DIRECTIVEOPERAND 10
    STE_STYLE_COMMENTDOC,     // wxSTC_ASM_COMMENTBLOCK 11
    STE_STYLE_CHARACTER,      // wxSTC_ASM_CHARACTER 12
    STE_STYLE_STRINGEOL,      // wxSTC_ASM_STRINGEOL 13
    STE_STYLE_TEXT            // wxSTC_ASM_EXTINSTRUCTION 14
};

#define STELexerStyles_FORTRAN_COUNT 15
int STELexerStyles_FORTRAN[STELexerStyles_FORTRAN_COUNT] = {
    // Lexical states for SCLEX_FORTRAN
    STE_STYLE_TEXT,           // wxSTC_F_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_F_COMMENT 1
    STE_STYLE_NUMBER,         // wxSTC_F_NUMBER 2
    STE_STYLE_STRING,         // wxSTC_F_STRING1 3
    STE_STYLE_STRING,         // wxSTC_F_STRING2 4
    STE_STYLE_STRINGEOL,      // wxSTC_F_STRINGEOL 5
    STE_STYLE_OPERATOR,       // wxSTC_F_OPERATOR 6
    STE_STYLE_IDENTIFIER,     // wxSTC_F_IDENTIFIER 7
    STE_STYLE_WORD1,          // wxSTC_F_WORD 8
    STE_STYLE_WORD2,          // wxSTC_F_WORD2 9
    STE_STYLE_WORD3,          // wxSTC_F_WORD3 10
    STE_STYLE_PREPROCESSOR,   // wxSTC_F_PREPROCESSOR 11
    STE_STYLE_OPERATOR,       // wxSTC_F_OPERATOR2 12
    STE_STYLE_LABEL,          // wxSTC_F_LABEL 13
    STE_STYLE_TEXT            // wxSTC_F_CONTINUATION 14
};

#define STELexerStyles_CSS_COUNT 15
int STELexerStyles_CSS[STELexerStyles_CSS_COUNT] = {
    // Lexical states for SCLEX_CSS
    STE_STYLE_TEXT,           // wxSTC_CSS_DEFAULT 0
    STE_STYLE_WORD1,          // wxSTC_CSS_TAG 1
    STE_STYLE_COMMAND,        // wxSTC_CSS_CLASS 2
    STE_STYLE_WORD2,          // wxSTC_CSS_PSEUDOCLASS 3
    STE_STYLE_ERROR,          // wxSTC_CSS_UNKNOWN_PSEUDOCLASS 4
    STE_STYLE_OPERATOR,       // wxSTC_CSS_OPERATOR 5
    STE_STYLE_IDENTIFIER,     // wxSTC_CSS_IDENTIFIER 6
    STE_STYLE_ERROR,          // wxSTC_CSS_UNKNOWN_IDENTIFIER 7
    STE_STYLE_VALUE,          // wxSTC_CSS_VALUE 8
    STE_STYLE_COMMENT,        // wxSTC_CSS_COMMENT 9
    STE_STYLE_UUID,           // wxSTC_CSS_ID 10
    STE_STYLE_TEXT,           // wxSTC_CSS_IMPORTANT 11
    STE_STYLE_TEXT,           // wxSTC_CSS_DIRECTIVE 12
    STE_STYLE_STRING,         // wxSTC_CSS_DOUBLESTRING 13
    STE_STYLE_CHARACTER       // wxSTC_CSS_SINGLESTRING 14
};

#define STELexerStyles_POV_COUNT 17
int STELexerStyles_POV[STELexerStyles_POV_COUNT] = {
    // Lexical states for SCLEX_POV
    STE_STYLE_TEXT,           // wxSTC_POV_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_POV_COMMENT 1
    STE_STYLE_COMMENTLINE,    // wxSTC_POV_COMMENTLINE 2
    STE_STYLE_NUMBER,         // wxSTC_POV_NUMBER 3
    STE_STYLE_OPERATOR,       // wxSTC_POV_OPERATOR 4
    STE_STYLE_IDENTIFIER,     // wxSTC_POV_IDENTIFIER 5
    STE_STYLE_STRING,         // wxSTC_POV_STRING 6
    STE_STYLE_STRINGEOL,      // wxSTC_POV_STRINGEOL 7
    STE_STYLE_WORD1,          // wxSTC_POV_DIRECTIVE 8
    STE_STYLE_ERROR,          // wxSTC_POV_BADDIRECTIVE 9
    STE_STYLE_WORD2,          // wxSTC_POV_WORD2 10
    STE_STYLE_WORD3,          // wxSTC_POV_WORD3 11
    STE_STYLE_WORD4,          // wxSTC_POV_WORD4 12
    STE_STYLE_WORD5,          // wxSTC_POV_WORD5 13
    STE_STYLE_WORD6,          // wxSTC_POV_WORD6 14
    STE_STYLE_WORD6,          // wxSTC_POV_WORD7 15
    STE_STYLE_WORD6           // wxSTC_POV_WORD8 16
};

#define STELexerStyles_LOUT_COUNT 11
int STELexerStyles_LOUT[STELexerStyles_LOUT_COUNT] = {
    // Lexical states for SCLEX_LOUT
    STE_STYLE_TEXT,           // wxSTC_LOUT_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_LOUT_COMMENT 1
    STE_STYLE_NUMBER,         // wxSTC_LOUT_NUMBER 2
    STE_STYLE_WORD1,          // wxSTC_LOUT_WORD 3
    STE_STYLE_WORD2,          // wxSTC_LOUT_WORD2 4
    STE_STYLE_WORD3,          // wxSTC_LOUT_WORD3 5
    STE_STYLE_WORD4,          // wxSTC_LOUT_WORD4 6
    STE_STYLE_STRING,         // wxSTC_LOUT_STRING 7
    STE_STYLE_OPERATOR,       // wxSTC_LOUT_OPERATOR 8
    STE_STYLE_IDENTIFIER,     // wxSTC_LOUT_IDENTIFIER 9
    STE_STYLE_STRINGEOL       // wxSTC_LOUT_STRINGEOL 10
};

#define STELexerStyles_ESCRIPT_COUNT 12
int STELexerStyles_ESCRIPT[STELexerStyles_ESCRIPT_COUNT] = {
    // Lexical states for SCLEX_ESCRIPT
    STE_STYLE_TEXT,           // wxSTC_ESCRIPT_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_ESCRIPT_COMMENT 1
    STE_STYLE_COMMENTLINE,    // wxSTC_ESCRIPT_COMMENTLINE 2
    STE_STYLE_COMMENTDOC,     // wxSTC_ESCRIPT_COMMENTDOC 3
    STE_STYLE_NUMBER,         // wxSTC_ESCRIPT_NUMBER 4
    STE_STYLE_WORD1,          // wxSTC_ESCRIPT_WORD 5
    STE_STYLE_STRING,         // wxSTC_ESCRIPT_STRING 6
    STE_STYLE_OPERATOR,       // wxSTC_ESCRIPT_OPERATOR 7
    STE_STYLE_IDENTIFIER,     // wxSTC_ESCRIPT_IDENTIFIER 8
    STE_STYLE_BRACE,          // wxSTC_ESCRIPT_BRACE 9
    STE_STYLE_WORD2,          // wxSTC_ESCRIPT_WORD2 10
    STE_STYLE_WORD3           // wxSTC_ESCRIPT_WORD3 11
};

#define STELexerStyles_PS_COUNT 16
int STELexerStyles_PS[STELexerStyles_PS_COUNT] = {
    // Lexical states for SCLEX_PS
    STE_STYLE_TEXT,           // wxSTC_PS_DEFAULT 0
    STE_STYLE_COMMENTLINE,    // wxSTC_PS_COMMENT 1
    STE_STYLE_COMMENTDOC,     // wxSTC_PS_DSC_COMMENT 2
    STE_STYLE_COMMENTDOC,     // wxSTC_PS_DSC_VALUE 3
    STE_STYLE_NUMBER,         // wxSTC_PS_NUMBER 4
    STE_STYLE_TEXT,           // wxSTC_PS_NAME 5
    STE_STYLE_WORD1,          // wxSTC_PS_KEYWORD 6
    STE_STYLE_LABEL,          // wxSTC_PS_LITERAL 7
    STE_STYLE_PREPROCESSOR,   // wxSTC_PS_IMMEVAL 8
    STE_STYLE_WORD2,          // wxSTC_PS_PAREN_ARRAY 9
    STE_STYLE_BRACE,          // wxSTC_PS_PAREN_DICT 10
    STE_STYLE_OPERATOR,       // wxSTC_PS_PAREN_PROC 11
    STE_STYLE_STRING,         // wxSTC_PS_TEXT 12
    STE_STYLE_NUMBER,         // wxSTC_PS_HEXSTRING 13
    STE_STYLE_NUMBER,         // wxSTC_PS_BASE85STRING 14
    STE_STYLE_ERROR           // wxSTC_PS_BADSTRINGCHAR 15
};

#define STELexerStyles_NSIS_COUNT 14
int STELexerStyles_NSIS[STELexerStyles_NSIS_COUNT] = {
    // Lexical states for SCLEX_NSIS
    STE_STYLE_TEXT,           // wxSTC_NSIS_DEFAULT 0
    STE_STYLE_COMMENT,        // wxSTC_NSIS_COMMENT 1
    STE_STYLE_STRING,         // wxSTC_NSIS_STRINGDQ 2
    STE_STYLE_STRING,         // wxSTC_NSIS_STRINGLQ 3
    STE_STYLE_STRING,         // wxSTC_NSIS_STRINGRQ 4
    STE_STYLE_WORD1,          // wxSTC_NSIS_FUNCTION 5
    STE_STYLE_VALUE,          // wxSTC_NSIS_VARIABLE 6
    STE_STYLE_WORD3,          // wxSTC_NSIS_LABEL 7
    STE_STYLE_WORD4,          // wxSTC_NSIS_USERDEFINED 8
    STE_STYLE_TEXT,           // wxSTC_NSIS_SECTIONDEF 9
    STE_STYLE_TEXT,           // wxSTC_NSIS_SUBSECTIONDEF 10
    STE_STYLE_TEXT,           // wxSTC_NSIS_IFDEFINEDEF 11
    STE_STYLE_PREPROCESSOR,   // wxSTC_NSIS_MACRODEF 12
    STE_STYLE_WORD2           // wxSTC_NSIS_STRINGVAR 13
};

#define STELexerStyles_MMIXAL_COUNT 18
int STELexerStyles_MMIXAL[STELexerStyles_MMIXAL_COUNT] = {
    // Lexical states for SCLEX_MMIXAL
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_LEADWS 0
    STE_STYLE_COMMENT,    // wxSTC_MMIXAL_COMMENT 1
    STE_STYLE_LABEL,      // wxSTC_MMIXAL_LABEL 2
    STE_STYLE_WORD1,      // wxSTC_MMIXAL_OPCODE 3
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_OPCODE_PRE 4
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_OPCODE_VALID 5
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_OPCODE_UNKNOWN 6
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_OPCODE_POST 7
    STE_STYLE_OPERATOR,   // wxSTC_MMIXAL_OPERANDS 8
    STE_STYLE_NUMBER,     // wxSTC_MMIXAL_NUMBER 9
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_REF 10
    STE_STYLE_CHARACTER,  // wxSTC_MMIXAL_CHAR 11
    STE_STYLE_STRING,     // wxSTC_MMIXAL_STRING 12
    STE_STYLE_NUMBER,     // wxSTC_MMIXAL_REGISTER 13
    STE_STYLE_NUMBER,     // wxSTC_MMIXAL_HEX 14
    STE_STYLE_OPERATOR,   // wxSTC_MMIXAL_OPERATOR 15
    STE_STYLE_TEXT,       // wxSTC_MMIXAL_SYMBOL 16
    STE_STYLE_TEXT        // wxSTC_MMIXAL_INCLUDE 17
};

#define STELexerStyles_CLW_COUNT 15
int STELexerStyles_CLW[STELexerStyles_CLW_COUNT] = {
    // Lexical states for SCLEX_CLW
    STE_STYLE_TEXT,  // wxSTC_CLW_DEFAULT 0
    STE_STYLE_TEXT,  // wxSTC_CLW_LABEL 1
    STE_STYLE_TEXT,  // wxSTC_CLW_COMMENT 2
    STE_STYLE_TEXT,  // wxSTC_CLW_STRING 3
    STE_STYLE_TEXT,  // wxSTC_CLW_USER_IDENTIFIER 4
    STE_STYLE_TEXT,  // wxSTC_CLSTELexerStyles_TEXTW_INTEGER_CONSTANT 5
    STE_STYLE_TEXT,  // wxSTC_CLW_REAL_CONSTANT 6
    STE_STYLE_TEXT,  // wxSTC_CLW_PICTURE_STRING 7
    STE_STYLE_TEXT,  // wxSTC_CLW_KEYWORD 8
    STE_STYLE_TEXT,  // wxSTC_CLW_COMPILER_DIRECTIVE 9
    STE_STYLE_TEXT,  // wxSTC_CLW_BUILTIN_PROCEDURES_FUNCTION 10
    STE_STYLE_TEXT,  // wxSTC_CLW_STRUCTURE_DATA_TYPE 11
    STE_STYLE_TEXT,  // wxSTC_CLW_ATTRIBUTE 12
    STE_STYLE_TEXT,  // wxSTC_CLW_STANDARD_EQUATE 13
    STE_STYLE_TEXT,  // wxSTC_CLW_ERROR 14
};

#define STELexerStyles_LOT_COUNT 7
int STELexerStyles_LOT[STELexerStyles_LOT_COUNT] = {
    // Lexical states for SCLEX_LOT
    STE_STYLE_TEXT,  // wxSTC_LOT_DEFAULT 0
    STE_STYLE_TEXT,  // wxSTC_LOT_HEADER 1
    STE_STYLE_TEXT,  // wxSTC_LOT_BREAK 2
    STE_STYLE_TEXT,  // wxSTC_LOT_SET 3
    STE_STYLE_TEXT,  // wxSTC_LOT_PASS 4
    STE_STYLE_TEXT,  // wxSTC_LOT_FAIL 5
    STE_STYLE_TEXT   // wxSTC_LOT_ABORT 6
};

#define STELexerStyles_YAML_COUNT 9
int STELexerStyles_YAML[STELexerStyles_YAML_COUNT] = {
    // Lexical states for SCLEX_YAML
    STE_STYLE_TEXT,  // wxSTC_YAML_DEFAULT 0
    STE_STYLE_TEXT,  // wxSTC_YAML_COMMENT 1
    STE_STYLE_TEXT,  // wxSTC_YAML_IDENTIFIER 2
    STE_STYLE_TEXT,  // wxSTC_YAML_KEYWORD 3
    STE_STYLE_TEXT,  // wxSTC_YAML_NUMBER 4
    STE_STYLE_TEXT,  // wxSTC_YAML_REFERENCE 5
    STE_STYLE_TEXT,  // wxSTC_YAML_DOCUMENT 6
    STE_STYLE_TEXT,  // wxSTC_YAML_TEXT 7
    STE_STYLE_TEXT   // wxSTC_YAML_ERROR 8
};

#define STELexerStyles_TEX_COUNT 6
int STELexerStyles_TEX[STELexerStyles_TEX_COUNT] = {
    // Lexical states for SCLEX_TEX
    STE_STYLE_TEXT,       // wxSTC_TEX_DEFAULT 0
    STE_STYLE_LABEL,      // wxSTC_TEX_SPECIAL 1
    STE_STYLE_TEXT,       // wxSTC_TEX_GROUP 2
    STE_STYLE_OPERATOR,   // wxSTC_TEX_SYMBOL 3
    STE_STYLE_COMMAND,    // wxSTC_TEX_COMMAND 4
    STE_STYLE_TEXT        // wxSTC_TEX_TEXT 5
};

#define STELexerStyles_METAPOST_COUNT 7
int STELexerStyles_METAPOST[STELexerStyles_METAPOST_COUNT] = {
    STE_STYLE_TEXT,       // wxSTC_METAPOST_DEFAULT 0
    STE_STYLE_TEXT,       // wxSTC_METAPOST_SPECIAL 1
    STE_STYLE_TEXT,       // wxSTC_METAPOST_GROUP 2
    STE_STYLE_OPERATOR,   // wxSTC_METAPOST_SYMBOL 3
    STE_STYLE_COMMAND,    // wxSTC_METAPOST_COMMAND 4
    STE_STYLE_TEXT,       // wxSTC_METAPOST_TEXT 5
    STE_STYLE_TEXT        // wxSTC_METAPOST_EXTRA 6
};

#define STELexerStyles_ERLANG_COUNT 14
int STELexerStyles_ERLANG[STELexerStyles_ERLANG_COUNT] = {
    // Lexical states for SCLEX_ERLANG
    STE_STYLE_TEXT,       // wxSTC_ERLANG_DEFAULT 0
    STE_STYLE_COMMENT,    // wxSTC_ERLANG_COMMENT 1
    STE_STYLE_LABEL,      // wxSTC_ERLANG_VARIABLE 2
    STE_STYLE_NUMBER,     // wxSTC_ERLANG_NUMBER 3
    STE_STYLE_WORD1,      // wxSTC_ERLANG_KEYWORD 4
    STE_STYLE_STRING,     // wxSTC_ERLANG_STRING 5
    STE_STYLE_OPERATOR,   // wxSTC_ERLANG_OPERATOR 6
    STE_STYLE_TEXT,       // wxSTC_ERLANG_ATOM 7
    STE_STYLE_TEXT,       // wxSTC_ERLANG_FUNCTION_NAME 8
    STE_STYLE_CHARACTER,  // wxSTC_ERLANG_CHARACTER 9
    STE_STYLE_SCRIPT,     // wxSTC_ERLANG_MACRO 10
    STE_STYLE_LABEL,      // wxSTC_ERLANG_RECORD 11
    STE_STYLE_DELIMITER,  // wxSTC_ERLANG_SEPARATOR 12
    STE_STYLE_LABEL       // wxSTC_ERLANG_NODE_NAME 13    
    // just cut erlang off here, style 31 is default style anyway
//    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, 
//    STE_STYLE_UNDEFINED   // wxSTC_ERLANG_UNKNOWN 31
};


STE_LexerBlock STE_LexerBlock_CPP = { 10, wxT("{"), 10, wxT("}") };
STE_LexerBlock STE_LexerBlock_PASCAL = { 10, wxT("begin"), 10, wxT("end") };
STE_LexerBlock STE_LexerBlock_ADA = { 10, wxT("then is"), 10, wxT("end") };
STE_LexerBlock STE_LexerBlock_EIFFEL = { 10, wxT("check debug deferred do from if inspect once"), 10, wxT("end") };
STE_LexerBlock STE_LexerBlock_TCL = { 4, wxT("{"), 4, wxT("}") };
STE_LexerBlock STE_LexerBlock_CSS = { 5, wxT("{"), 5, wxT("}") };
STE_LexerBlock STE_LexerBlock_SCRIPTOL = { 10, wxT(""), 10, wxT("") }; // FIXME messed up properties
STE_LexerBlock STE_LexerBlock_RUBY = { 10, wxT(""), 10, wxT("") }; // FIXME messed up properties
// added
STE_LexerBlock STE_LexerBlock_POV = { 10, wxT("{"), 10, wxT("}") };


STE_LexerComments STE_LexerComments_PYTHON = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_CPP = { 0, wxT("//"), wxT("/*"), wxT("*"), wxT("*/"), wxT("/*"), wxT("*/") };
STE_LexerComments STE_LexerComments_PERL = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_VB = { 0, wxT("'"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_PROPERTIES = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_MAKEFILE = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_BATCH = { 0, wxT("REM "), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_AVE = { 0, wxT("#"), wxT("'--"), wxT("'--"), wxT("'--"), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_LISP = { 0, wxT(";"), wxT(";;"), wxT(";;"), wxT(";;"), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_LUA = { 1, wxT("--"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_ADA = { 0, wxT("--"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
//wxSTC_LEX_NNCRONTAB = { 0, wxT("keywords.*.tab;*.spf=AGAIN ALLOT AND Action BEGIN CASE COMPARE CONSTANT CREATE DO Days ELSE ENDCASE ENDOF EVAL-SUBST EV
//ALUATE FALSE Hours I IF LEAVE LOOP Minutes Months NOT OF OFF ON OR PAD REPEAT Rule SET THEN TRUE Time UNTIL VALUE VARIABLE WHILE WeekDays Years"), wxT(
//""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_RUBY = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_TCL = { 0, wxT("#"), wxT("##"), wxT("#"), wxT("##"), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_BAAN = { 0, wxT("|"), wxT("|"), wxT("|"), wxT("|"), wxT("DllUsage"), wxT("EndDllUsage") };
STE_LexerComments STE_LexerComments_SCRIPTOL = { 0, wxT("`"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_CSS = { 0, wxT(""), wxT(""), wxT(""), wxT(""), wxT("/*"), wxT("*/") };
STE_LexerComments STE_LexerComments_LOUT = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_ASM = { 0, wxT(";"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_YAML = { 0, wxT("#"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_FORTRAN = { 0, wxT("!"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_MATLAB = { 0, wxT("%"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_MMIXAL = { 0, wxT("%"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_PS = { 0, wxT("%"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
//wxSTC_LEX_FORTH = { 0, wxT("comment.stream.start.forth=("), wxT("comment.box.middle.forth=comment.box.end.forth=fold.comment=1"), wxT(""), wxT(""), wxT
//(""), wxT(")") };
STE_LexerComments STE_LexerComments_ERLANG = { 0, wxT("%"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_POV = { 1, wxT("//"), wxT("/*"), wxT("*"), wxT("*/"), wxT("/*"), wxT("*/") };
STE_LexerComments STE_LexerComments_METAPOST = { 1, wxT("%"), wxT(""), wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerComments STE_LexerComments_TEX = { 1, wxT("%"), wxT(""), wxT(""), wxT(""), wxT("<!--"), wxT("-->") };


STE_LexerPreproc STE_LexerPreproc_CPP = { wxT("#"), wxT("if ifdef ifndef"), wxT("else elif"), wxT("endif") };
STE_LexerPreproc STE_LexerPreproc_MAKEFILE = { wxT("!"), wxT("IF IFDEF IFNDEF"), wxT("ELSE ELSEIF ELSEIFDEF ELSEIFNDEF"), wxT("ENDIF") };
//STE_LexerPreproc STE_LexerPreproc_TCL = { wxT(""), wxT(""), wxT(""), wxT("") };
STE_LexerPreproc STE_LexerPreproc_BAAN = { wxT("#"), wxT("if ifdef ifndef"), wxT("else elif"), wxT("endif") };
STE_LexerPreproc STE_LexerPreproc_POV  = { wxT("#"), wxT("if ifdef ifndef switch while macro"), wxT("else"), wxT("end") };

//----------------------------------------------------------------------------
// StyledTextEditorLanguage
//----------------------------------------------------------------------------

#define NoComments NULL
#define NoBlocks   NULL
#define NoPreproc  NULL

static STE_Language s_STE_Languages[] = {

    { wxT("Text"), wxSTC_LEX_NULL,
    _T("*;*.txt;*.log;*.lst;*.doc;*.diz;*.nfo"),
    STELexerStyles_TEXT, STELexerStyles_TEXT_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("Python"), wxSTC_LEX_PYTHON,
    _T("*.py;*.pyw"),
    STELexerStyles_PYTHON, STELexerStyles_PYTHON_COUNT,
    STELexerWords_PYTHON, STELexerWords_PYTHON_COUNT,
    &STE_LexerComments_PYTHON,
    NoBlocks, 
    NoPreproc,
    STE_FOLD_COMMENTPY | STE_FOLD_QUOTESPY,
    0 },
    { wxT("C/C++"), wxSTC_LEX_CPP,
    _T("*.c;*.cc;*.cpp;*.cxx;*.cs;*.h;*.hh;*.hpp;*.hxx;*.sma"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_CPP, STELexerWords_CPP_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP, 
    &STE_LexerPreproc_CPP,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC | STE_FOLD_ATELSE,
    0 },
    { wxT("HTML"), wxSTC_LEX_HTML,    
    _T("*.html;*.htm;*.shtml;*.htd;*.htt;*.cfm;*.tpl;*.dtd;*.hta"),
    //_T("*.html;*.htm;*.asp;*.shtml;*.htd;*.php3;*.phtml;*.php;*.htt;*.cfm;*.tpl;*.dtd;*.hta");
    STELexerStyles_HTML, STELexerStyles_HTML_COUNT,
    STELexerWords_HTML, STELexerWords_HTML_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT | STE_FOLD_HTML | STE_FOLD_HTMLPREP,
    0},
    { wxT("XML"), wxSTC_LEX_XML,   
    _T("*.xml;*.xsl;*.svg;*.xul;*.xsd;*.dtd;*.xslt;*.axl;*.xrc"),
    STELexerStyles_HTML, STELexerStyles_HTML_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT | STE_FOLD_HTML | STE_FOLD_HTMLPREP,
    0 },
    { wxT("Perl"), wxSTC_LEX_PERL,
    _T("*.pl;*.pm;*.cgi;*.pod"),
    STELexerStyles_PERL, STELexerStyles_PERL_COUNT,
    STELexerWords_PERL, STELexerWords_PERL_COUNT,
    &STE_LexerComments_PERL,
    NoBlocks, 
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("SQL"), wxSTC_LEX_SQL,
    _T("*.sql"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_SQL, STELexerWords_SQL_COUNT,
    NoComments,
    NoBlocks, 
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Visual Basic"), wxSTC_LEX_VB,
    _T("*.vb;*.bas;*.frm;*.cls;*.ctl;*.pag;*.dsr;*.dob"),
    STELexerStyles_VB, STELexerStyles_VB_COUNT,
    STELexerWords_VB, STELexerWords_VB_COUNT,
    &STE_LexerComments_VB,
    NoBlocks, 
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Properties"),wxSTC_LEX_PROPERTIES,
    _T("*.properties;*.ini;*.inf;*.reg;*.url;*.cfg;*.cnf;*.aut"),
    STELexerStyles_PROPERTIES, STELexerStyles_PROPERTIES_COUNT,
    NULL, 0,
    &STE_LexerComments_PROPERTIES,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("ErrorList"), wxSTC_LEX_ERRORLIST,
    _T("*.err"),
    STELexerStyles_ERRORLIST, STELexerStyles_ERRORLIST_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("Makefile"), wxSTC_LEX_MAKEFILE,
    _T("Makefile;makefile.*,configure.*;*.mak"),
    STELexerStyles_MAKEFILE, STELexerStyles_MAKEFILE_COUNT,
    NULL, 0,
    &STE_LexerComments_MAKEFILE,
    NoBlocks, 
    &STE_LexerPreproc_MAKEFILE,
    0,
    0 },
    { wxT("Batch"), wxSTC_LEX_BATCH,
    _T("*.bat;*.cmd;*.nt"),
    STELexerStyles_BATCH, STELexerStyles_BATCH_COUNT,
    STELexerWords_BATCH, STELexerWords_BATCH_COUNT,
    &STE_LexerComments_BATCH,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("XCode"), wxSTC_LEX_XCODE,
    _T(""),
    STELexerStyles_HTML, STELexerStyles_HTML_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("LaTex"), wxSTC_LEX_LATEX,
    _T("*.tex;*.sty"),
    STELexerStyles_LATEX, STELexerStyles_LATEX_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("Lua"), wxSTC_LEX_LUA,
    _T("*.lua"),
    STELexerStyles_LUA, STELexerStyles_LUA_COUNT,
    STELexerWords_LUA, STELexerWords_LUA_COUNT,
    &STE_LexerComments_LUA,
    NoBlocks, 
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Diff"), wxSTC_LEX_DIFF,
    _T("*.diff;*.patch"),
    STELexerStyles_DIFF, STELexerStyles_DIFF_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks, 
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Conf"), wxSTC_LEX_CONF,
    _T("*.conf"),
    STELexerStyles_CONF, STELexerStyles_CONF_COUNT,
    STELexerWords_CONF, STELexerWords_CONF_COUNT,
    NoComments,
    NoBlocks, 
    NoPreproc,
    0,
    0 },
    { wxT("Pascal"), wxSTC_LEX_PASCAL,
    _T("*.pas;*.inc;*.pp"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_PASCAL, STELexerWords_PASCAL_COUNT,
    NoComments,
    &STE_LexerBlock_PASCAL,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC,
    0 },
    { wxT("Avenue"), wxSTC_LEX_AVE,
    _T("*.ave"),
    STELexerStyles_AVE, STELexerStyles_AVE_COUNT,
    STELexerWords_AVE, STELexerWords_AVE_COUNT,
    &STE_LexerComments_AVE,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Ada"), wxSTC_LEX_ADA,
    wxT("*.ads;*.adb"),
    STELexerStyles_ADA, STELexerStyles_ADA_COUNT,
    STELexerWords_ADA, STELexerWords_ADA_COUNT,
    &STE_LexerComments_ADA,
    &STE_LexerBlock_ADA,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Lisp"), wxSTC_LEX_LISP,
    _T("*.lsp;*.lisp"),
    STELexerStyles_LISP, STELexerStyles_LISP_COUNT,
    STELexerWords_LISP, STELexerWords_LISP_COUNT,
    &STE_LexerComments_LISP,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Ruby"), wxSTC_LEX_RUBY,
    _T("*.rb"),
    STELexerStyles_PYTHON, STELexerStyles_PYTHON_COUNT,
    STELexerWords_RUBY, STELexerWords_RUBY_COUNT,
    &STE_LexerComments_RUBY,
    &STE_LexerBlock_RUBY,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Eiffel"), wxSTC_LEX_EIFFEL,
    _T("*.e"),
    STELexerStyles_EIFFEL, STELexerStyles_EIFFEL_COUNT,
    STELexerWords_EIFFEL, STELexerWords_EIFFEL_COUNT,
    NoComments,
    &STE_LexerBlock_EIFFEL,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("EiffelKW"), wxSTC_LEX_EIFFELKW,
    _T("*.e"),
    STELexerStyles_EIFFEL, STELexerStyles_EIFFEL_COUNT,
    STELexerWords_EIFFEL, STELexerWords_EIFFEL_COUNT,
    NoComments,
    &STE_LexerBlock_EIFFEL,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("TCL"), wxSTC_LEX_TCL,
    _T("*.tcl"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_TCL, STELexerWords_TCL_COUNT,
    &STE_LexerComments_TCL,
    &STE_LexerBlock_TCL,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC,
    0 },
    { wxT("NNCronTab"), wxSTC_LEX_NNCRONTAB,
    _T("*.tab;*.spf"),
    STELexerStyles_NNCRONTAB, STELexerStyles_NNCRONTAB_COUNT,
    STELexerWords_NNCRONTAB, STELexerWords_NNCRONTAB_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Bullant"), wxSTC_LEX_BULLANT,
    _T("*.ant"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_BULLANT, STELexerWords_BULLANT_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT, // FIXME
    0 },
    { wxT("VB Script"), wxSTC_LEX_VBSCRIPT,
    _T("*.vbs;*.dsm"),
    STELexerStyles_VB, STELexerStyles_VB_COUNT,
    STELexerWords_VBSCRIPT, STELexerWords_VBSCRIPT_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT, // FIXME
    0 },
    { wxT("Active Server Pages (ASP)"), wxSTC_LEX_ASP,
    _T("*.asp"),
    STELexerStyles_HTML, STELexerStyles_HTML_COUNT,
    STELexerWords_ASP, STELexerWords_ASP_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT, // FIXME
    0 },
    { wxT("PHP"), wxSTC_LEX_PHP,
    _T("*.php3;*.phtml;*.php"),
    STELexerStyles_HTML, STELexerStyles_HTML_COUNT,
    STELexerWords_PHP, STELexerWords_PHP_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Baan"), wxSTC_LEX_BAAN,
    _T("*.bc;*.cln"),
    STELexerStyles_BAAN, STELexerStyles_BAAN_COUNT,
    STELexerWords_BAAN, STELexerWords_BAAN_COUNT,
    &STE_LexerComments_BAAN,
    NoBlocks,
    &STE_LexerPreproc_BAAN,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("Matlab"), wxSTC_LEX_MATLAB,
    _T("*.m"),
    STELexerStyles_MATLAB, STELexerStyles_MATLAB_COUNT,
    STELexerWords_MATLAB, STELexerWords_MATLAB_COUNT,
    &STE_LexerComments_MATLAB,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Scriptol"), wxSTC_LEX_SCRIPTOL,
    _T("*.sol"),
    STELexerStyles_SCRIPTOL, STELexerStyles_SCRIPTOL_COUNT,
    STELexerWords_SCRIPTOL, STELexerWords_SCRIPTOL_COUNT,
    &STE_LexerComments_SCRIPTOL,
    &STE_LexerBlock_SCRIPTOL,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("Asm"), wxSTC_LEX_ASM,
    _T("*.asm"),
    STELexerStyles_ASM, STELexerStyles_ASM_COUNT,
    STELexerWords_ASM, STELexerWords_ASM_COUNT,
    &STE_LexerComments_ASM,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Cpp Nocase"),wxSTC_LEX_CPPNOCASE,
    _T(""),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_CPP, STELexerWords_CPP_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Fortran"), wxSTC_LEX_FORTRAN,
    _T("*.f90;*.f95;*.f;*.for"),
    STELexerStyles_FORTRAN, STELexerStyles_FORTRAN_COUNT,
    STELexerWords_FORTRAN, STELexerWords_FORTRAN_COUNT,
    &STE_LexerComments_FORTRAN,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("Fortran 77"), wxSTC_LEX_F77,
    _T("*.f;*.for"),
    STELexerStyles_FORTRAN, STELexerStyles_FORTRAN_COUNT,
    STELexerWords_FORTRAN, STELexerWords_FORTRAN_COUNT,
    &STE_LexerComments_FORTRAN,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("Cascade Style Sheet (CSS)"), wxSTC_LEX_CSS,
    _T("*.css"),
    STELexerStyles_CSS, STELexerStyles_CSS_COUNT,
    STELexerWords_CSS, STELexerWords_CSS_COUNT,
    &STE_LexerComments_CSS,
    &STE_LexerBlock_CSS,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("PovRay"), wxSTC_LEX_POV,
    _T("*.pov"),
    STELexerStyles_POV, STELexerStyles_POV_COUNT,
    STELexerWords_POV, STELexerWords_POV_COUNT,
    &STE_LexerComments_POV,
    &STE_LexerBlock_POV,
    &STE_LexerPreproc_POV,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("Lout"), wxSTC_LEX_LOUT,
    _T("*.lt"),
    STELexerStyles_LOUT, STELexerStyles_LOUT_COUNT,
    STELexerWords_LOUT, STELexerWords_LOUT_COUNT,
    &STE_LexerComments_LOUT,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 },
    { wxT("EScript"), wxSTC_LEX_ESCRIPT,
    _T("*.src;*.em"),
    STELexerStyles_ESCRIPT, STELexerStyles_ESCRIPT_COUNT,
    STELexerWords_ESCRIPT, STELexerWords_ESCRIPT_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("PostScript"),wxSTC_LEX_PS,
    _T("*.ps"),
    STELexerStyles_PS, STELexerStyles_PS_COUNT,
    STELexerWords_PS, STELexerWords_PS_COUNT,
    &STE_LexerComments_PS,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("NSIS"), wxSTC_LEX_NSIS,
    _T("*.nsi;*.nsh"),
    STELexerStyles_NSIS, STELexerStyles_NSIS_COUNT,
    STELexerWords_NSIS, STELexerWords_NSIS_COUNT,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("MMixal"), wxSTC_LEX_MMIXAL,
    _T("*.mms"),
    STELexerStyles_MMIXAL, STELexerStyles_MMIXAL_COUNT,
    STELexerWords_MMIXAL, STELexerWords_MMIXAL_COUNT,
    &STE_LexerComments_MMIXAL,
    NoBlocks,
    NoPreproc,
    0,
    0 },
#if wxMINOR_VERSION > 4    
    { wxT("CLW"), wxSTC_LEX_CLW,
    _T(""),
    STELexerStyles_CLW, STELexerStyles_CLW_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("CLW Nocase"), wxSTC_LEX_CLWNOCASE,
    _T(""),
    STELexerStyles_CLW, STELexerStyles_CLW_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Lot"), wxSTC_LEX_LOT,
    _T(""),
    STELexerStyles_LOT, STELexerStyles_LOT_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("YAML"), wxSTC_LEX_YAML,
    _T(""),
    STELexerStyles_YAML, STELexerStyles_YAML_COUNT,
    NULL, 0,
    &STE_LexerComments_YAML,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Tex"), wxSTC_LEX_TEX,
    _T(""),
    STELexerStyles_TEX, STELexerStyles_TEX_COUNT,
    NULL, 0,
    &STE_LexerComments_TEX,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Metapost"), wxSTC_LEX_METAPOST,
    _T(""),
    STELexerStyles_METAPOST, STELexerStyles_METAPOST_COUNT,
    NULL, 0,
    &STE_LexerComments_METAPOST,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("PowerBasic"), wxSTC_LEX_POWERBASIC,
    _T(""),
    STELexerStyles_VB, STELexerStyles_VB_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Forth"), wxSTC_LEX_FORTH,
    _T(""),
    STELexerStyles_FORTH, STELexerStyles_FORTH_COUNT,
    NULL, 0,
    NoComments,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Erlang"), wxSTC_LEX_ERLANG,
    _T(""),
    STELexerStyles_ERLANG, STELexerStyles_ERLANG_COUNT,
    NULL, 0,
    &STE_LexerComments_ERLANG,
    NoBlocks,
    NoPreproc,
    0,
    0 },
    { wxT("Octave"), wxSTC_LEX_OCTAVE,
    _T(""),
    STELexerStyles_MATLAB, STELexerStyles_MATLAB_COUNT,
    NULL, 0,
    &STE_LexerComments_MATLAB,
    NoBlocks,
    NoPreproc,
    0,
    0 },
#endif // wxMINOR_VERSION > 4    
// ----------------------------------------------------------------------------
// derived lexers
    { wxT("Java"), wxSTC_LEX_CPP,
    _T("*.java"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_JAVA, STELexerWords_JAVA_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC,
    0 },
    { wxT("JavaScript"), wxSTC_LEX_CPP,
    _T("*.js"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_JAVASCRIPT, STELexerWords_JAVASCRIPT_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC,
    0 },
    { wxT("Bash"), wxSTC_LEX_PERL,
    _T("*.sh;*.bsh"),
    STELexerStyles_PERL, STELexerStyles_PERL_COUNT,
    STELexerWords_BASH, STELexerWords_BASH_COUNT,
    &STE_LexerComments_PERL,
    NoBlocks,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("RC"), wxSTC_LEX_CPP,
    _T("*.rc;*.rc2;*.dlg"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_RC, STELexerWords_RC_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC,
    0 },
    { wxT("CS"), wxSTC_LEX_CPP,
    _T("*.cs"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_CS, STELexerWords_CS_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT,
    0 },
    { wxT("IDL"), wxSTC_LEX_CPP,
    _T("*.idl;*.odl"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_IDL, STELexerWords_IDL_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP,
    NoPreproc,
    STE_FOLD_COMMENT | STE_FOLD_COMPACT | STE_FOLD_PREPROC,
    0 },
    { wxT("PL-SQL"), wxSTC_LEX_CPP,
    _T("*.spec;*.body;*.sps;*.spb;*.sf;*.sp"),
    STELexerStyles_CPP, STELexerStyles_CPP_COUNT,
    STELexerWords_PLSQL, STELexerWords_PLSQL_COUNT,
    &STE_LexerComments_CPP,
    &STE_LexerBlock_CPP,
    NoPreproc,
    STE_FOLD_COMPACT,
    0 }
};

//----------------------------------------------------------------------------
// StyledTextEditorPrefBase
//----------------------------------------------------------------------------
class StyledTextEditorPrefBase_RefData : public wxObjectRefData
{
public:
    StyledTextEditorPrefBase_RefData() { }
    virtual ~StyledTextEditorPrefBase_RefData() { m_editors.Empty(); }

    wxArrayPtrVoid m_editors;
};

#define M_BASEDATA ((StyledTextEditorPrefBase_RefData *)m_refData)

int StyledTextEditorPrefBase::GetEditorCount() const
{
    wxCHECK_MSG(Ok(), 0, wxT("StyledTextEditorPrefBase not created"));
    return M_BASEDATA->m_editors.GetCount();
}

int StyledTextEditorPrefBase::FindEditor(StyledTextEditor* editor) const
{
    wxCHECK_MSG(Ok(), wxNOT_FOUND, wxT("StyledTextEditorPrefBase not created"));
    return M_BASEDATA->m_editors.Index(editor);
}

StyledTextEditor *StyledTextEditorPrefBase::GetEditor(int n) const
{
    wxCHECK_MSG(Ok(), NULL, wxT("StyledTextEditorPrefBase not created"));
    return (StyledTextEditor*)M_BASEDATA->m_editors[n];
}

void StyledTextEditorPrefBase::UpdateAllEditors()
{
    wxCHECK_RET(Ok(), wxT("StyledTextEditorPrefBase not created"));
    size_t n, count = GetEditorCount();
    for (n = 0; n<count; n++)
        UpdateEditor((StyledTextEditor*)M_BASEDATA->m_editors[n]);
}

void StyledTextEditorPrefBase::RegisterEditor(StyledTextEditor *editor)
{
    wxCHECK_RET(Ok(), wxT("StyledTextEditorPrefBase not created"));
    wxCHECK_RET(editor, wxT("Invalid editor"));

    // not an error, just let them do it to avoid having to check
    if (!HasEditor(editor))
        M_BASEDATA->m_editors.Add(editor);

    UpdateEditor(editor);
}
void StyledTextEditorPrefBase::RemoveEditor(StyledTextEditor *editor)
{
    wxCHECK_RET(Ok(), wxT("StyledTextEditorPrefBase not created"));
    wxCHECK_RET(editor, wxT("Invalid editor"));

    // not an error, if not found allows for this to be called in destructor
    int index = FindEditor(editor);
    if (index != wxNOT_FOUND)
        M_BASEDATA->m_editors.RemoveAt(index);
}

//----------------------------------------------------------------------------
// StyledTextEditorPrefs
//----------------------------------------------------------------------------
static wxArrayString s_STE_PrefNames;
static wxArrayInt    s_STE_PrefValues;

// Simple run once class to init prefs
class StyledTextEditorPrefsInit
{
public:
    StyledTextEditorPrefsInit()
    {
        s_STE_PrefNames.Alloc(STE_PREF_MAX);
        s_STE_PrefValues.Alloc(STE_PREF_MAX);

        StyledTextEditorPrefs prefs(FALSE);
        prefs.AddInitPref(wxT("SyntaxHilight"),      1);
        prefs.AddInitPref(wxT("WrapMode"),           wxSTC_WRAP_NONE);
        prefs.AddInitPref(wxT("Zoom"),               0);
        prefs.AddInitPref(wxT("ViewEOL"),            0);
        prefs.AddInitPref(wxT("ViewWhitespace"),     wxSTC_WS_INVISIBLE);
        prefs.AddInitPref(wxT("IndentGuides"),       1);
        prefs.AddInitPref(wxT("EdgeMode"),           wxSTC_EDGE_LINE);
        prefs.AddInitPref(wxT("EdgeColumn"),         80);
        prefs.AddInitPref(wxT("ViewLineMargin"),     0);
        prefs.AddInitPref(wxT("ViewMarkerMargin"),   0);
        prefs.AddInitPref(wxT("ViewFoldMargin"),     1);
        prefs.AddInitPref(wxT("UseTabs"),            0);
        prefs.AddInitPref(wxT("TabIndents"),         1);
        prefs.AddInitPref(wxT("TabWidth"),           4);
        prefs.AddInitPref(wxT("IndentWidth"),        4);
        prefs.AddInitPref(wxT("BackSpaceUnindents"), 1);
        prefs.AddInitPref(wxT("AutoIndent"),         1);
        prefs.AddInitPref(wxT("CaretLineVisible"),   1);
        prefs.AddInitPref(wxT("CaretWidth"),         1);
        prefs.AddInitPref(wxT("CaretPeriod"),        500);
        prefs.AddInitPref(wxT("EOLMode"),
#if defined(__WXMSW__) || defined(__WXPM__)
                                                     wxSTC_EOL_CRLF);
#elif defined(__WXMAC__) && !defined(__DARWIN__)
                                                     wxSTC_EOL_CR);
#else
                                                     wxSTC_EOL_LF);
#endif
        prefs.AddInitPref(wxT("PrintMagnification"), -2);
        prefs.AddInitPref(wxT("PrintColourMode"),    wxSTC_PRINT_COLOURONWHITE);
        prefs.AddInitPref(wxT("PrintWrapMode"),      wxSTC_WRAP_WORD);
        prefs.AddInitPref(wxT("FoldCompact"),        1);
        prefs.AddInitPref(wxT("FoldStyle"),          STE_FOLDSTYLE_SQUARES);
    }
};
static StyledTextEditorPrefsInit s_STEPrefsInit;

wxString StyledTextEditorPrefs::GetPrefName(int pref) const
{
    wxCHECK_MSG((pref >= 0) && (pref < GetInitPrefCount()), wxEmptyString,
                wxT("Invalid pref id in StyledTextEditorPrefs::GetPrefName"));
    return s_STE_PrefNames[pref];
}
int StyledTextEditorPrefs::GetInitPrefValue(int pref) const
{
    wxCHECK_MSG((pref >= 0) && (pref < GetInitPrefCount()), 0,
                wxT("Invalid pref id in StyledTextEditorPrefs::GetInitPrefValue"));
    return s_STE_PrefValues[pref];
}
void StyledTextEditorPrefs::SetInitPrefValue(int pref, int value) const
{
    wxCHECK_RET((pref >= 0) && (pref < GetInitPrefCount()),
                wxT("Invalid pref id in StyledTextEditorPrefs::SetInitPrefValue"));
    s_STE_PrefValues[pref] = value;
}

int StyledTextEditorPrefs::AddInitPref(const wxString &pref, int value) const
{
    s_STE_PrefNames.Add(pref);
    s_STE_PrefValues.Add(value);
    return s_STE_PrefValues.GetCount() - 1;
}

int StyledTextEditorPrefs::GetInitPrefCount() const
{
    return s_STE_PrefValues.GetCount();
}

class StyledTextEditorPref_RefData : public StyledTextEditorPrefBase_RefData
{
public:
    StyledTextEditorPref_RefData()
    {
        m_prefs = s_STE_PrefValues;
    }

    wxArrayInt m_prefs;
};

#define M_PREFDATA ((StyledTextEditorPref_RefData *)m_refData)

bool StyledTextEditorPrefs::Create()
{
    UnRef();
    m_refData = new StyledTextEditorPref_RefData();
    return TRUE;
}

bool StyledTextEditorPrefs::Create(const StyledTextEditorPrefs &prefs)
{
    UnRef();
    Ref(prefs);
    return TRUE;
}

bool StyledTextEditorPrefs::Create(StyledTextEditor *editor)
{
    wxCHECK_MSG(editor, FALSE, wxT("Invalid editor in StyledTextEditorPrefs::Create"));

    UnRef();
    m_refData = new StyledTextEditorPref_RefData();

    //M_PREFDATA->m_prefs[STE_PREF_SYNTAXHILIGHT]  = editor.Get???
    M_PREFDATA->m_prefs[STE_PREF_WRAPMODE]       = editor->GetWrapMode();
    M_PREFDATA->m_prefs[STE_PREF_ZOOM]           = editor->GetZoom();

    M_PREFDATA->m_prefs[STE_PREF_VIEWEOL]        = editor->GetViewEOL();
    M_PREFDATA->m_prefs[STE_PREF_VIEWWHITESPACE] = editor->GetViewWhiteSpace();

    M_PREFDATA->m_prefs[STE_PREF_INDENTGUIDES]   = editor->GetIndentationGuides();
    M_PREFDATA->m_prefs[STE_PREF_EDGEMODE]       = editor->GetEdgeMode();
    M_PREFDATA->m_prefs[STE_PREF_EDGECOLUMN]     = editor->GetEdgeColumn();

    M_PREFDATA->m_prefs[STE_PREF_VIEWLINEMARGIN]   = (editor->GetMarginType(StyledTextEditor::marginNumber) == wxSTC_MARGIN_NUMBER) &&
                                                     (editor->GetMarginWidth(StyledTextEditor::marginNumber) > 0);
    M_PREFDATA->m_prefs[STE_PREF_VIEWMARKERMARGIN] = (editor->GetMarginType(StyledTextEditor::marginMarker) == wxSTC_MARGIN_SYMBOL) &&
                                                     (editor->GetMarginWidth(StyledTextEditor::marginMarker) > 0);
    M_PREFDATA->m_prefs[STE_PREF_VIEWFOLDMARGIN]   = (editor->GetMarginType(StyledTextEditor::marginFold) == wxSTC_MARGIN_SYMBOL) &&
                                                     (editor->GetMarginMask(StyledTextEditor::marginFold) == (long)wxSTC_MASK_FOLDERS) &&
                                                     (editor->GetMarginWidth(StyledTextEditor::marginFold) > 0);

    M_PREFDATA->m_prefs[STE_PREF_USETABS]            = editor->GetUseTabs();
    M_PREFDATA->m_prefs[STE_PREF_TABINDENTS]         = editor->GetTabIndents();
    M_PREFDATA->m_prefs[STE_PREF_TABWIDTH]           = editor->GetTabWidth();
    M_PREFDATA->m_prefs[STE_PREF_INDENTWIDTH]        = editor->GetIndent();
    M_PREFDATA->m_prefs[STE_PREF_BACKSPACEUNINDENTS] = editor->GetBackSpaceUnIndents();

    M_PREFDATA->m_prefs[STE_PREF_CARETLINEVISIBLE]   = editor->GetCaretLineVisible();
    M_PREFDATA->m_prefs[STE_PREF_CARETWIDTH]         = editor->GetCaretWidth();
    M_PREFDATA->m_prefs[STE_PREF_CARETPERIOD]        = editor->GetCaretPeriod();

    M_PREFDATA->m_prefs[STE_PREF_EOLMODE]            = editor->GetEOLMode();

    M_PREFDATA->m_prefs[STE_PREF_PRINTMAGNIFICATION] = editor->GetPrintMagnification();
    M_PREFDATA->m_prefs[STE_PREF_PRINTCOLOURMODE]    = editor->GetPrintColourMode();
    M_PREFDATA->m_prefs[STE_PREF_PRINTWRAPMODE]      = editor->GetPrintWrapMode();

    // STE_PREF_FOLDSTYLE

    return TRUE;
}

void StyledTextEditorPrefs::Copy(const StyledTextEditorPrefs &other)
{
    wxCHECK_RET(other.Ok(), wxT("Prefs not created"));
    if (!Ok()) Create();
    StyledTextEditorPref_RefData *otherPrefData = (StyledTextEditorPref_RefData*)other.GetRefData();
    M_PREFDATA->m_prefs = otherPrefData->m_prefs;
}

void StyledTextEditorPrefs::Reset()
{
    wxCHECK_RET(Ok(), wxT("Prefs not created"));
    Create();
}

void StyledTextEditorPrefs::AppendAddedInitPrefs()
{
    wxCHECK_RET(Ok(), wxT("Prefs not created"));
    for (size_t n=M_PREFDATA->m_prefs.GetCount(); n<s_STE_PrefValues.GetCount(); n++)
        M_PREFDATA->m_prefs.Add(s_STE_PrefValues[n]);
}

int StyledTextEditorPrefs::GetPrefCount() const
{
    wxCHECK_MSG(Ok(), 0, wxT("Prefs not created"));
    return M_PREFDATA->m_prefs.GetCount();
}

int StyledTextEditorPrefs::GetPref(int pref) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Prefs not created"));
    wxCHECK_MSG((pref >= 0) && (pref < GetPrefCount()), 0,
                wxT("Invalid pref id in StyledTextEditorPrefs::GetPref"));
    return M_PREFDATA->m_prefs[pref];
}
bool StyledTextEditorPrefs::SetPref(int pref, int value, bool update)
{
    wxCHECK_MSG(Ok(), FALSE, wxT("Prefs not created"));
    wxCHECK_MSG((pref >= 0) && (pref < GetPrefCount()), FALSE,
                wxT("Invalid pref id in StyledTextEditorPrefs::SetPref"));
    M_PREFDATA->m_prefs[pref] = value;

    if (update)
        UpdateAllEditors(); // FIXME win_id == ID_STE_PREF_SYNTAXHILIGHT);

    return TRUE;
}

void StyledTextEditorPrefs::UpdateEditor(StyledTextEditor *editor)
{
    wxCHECK_RET(Ok(), wxT("Prefs not created"));
    wxCHECK_RET(editor, wxT("Invalid StyledTextEditor"));
    int width = 0;

    // STE_PREF_SYNTAXHILIGHT
    if (editor->GetWrapMode() != GetPref(STE_PREF_WRAPMODE))
        editor->SetWrapMode(GetPref(STE_PREF_WRAPMODE));
    if (editor->GetZoom() != GetPref(STE_PREF_ZOOM))
        editor->SetZoom(GetPref(STE_PREF_ZOOM));

    if (editor->GetViewEOL() != GetPrefBool(STE_PREF_VIEWEOL))
        editor->SetViewEOL(GetPrefBool(STE_PREF_VIEWEOL));
    if (editor->GetViewWhiteSpace() != GetPref(STE_PREF_VIEWWHITESPACE))
        editor->SetViewWhiteSpace(GetPref(STE_PREF_VIEWWHITESPACE));

    if (editor->GetIndentationGuides() != GetPrefBool(STE_PREF_INDENTGUIDES))
        editor->SetIndentationGuides(GetPrefBool(STE_PREF_INDENTGUIDES));
    if (editor->GetEdgeMode() != GetPref(STE_PREF_EDGEMODE))
        editor->SetEdgeMode(GetPref(STE_PREF_EDGEMODE));
    if (editor->GetEdgeColumn() != GetPref(STE_PREF_EDGECOLUMN))
        editor->SetEdgeColumn(GetPref(STE_PREF_EDGECOLUMN));

    if (editor->GetMarginType(StyledTextEditor::marginNumber) != wxSTC_MARGIN_NUMBER)
        editor->SetMarginType(StyledTextEditor::marginNumber, wxSTC_MARGIN_NUMBER);
    width = GetPrefBool(STE_PREF_VIEWLINEMARGIN) ? editor->TextWidth(wxSTC_STYLE_LINENUMBER, wxT("_999999")) : 0;
    if (editor->GetMarginWidth(StyledTextEditor::marginNumber) != width)
        editor->SetMarginWidth(StyledTextEditor::marginNumber, width);

    if (editor->GetMarginType(StyledTextEditor::marginMarker) != wxSTC_MARGIN_SYMBOL)
        editor->SetMarginType(StyledTextEditor::marginMarker, wxSTC_MARGIN_SYMBOL);
    width = GetPrefBool(STE_PREF_VIEWMARKERMARGIN) ? 16 : 0;
    if (editor->GetMarginWidth(StyledTextEditor::marginNumber) != width)
        editor->SetMarginWidth(StyledTextEditor::marginMarker, width);

    bool fold = GetPrefBool(STE_PREF_VIEWFOLDMARGIN);
               //&& (editor->GetEditorLangs() && editor->GetEditorLangs()->GetFolds(editor->GetLanguageId()));
    if (editor->GetMarginType(StyledTextEditor::marginFold) != wxSTC_MARGIN_SYMBOL)
        editor->SetMarginType(StyledTextEditor::marginFold, wxSTC_MARGIN_SYMBOL);
    if (editor->GetMarginMask(StyledTextEditor::marginFold) != int(wxSTC_MASK_FOLDERS))
        editor->SetMarginMask(StyledTextEditor::marginFold, wxSTC_MASK_FOLDERS);
    if (editor->GetMarginSensitive(StyledTextEditor::marginFold) != TRUE)
        editor->SetMarginSensitive(StyledTextEditor::marginFold, TRUE);
    width = fold ? 16 : 0;
    if (editor->GetMarginWidth(StyledTextEditor::marginFold) != width)
        editor->SetMarginWidth(StyledTextEditor::marginFold, width);

    if (editor->GetUseTabs() != GetPrefBool(STE_PREF_USETABS))
        editor->SetUseTabs(GetPrefBool(STE_PREF_USETABS));
    if (editor->GetTabIndents() != GetPrefBool(STE_PREF_TABINDENTS))
        editor->SetTabIndents(GetPrefBool(STE_PREF_TABINDENTS));
    if (editor->GetTabWidth() != GetPref(STE_PREF_TABWIDTH))
        editor->SetTabWidth(GetPref(STE_PREF_TABWIDTH));
    if (editor->GetIndent() != GetPref(STE_PREF_INDENTWIDTH))
        editor->SetIndent(GetPref(STE_PREF_INDENTWIDTH));
    if (editor->GetBackSpaceUnIndents() != GetPrefBool(STE_PREF_BACKSPACEUNINDENTS))
        editor->SetBackSpaceUnIndents(GetPrefBool(STE_PREF_BACKSPACEUNINDENTS));
    // STE_PREF_AUTOINDENT

    if (editor->GetCaretLineVisible() != GetPrefBool(STE_PREF_CARETLINEVISIBLE))
        editor->SetCaretLineVisible(GetPrefBool(STE_PREF_CARETLINEVISIBLE));
    if (editor->GetCaretWidth() != GetPref(STE_PREF_CARETWIDTH))
        editor->SetCaretWidth(GetPref(STE_PREF_CARETWIDTH));
    if (editor->GetCaretPeriod() != GetPref(STE_PREF_CARETPERIOD))
        editor->SetCaretPeriod(GetPref(STE_PREF_CARETPERIOD));

    if (editor->GetEOLMode() != GetPref(STE_PREF_EOLMODE))
        editor->SetEOLMode(GetPref(STE_PREF_EOLMODE));

    if (editor->GetPrintMagnification() != GetPref(STE_PREF_PRINTMAGNIFICATION))
        editor->SetPrintMagnification(GetPref(STE_PREF_PRINTMAGNIFICATION));
    if (editor->GetPrintColourMode() != GetPref(STE_PREF_PRINTCOLOURMODE))
        editor->SetPrintColourMode(GetPref(STE_PREF_PRINTCOLOURMODE));
    if (editor->GetPrintWrapMode() != GetPref(STE_PREF_PRINTWRAPMODE))
        editor->SetPrintWrapMode(GetPref(STE_PREF_PRINTWRAPMODE));

    editor->SetProperty(wxT("fold.compact"), GetPrefBool(STE_PREF_FOLDCOMPACT) ? wxT("1") : wxT("0"));

    SetEditorFoldStyle(editor, GetPref(STE_PREF_FOLDSTYLE));
}

bool StyledTextEditorPrefs::SetEditorFoldStyle(StyledTextEditor *editor, int fold_style) const
{
    // Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>
    switch (fold_style)
    {
        case STE_FOLDSTYLE_ARROWS : // "..." for contracted folders, arrow pointing down for expanded
        {
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_ARROWDOWN, *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_DOTDOTDOT, *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_EMPTY,     *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_EMPTY,     *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_DOTDOTDOT, *wxBLACK, *wxWHITE);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_ARROWDOWN, *wxBLACK, *wxWHITE);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_EMPTY,     *wxBLACK, *wxBLACK);
/*
            // Arrow pointing right for contracted folders, arrow pointing down for expanded
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_ARROWDOWN, *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_ARROW, *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_EMPTY, *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_EMPTY, *wxBLACK, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
*/
            break;
        }
        case STE_FOLDSTYLE_CIRCLES : // Like a flattened tree control using circular headers and curved joins
        {
            wxColour grey(0x40, 0x40, 0x40);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_CIRCLEMINUS,  *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_CIRCLEPLUS,   *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_VLINE,        *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_LCORNERCURVE, *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_CIRCLEPLUSCONNECTED,  *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_CIRCLEMINUSCONNECTED, *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_TCORNERCURVE, *wxWHITE, grey);
            break;
        }
        case STE_FOLDSTYLE_SQUARES : // Like a flattened tree control using square headers
        {
            wxColour grey(0x80, 0x80, 0x80);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_BOXMINUS, *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_BOXPLUS,  *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_VLINE,    *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_LCORNER,  *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_BOXPLUSCONNECTED,  *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_BOXMINUSCONNECTED, *wxWHITE, grey);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_TCORNER,  *wxWHITE, grey);
            break;
        }
        case STE_FOLDSTYLE_PLUSMINUS : // Plus for contracted folders, minus for expanded
        {
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_MINUS, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_PLUS,  *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            editor->MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            break;
        }
        default : return FALSE; // unknown
    }

    return TRUE;
}

#define STE_MM StyledTextEditorMenuManager
#define MENU_IDVAL(menu_id) menu_id, GetPrefByIDBool(menu_id)
#define MENU_FIND_CHECK_ENABLE(menu_id, enabled) \
                { wxMenuItem *item = menu->FindItem(menu_id); \
                  if (item) { item->Check(GetPrefByIDBool(menu_id)); item->Enable(enabled); } }

void StyledTextEditorPrefs::UpdateMenuToolItems(wxMenu *menu, wxMenuBar *menuBar,
                                                wxToolBar *toolBar)
{
    wxCHECK_RET(Ok(), wxT("Prefs not created"));
    if (!menu && !menuBar && !toolBar) return;

    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_VIEWEOL));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_EDGEMODE));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_VIEWLINEMARGIN));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_VIEWFOLDMARGIN));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_VIEWMARKERMARGIN));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_VIEWWHITESPACE));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_WRAPMODE));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_USETABS));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_TABINDENTS));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_BACKSPACEUNINDENTS));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_AUTOINDENT));
    STE_MM::DoCheckItem(menu, menuBar, toolBar, MENU_IDVAL(ID_STE_PREF_INDENTGUIDES));

    // FIXME - enable menu items per editor
    //MENU_FIND_CHECK_ENABLE(ID_STE_PREF_SYNTAXHILIGHT, TRUE);
}

void StyledTextEditorPrefs::LoadConfig( wxConfigBase &config,
                                        const wxString &configRoot,
                                        const wxString &configGroup )
{
    wxCHECK_RET(Ok(), wxT("Prefs not created"));
    wxString key = configRoot + configGroup + wxT("/");

    long val = 0;
    int n, count = GetPrefCount();
    for (n = 0; n<count; n++)
    {
        if (config.Read(key + GetPrefName(n), &val))
            M_PREFDATA->m_prefs[n] = (int)val;
    }
}

void StyledTextEditorPrefs::SaveConfig( wxConfigBase &config,
                                        const wxString &configRoot,
                                        const wxString &configGroup ) const
{
    wxCHECK_RET(Ok(), wxT("Prefs not created"));
    wxString key = configRoot + configGroup + wxT("/");

    int n, count = GetPrefCount();
    for (n = 0; n<count; n++)
        config.Write(key + GetPrefName(n), M_PREFDATA->m_prefs[n]);
}

//----------------------------------------------------------------------------
// StyledTextEditorStyles
//----------------------------------------------------------------------------
wxSTEPairArrayIntString s_STE_PairArrayStyles;

// Simple run once class to initialize the default styles
class StyledTextEditorStylesInit
{
public:
    StyledTextEditorStylesInit()
    {
        wxArrayInt    &keyArr = s_STE_PairArrayStyles.GetKeys();
        wxArrayString &valArr = s_STE_PairArrayStyles.GetValues();

        // automatically generated from DumpInternalStyleStrings for faster startup
        keyArr.Alloc(46); valArr.Alloc(46);
        keyArr.Add(0); valArr.Add(wxT("Default text,0,ffffff,courier,c,0,0,7,1"));
        keyArr.Add(1); valArr.Add(wxT("Keyword 1,ff0000,ffffff,courier,c,0,1c,7,1"));
        keyArr.Add(2); valArr.Add(wxT("Keyword 2,aa0000,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(3); valArr.Add(wxT("Keyword 3,6f4242,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(4); valArr.Add(wxT("Keyword 4,aaaa00,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(5); valArr.Add(wxT("Keyword 5,2f2f2f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(6); valArr.Add(wxT("Keyword 6,808080,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(7); valArr.Add(wxT("Comment,238e23,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(8); valArr.Add(wxT("Comment doc,238e23,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(9); valArr.Add(wxT("Comment line,238e23,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(10); valArr.Add(wxT("Special comment,238e23,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(11); valArr.Add(wxT("Character,9f9f9f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(12); valArr.Add(wxT("Character EOL,9f9f9f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(13); valArr.Add(wxT("String,2a2aa5,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(14); valArr.Add(wxT("String EOL,2a2aa5,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(15); valArr.Add(wxT("Delimiter,3232cc,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(16); valArr.Add(wxT("Punctuation,3232cc,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(17); valArr.Add(wxT("Operator,0,ffffff,courier,c,0,1c,7,1"));
        keyArr.Add(18); valArr.Add(wxT("Brace,4f2f4f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(19); valArr.Add(wxT("Command,ff0000,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(20); valArr.Add(wxT("Identifier,0,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(21); valArr.Add(wxT("Label,4f2f4f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(22); valArr.Add(wxT("Number,6b238e,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(23); valArr.Add(wxT("Parameter,4f2f4f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(24); valArr.Add(wxT("Regular expression,db70db,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(25); valArr.Add(wxT("UUID,db70db,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(26); valArr.Add(wxT("Value,db70db,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(27); valArr.Add(wxT("Preprocessor,808080,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(28); valArr.Add(wxT("Script,2f2f2f,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(29); valArr.Add(wxT("Error,ff,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(30); valArr.Add(wxT("Undefined,3232cc,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(31); valArr.Add(wxT("Unused,0,ffffff,courier,c,0,3e,7,1"));
        keyArr.Add(32); valArr.Add(wxT("Editor default,0,ffffff,courier,c,0,3e,7,1"));
        keyArr.Add(33); valArr.Add(wxT("Line numbers,0,c0c0c0,courier,c,0,38,7,1"));
        keyArr.Add(34); valArr.Add(wxT("Brace hilight,ff0000,ffffff,courier,c,0,1c,7,1"));
        keyArr.Add(35); valArr.Add(wxT("Brace mismatch,ff,ffffff,courier,c,0,1c,7,1"));
        keyArr.Add(36); valArr.Add(wxT("Control character,0,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(37); valArr.Add(wxT("Indent guide,808080,ffffff,courier,c,0,3c,7,1"));
        keyArr.Add(128); valArr.Add(wxT("Selection colour,ffffff,c0c0c0,courier,c,0,38,3,1"));
        keyArr.Add(129); valArr.Add(wxT("Whitespace colour,0,ffffff,courier,c,0,3e,3,1"));
        keyArr.Add(130); valArr.Add(wxT("Edge colour,c0c0c0,ffffff,courier,c,0,3c,1,1"));
        keyArr.Add(131); valArr.Add(wxT("Caret colour,0,f9f9f9,courier,c,0,3c,3,1"));
        keyArr.Add(132); valArr.Add(wxT("Fold margin colour,e0e0e0,ffffff,courier,c,0,38,3,1"));
        keyArr.Add(1000); valArr.Add(wxT("Indicator 0,7f00,ffffff,courier,c,1,3c,1,1"));
        keyArr.Add(1001); valArr.Add(wxT("Indicator 1,ff0000,ffffff,courier,c,2,3c,1,1"));
        keyArr.Add(1002); valArr.Add(wxT("Indicator 2,ff,ffffff,courier,c,0,3c,1,1"));

/*
        // Human readable format used to setup the initial default values
        // use StyledTextEditor::GetGlobalEditorStyles().DumpInternalStyleStrings(wxT("junk.txt"));
        StyledTextEditorStyles styles(FALSE);
        styles.SetInitStyle(STE_STYLE_TEXT,           _T("Default text"),     0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, 0, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_WORD1,          _T("Keyword 1"),        0xFF0000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOFONTSTYLE, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_WORD2,          _T("Keyword 2"),        0xAA0000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_WORD3,          _T("Keyword 3"),        0x6F4242, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_WORD4,          _T("Keyword 4"),        0xAAAA00, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_WORD5,          _T("Keyword 5"),        0x2F2F2F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_WORD6,          _T("Keyword 6"),        0x808080, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_COMMENT,        _T("Comment"),          0x238E23, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_COMMENTDOC,     _T("Comment doc"),      0x238E23, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_COMMENTLINE,    _T("Comment line"),     0x238E23, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_COMMENT_SPECIAL,_T("Special comment"),  0x238E23, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_CHARACTER,      _T("Character"),        0x9F9F9F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_CHARACTEREOL,   _T("Character EOL"),    0x9F9F9F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_STRING,         _T("String"),           0x2A2AA5, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_STRINGEOL,      _T("String EOL"),       0x2A2AA5, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_DELIMITER,      _T("Delimiter"),        0x3232CC, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_PUNCTUATION,    _T("Punctuation"),      0x3232CC, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_OPERATOR,       _T("Operator"),         0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOFONTSTYLE, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_BRACE,          _T("Brace"),            0x4F2F4F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_COMMAND,        _T("Command"),          0xFF0000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_IDENTIFIER,     _T("Identifier"),       0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_LABEL,          _T("Label"),            0x4F2F4F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_NUMBER,         _T("Number"),           0x6B238E, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_PARAMETER,      _T("Parameter"),        0x4F2F4F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_REGEX,          _T("Regular expression"),0xDB70DB, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_UUID,           _T("UUID"),             0xDB70DB, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_VALUE,          _T("Value"),            0xDB70DB, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_PREPROCESSOR,   _T("Preprocessor"),     0x808080, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_SCRIPT,         _T("Script"),           0x2F2F2F, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_ERROR,          _T("Error"),            0x0000FF, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_UNDEFINED,      _T("Undefined"),        0x3232CC, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(STE_STYLE_UNUSED,         _T("Unused"),           0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL|STE_STYLE_USEDEFAULT_FORECOLOUR, STE_STYLE_USES_ALL);
        styles.SetInitStyle(wxSTC_STYLE_DEFAULT,      _T("Editor default"),   0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL|STE_STYLE_USEDEFAULT_FORECOLOUR, STE_STYLE_USES_ALL);

        styles.SetInitStyle(wxSTC_STYLE_LINENUMBER,   _T("Line numbers"),     0x000000, 0xC0C0C0, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOBACKCOLOUR, STE_STYLE_USES_ALL);
        styles.SetInitStyle(wxSTC_STYLE_BRACELIGHT,   _T("Brace hilight"),    0xFF0000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOFONTSTYLE, STE_STYLE_USES_ALL);
        styles.SetInitStyle(wxSTC_STYLE_BRACEBAD,     _T("Brace mismatch"),   0x0000FF, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOFONTSTYLE, STE_STYLE_USES_ALL);
        styles.SetInitStyle(wxSTC_STYLE_CONTROLCHAR,  _T("Control character"),0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);
        styles.SetInitStyle(wxSTC_STYLE_INDENTGUIDE,  _T("Indent guide"),     0x808080, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_ALL);

        styles.SetInitStyle(STE_STYLE_SELECTION_COLOUR,  _T("Selection colour"),     0xFFFFFF, 0xC0C0C0, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOBACKCOLOUR, STE_STYLE_USES_COLOUR);
        styles.SetInitStyle(STE_STYLE_WHITESPACE_COLOUR, _T("Whitespace colour"),    0x000000, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_MASK, STE_STYLE_USES_COLOUR);
        styles.SetInitStyle(STE_STYLE_EDGE_COLOUR,       _T("Edge colour"),          0xC0C0C0, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_FORECOLOUR);
        styles.SetInitStyle(STE_STYLE_CARET_COLOUR,      _T("Caret colour"),         0x000000, 0xF9F9F9, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_ALL, STE_STYLE_USES_COLOUR);
        styles.SetInitStyle(STE_STYLE_FOLD_COLOUR,       _T("Fold margin colour"),   0xE0E0E0, 0xFFFFFF, STE_DEF_FACENAME, STE_DEF_FONTSIZE, 0, STE_STYLE_USEDEFAULT_NOBACKCOLOUR, STE_STYLE_USES_COLOUR);

        // defaults same as Scintilla's defaults
        styles.SetInitIndicator(STE_STYLE_INDIC_0, _T("Indicator 0"), 0x007F00, wxSTC_INDIC_SQUIGGLE);
        styles.SetInitIndicator(STE_STYLE_INDIC_1, _T("Indicator 1"), 0xFF0000, wxSTC_INDIC_TT);
        styles.SetInitIndicator(STE_STYLE_INDIC_2, _T("Indicator 2"), 0x0000FF, wxSTC_INDIC_PLAIN);
*/
    }
};
static StyledTextEditorStylesInit s_STEStylesInit;

wxString StyledTextEditorStyles::CreateInternalStyleString( const wxString &name,
                                                            int fore_colour, int back_colour,
                                                            const wxString &faceName,
                                                            int font_size, int ste_font_attr,
                                                            int use_default, int use_info ) const
{
    return wxString::Format( wxT("%s,%x,%x,%s,%x,%x,%x,%x"),
                             name.c_str(),
                             fore_colour, back_colour,
                             faceName.c_str(),
                             font_size, ste_font_attr,
                             use_default, use_info );
}

void StyledTextEditorStyles::SetInitStyle( int ste_style, const wxString &name,
                                           int fore, int back,
                                           const wxString &face,
                                           int size, int ste_font_attr,
                                           int use_default, int use_info ) const
{
    wxString styleString =
        CreateInternalStyleString( name, fore, back, face, size,
                                   ste_font_attr, use_default, use_info );

    s_STE_PairArrayStyles.SetValue(ste_style, styleString);
}

void StyledTextEditorStyles::SetInitIndicator( int ste_indic, const wxString &name,
                                               int forecolour, int style) const
{
    StyledTextEditorStyles::SetInitStyle(ste_indic, name, forecolour, 0xFFFFFF,
                    STE_DEF_FACENAME, STE_DEF_FONTSIZE, style,
            STE_STYLE_USEDEFAULT_ALL & (~STE_STYLE_USEDEFAULT_FORECOLOUR), STE_STYLE_USES_FORECOLOUR);
}

class StyledTextEditorStyles_RefData : public StyledTextEditorPrefBase_RefData
{
public:
    StyledTextEditorStyles_RefData()
    {
        m_pairArrayStyles = s_STE_PairArrayStyles;
    }

    wxSTEPairArrayIntString m_pairArrayStyles;
};

#define M_STYLEDATA ((StyledTextEditorStyles_RefData *)m_refData)

bool StyledTextEditorStyles::Create()
{
    UnRef();
    m_refData = new StyledTextEditorStyles_RefData();
    return TRUE;
}

bool StyledTextEditorStyles::Create(const StyledTextEditorStyles &styles)
{
    Ref(styles);
    return TRUE;
}

void StyledTextEditorStyles::Copy(const StyledTextEditorStyles &other)
{
    wxCHECK_RET(other.Ok(), wxT("Styles not created"));
    if (!Ok()) Create();
    StyledTextEditorStyles_RefData *otherStyleData = (StyledTextEditorStyles_RefData *)other.GetRefData();
    M_STYLEDATA->m_pairArrayStyles = otherStyleData->m_pairArrayStyles;
}

void StyledTextEditorStyles::Reset()
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    StyledTextEditorStyles defStyles;
    Copy(defStyles);
}

int StyledTextEditorStyles::GetStyleIndex(const wxString &name) const
{
    wxCHECK_MSG(Ok(), wxNOT_FOUND, wxT("Styles not created"));
    size_t count = M_STYLEDATA->m_pairArrayStyles.GetCount();
    for (size_t n=0; n<count; n++)
    {
        if (GetStringVal(STE_STYLE_IDX_NAME, M_STYLEDATA->m_pairArrayStyles.GetItemValue(n)) == name)
            return n;
    }

    return wxNOT_FOUND;
}

wxArrayInt StyledTextEditorStyles::GetStylesArray(bool get_all_styles) const
{
    wxArrayInt styles;
    wxCHECK_MSG(Ok(), styles, wxT("Styles not created"));

    size_t n, count = M_STYLEDATA->m_pairArrayStyles.GetCount();
    for (n = 0; n < count; n++)
    {
        int style_n = M_STYLEDATA->m_pairArrayStyles.GetItemKey(n);
        if ((style_n >= STE_STYLE_MAX) && !get_all_styles)
            break;

        styles.Add(style_n);
    }

    return styles;
}

void StyledTextEditorStyles::AppendAddedInitStyles()
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    size_t n, count = s_STE_PairArrayStyles.GetCount();
    for (n = 0; n < count; n++)
    {
        int ste_style = s_STE_PairArrayStyles.GetItemKey(n);
        if (!HasStyle(int(ste_style)))
            SetStyleString(ste_style, s_STE_PairArrayStyles.GetItemValue(n));
    }
}

int StyledTextEditorStyles::FindNthVal(int n, const wxString &style) const
{
    if (n == 0)
        return 0;

    int cnt = 0, len = style.Len();
    const wxChar *c = style.GetData();

    for (int i=0; i<len; i++, c++)
    {
        if (*c == wxT(','))
        {
            cnt++;
            if (cnt == n)
                return i+1;
        }
    }

    return wxNOT_FOUND;
}
wxString StyledTextEditorStyles::GetStringVal(int n, const wxString &style) const
{
    if (n == 0)
        return style.BeforeFirst(wxT(','));

    int len = style.Len();
    int pos = FindNthVal(n, style);
    wxCHECK_MSG(pos != wxNOT_FOUND, wxEmptyString, wxT("Invalid item in style"));

    return style.Right(len-pos).BeforeFirst(wxT(','));
}
int StyledTextEditorStyles::GetIntVal(int n, const wxString &style) const
{
    long val = 0;
    wxString valStr = GetStringVal(n, style);
    wxCHECK_MSG(valStr.ToLong(&val, 16), 0, wxT("Invalid number"));
    return (int)val;
}
void StyledTextEditorStyles::SetStringVal(int n, const wxString &val, wxString &style) const
{
    int pos = FindNthVal(n, style);
    wxCHECK_RET(pos != wxNOT_FOUND, wxT("Invalid tag"));
    style = style.Left(pos) + val + wxT(",") + style.Right(style.Len() - pos).AfterFirst(wxT(','));
}
void StyledTextEditorStyles::SetIntVal(int n, int val, wxString &style) const
{
    SetStringVal(n, wxString::Format(wxT("%x"),val), style);
}

int StyledTextEditorStyles::FindNthStyle(int style_n) const
{
    wxCHECK_MSG(Ok(), wxNOT_FOUND, wxT("Styles not created"));
    return M_STYLEDATA->m_pairArrayStyles.FindIndex(style_n);
}

wxString StyledTextEditorStyles::GetStyleString(int style_n, bool use_default) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Styles not created"));
    int n = FindNthStyle(style_n);

    if (n != wxNOT_FOUND)
        return M_STYLEDATA->m_pairArrayStyles.GetItemValue(n);

    if (use_default)
        return GetStyleString(0, FALSE);

    return wxEmptyString;
}

wxString StyledTextEditorStyles::GetStyleStringVal(int style_n, int nth, bool use_default) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Styles not created"));
    style_n = use_default && GetUseDefault(style_n, 1<<nth) ? 0 : style_n;
    return GetStringVal(nth, GetStyleString(style_n, TRUE));
}
int StyledTextEditorStyles::GetStyleIntVal(int style_n, int nth, bool use_default) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Styles not created"));
    style_n = use_default && GetUseDefault(style_n, 1<<nth) ? 0 : style_n;
    return GetIntVal(nth, GetStyleString(style_n, TRUE));
}
void StyledTextEditorStyles::SetStyleString(int style_n, const wxString &style)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    M_STYLEDATA->m_pairArrayStyles.SetValue(style_n, style);
}
void StyledTextEditorStyles::SetStyleStringVal(int style_n, int nth, const wxString &val)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    wxString style = GetStyleString(style_n, TRUE);
    SetStringVal(nth, val, style);
    SetStyleString(style_n, style);
}
void StyledTextEditorStyles::SetStyleIntVal(int style_n, int nth, int val)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    wxString style = GetStyleString(style_n, TRUE);
    SetIntVal(nth, val, style);
    SetStyleString(style_n, style);
}

wxColour StyledTextEditorStyles::GetForegroundColour(int style_n, bool use_default) const
{
    wxCHECK_MSG(Ok(), *wxBLACK, wxT("Styles not created"));
    return LONG_TO_WXCOLOUR(GetForegroundColourInt(style_n, use_default));
}
wxColour StyledTextEditorStyles::GetBackgroundColour(int style_n, bool use_default) const
{
    wxCHECK_MSG(Ok(), *wxWHITE, wxT("Styles not created"));
    return LONG_TO_WXCOLOUR(GetBackgroundColourInt(style_n, use_default));
}
wxFont StyledTextEditorStyles::GetFont(int style_n, bool use_default) const
{
    wxCHECK_MSG(Ok(), wxFont(STE_DEF_FONTSIZE, wxMODERN, wxNORMAL, wxNORMAL), wxT("Styles not created"));
    wxFont font(GetSize(style_n, use_default),
                wxMODERN, // unused using facename
                GetItalic(style_n, use_default) ? wxITALIC : wxNORMAL,
                GetBold(style_n, use_default) ? wxBOLD : wxNORMAL,
                GetUnderlined(style_n, use_default),
                GetFaceName(style_n, use_default));

    if (!font.Ok())  // oops this font works though
        return wxFont(STE_DEF_FONTSIZE, wxMODERN, wxNORMAL, wxNORMAL);

    return font;
}
int StyledTextEditorStyles::GetCase(int style_n, bool use_default) const
{
    int ste_font_attr = GetStyleIntVal(style_n, STE_STYLE_IDX_STYLE, use_default);

    if ((ste_font_attr & STE_STYLE_FONT_CASEUPPER) != 0)
        return wxSTC_CASE_UPPER;
    if ((ste_font_attr & STE_STYLE_FONT_CASELOWER) != 0)
        return wxSTC_CASE_LOWER;

    return wxSTC_CASE_MIXED;
}
/*
bool StyledTextEditorStyles::GetStyle( int style_n, bool do_use_default,
                                       wxString &name,
                                       int *fore_colour, int *back_colour,
                                       wxString &faceName,
                                       int *font_size, int *ste_font_attr,
                                       int *use_default,
                                       int *use_info ) const
{
    wxCHECK_MSG(Ok(), FALSE, wxT("Styles not created"));
    wxString style = GetStyleString(style_n, do_use_default);

    if (style.IsEmpty() && !do_use_default && (style_n != STE_STYLE_TEXT))
        return FALSE;
    else 
        return GetStyle(STE_STYLE_TEXT, FALSE, name, fore_colour, back_colour,
                        faceName, font_size, ste_font_attr, use_default, use_info);

    int idx = 0, len = style.Len();
    int last = 0;
    long val;
    const wxChar *c = style.GetData();

    for (int i=0; i<len; i++, c++)
    {
        if (*c == wxT(','))
        {
            switch (idx)
            {
                case STE_STYLE_IDX_NAME    : name = style.Mid(last, i-last); break;
                case STE_STYLE_IDX_FORE    : if (fore_colour && style.Mid(last, i-last).ToLong(&val, 16)) *fore_colour = (int)val; break;
                case STE_STYLE_IDX_BACK    : if (back_colour && style.Mid(last, i-last).ToLong(&val, 16)) *back_colour = (int)val; break;
                case STE_STYLE_IDX_FACE    : faceName = style.Mid(last, i-last); break;
                case STE_STYLE_IDX_SIZE    : if (font_size && style.Mid(last, i-last).ToLong(&val, 16)) *font_size = (int)val; break;
                case STE_STYLE_IDX_STYLE   : if (ste_font_attr && style.Mid(last, i-last).ToLong(&val, 16)) *ste_font_attr = (int)val; break;
                case STE_STYLE_IDX_USEDEF  : if (use_default && style.Mid(last, i-last).ToLong(&val, 16)) *use_default = (int)val; break;
                //case STE_STYLE_IDX_USEINFO : if (use_info && style.Mid(last, i-last).ToLong(&val, 16)) *use_info = (int)val; break;
                default : break;
            }
            idx++;
            last = i+1;
        }
    }

    if (use_info && style.Mid(last, len-last).ToLong(&val, 16)) *use_info = (int)val;

    return TRUE;
}
*/
void StyledTextEditorStyles::SetStyle( int style_n, const wxString &name,
                                       int fore, int back,
                                       const wxString &face,
                                       int size, int ste_font_attr,
                                       int use_default, int use_info )
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    SetStyleString(style_n,
        CreateInternalStyleString( name, fore, back, face, size,
                                   ste_font_attr, use_default, use_info ));
}

void StyledTextEditorStyles::SetForegroundColour(int style_n, const wxColour &colour)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    SetForegroundColourInt(style_n, WXCOLOUR_TO_LONG(colour));
}
void StyledTextEditorStyles::SetBackgroundColour(int style_n, const wxColour &colour)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    SetBackgroundColourInt(style_n, WXCOLOUR_TO_LONG(colour));
}
void StyledTextEditorStyles::SetFont(int style_n, const wxFont &font)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    wxCHECK_RET(font.Ok(), wxT("Invalid font"));

    SetFaceName(style_n, font.GetFaceName());
    SetSize(style_n, font.GetPointSize());

    int ste_font_attr  = font.GetWeight() == wxBOLD ? STE_STYLE_FONT_BOLD : 0;
        ste_font_attr |= font.GetStyle() != wxNORMAL ? STE_STYLE_FONT_ITALIC : 0;
        ste_font_attr |= font.GetUnderlined() ? STE_STYLE_FONT_UNDERL : 0;
    SetFontAttr(style_n, ste_font_attr);
}
void StyledTextEditorStyles::SetCase(int style_n, int lcase)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    int steCase = -1;

    switch (lcase)
    {
        case wxSTC_CASE_MIXED : steCase = STE_STYLE_FONT_CASEMIXED; break;
        case wxSTC_CASE_UPPER : steCase = STE_STYLE_FONT_CASEUPPER; break;
        case wxSTC_CASE_LOWER : steCase = STE_STYLE_FONT_CASELOWER; break;
    }

    wxCHECK_RET(steCase != -1, wxT("Invalid letter case for style"));
    int fontStyle = GetStyleIntVal(style_n, STE_STYLE_IDX_STYLE, TRUE);
    // Already set
    if ((fontStyle & steCase) != 0)
        return;

    // Clear old style
    fontStyle &= ~(STE_STYLE_FONT_CASEMIXED|STE_STYLE_FONT_CASEUPPER|STE_STYLE_FONT_CASELOWER);
    SetStyleIntVal(style_n, STE_STYLE_IDX_STYLE, fontStyle|steCase);
}

void StyledTextEditorStyles::SetUseDefault(int n, int mask, bool use_default)
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    int def = GetStyleIntVal(n, STE_STYLE_IDX_USEDEF);
    def = use_default ? (def | mask) : (def & (~mask));
    SetStyleIntVal(n, STE_STYLE_IDX_USEDEF, def);
}

void StyledTextEditorStyles::SetEditorStyle( int stc_style, int ste_style,
                                             const StyledTextEditorStyles& steStyles,
                                             StyledTextEditor *editor) const
{
    wxCHECK_RET(steStyles.Ok(), wxT("Styles not created"));
    wxCHECK_RET(editor, wxT("Invalid editor"));

/*    
    int fore_colour=0, back_colour=0, font_size=12, ste_font_attr=0,use_default=0, use_info=0;
    wxString name, faceName;
    steStyles.GetStyle( ste_style, TRUE,
              name,
              &fore_colour, &back_colour,
              faceName,
              &font_size, &ste_font_attr,
              &use_default,
              &use_info );
    //wxPrintf(wxT("Style %d %d %s %x %x %s %d %d %d %d %d\n"), ste_style, ste_style_, name.c_str(), fore_colour, back_colour, faceName.c_str(), font_size, ste_font_attr, use_default, use_info);

    editor->StyleSetForeground(stc_style, LONG_TO_WXCOLOUR(fore_colour));
    editor->StyleSetBackground(stc_style, LONG_TO_WXCOLOUR(back_colour));
    editor->StyleSetFaceName(stc_style, faceName);
    editor->StyleSetSize(stc_style, font_size);
    editor->StyleSetBold(stc_style, (ste_font_attr & STE_STYLE_FONT_BOLD) != 0);
    editor->StyleSetUnderline(stc_style, (ste_font_attr & STE_STYLE_FONT_UNDERL) != 0);
    editor->StyleSetItalic(stc_style, (ste_font_attr & STE_STYLE_FONT_ITALIC) != 0);
    editor->StyleSetVisible(stc_style, (ste_font_attr & STE_STYLE_FONT_HIDDEN) == 0);
    editor->StyleSetEOLFilled(stc_style, (ste_font_attr & STE_STYLE_FONT_EOLFILLED) == 0);
    editor->StyleSetCase(stc_style, (ste_font_attr & STE_STYLE_FONT_CASEUPPER) ? wxSTC_CASE_UPPER : 
                                    (ste_font_attr & STE_STYLE_FONT_CASELOWER) ? wxSTC_CASE_LOWER :
                                    wxSTC_CASE_MIXED );
*/

    editor->StyleSetForeground(stc_style, steStyles.GetForegroundColour(ste_style));
    editor->StyleSetBackground(stc_style, steStyles.GetBackgroundColour(ste_style));

    editor->StyleSetFaceName(stc_style, steStyles.GetFaceName(ste_style));
    editor->StyleSetSize(stc_style, steStyles.GetSize(ste_style));

    int ste_font_attr = steStyles.GetFontAttr(ste_style);
    editor->StyleSetBold(stc_style, (ste_font_attr & STE_STYLE_FONT_BOLD) != 0);
    editor->StyleSetUnderline(stc_style, (ste_font_attr & STE_STYLE_FONT_UNDERL) != 0);
    editor->StyleSetItalic(stc_style, (ste_font_attr & STE_STYLE_FONT_ITALIC) != 0);
    editor->StyleSetVisible(stc_style, (ste_font_attr & STE_STYLE_FONT_HIDDEN) == 0);
    editor->StyleSetEOLFilled(stc_style, (ste_font_attr & STE_STYLE_FONT_EOLFILLED) != 0);
    editor->StyleSetCase(stc_style, steStyles.GetCase(ste_style));
    
/*
    if ((ste_style == STE_STYLE_CHARACTEREOL) || (ste_style == STE_STYLE_STRINGEOL))
        editor->StyleSetEOLFilled(stc_style, TRUE);
    else
        editor->StyleSetEOLFilled(stc_style, FALSE);
*/
}

void StyledTextEditorStyles::UpdateEditor( StyledTextEditor *editor )
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    wxCHECK_RET(editor, wxT("Invalid editor"));

    // colours for everything
    SetEditorStyle(wxSTC_STYLE_DEFAULT,     STE_STYLE_DEFAULT,     *this, editor);
    SetEditorStyle(wxSTC_STYLE_LINENUMBER,  STE_STYLE_LINENUMBER,  *this, editor);
    SetEditorStyle(wxSTC_STYLE_BRACELIGHT,  STE_STYLE_BRACELIGHT,  *this, editor);
    SetEditorStyle(wxSTC_STYLE_BRACEBAD,    STE_STYLE_BRACEBAD,    *this, editor);
    SetEditorStyle(wxSTC_STYLE_CONTROLCHAR, STE_STYLE_CONTROLCHAR, *this, editor);
    SetEditorStyle(wxSTC_STYLE_INDENTGUIDE, STE_STYLE_INDENTGUIDE, *this, editor);

    editor->SetSelForeground(TRUE, GetForegroundColour(STE_STYLE_SELECTION_COLOUR, TRUE));
    editor->SetSelBackground(TRUE, GetBackgroundColour(STE_STYLE_SELECTION_COLOUR, TRUE));

    editor->SetEdgeColour(GetForegroundColour(STE_STYLE_EDGE_COLOUR, TRUE));

    editor->SetCaretForeground(GetForegroundColour(STE_STYLE_CARET_COLOUR, TRUE));
    editor->SetCaretLineBack(GetBackgroundColour(STE_STYLE_CARET_COLOUR, TRUE));

    editor->SetFoldMarginColour(TRUE,   GetForegroundColour(STE_STYLE_FOLD_COLOUR, TRUE));
    editor->SetFoldMarginHiColour(TRUE, GetBackgroundColour(STE_STYLE_FOLD_COLOUR, TRUE));

    editor->SetWhitespaceForeground(TRUE, GetForegroundColour(STE_STYLE_WHITESPACE_COLOUR, TRUE));
    editor->SetWhitespaceBackground(TRUE, GetBackgroundColour(STE_STYLE_WHITESPACE_COLOUR, TRUE));

    editor->IndicatorSetStyle(wxSTC_INDIC0_MASK,      GetIndicatorStyle(STE_STYLE_INDIC_0));
    editor->IndicatorSetForeground(wxSTC_INDIC0_MASK, GetIndicatorForeground(STE_STYLE_INDIC_0));
    editor->IndicatorSetStyle(wxSTC_INDIC1_MASK,      GetIndicatorStyle(STE_STYLE_INDIC_1));
    editor->IndicatorSetForeground(wxSTC_INDIC1_MASK, GetIndicatorForeground(STE_STYLE_INDIC_1));
    editor->IndicatorSetStyle(wxSTC_INDIC2_MASK,      GetIndicatorStyle(STE_STYLE_INDIC_2));
    editor->IndicatorSetForeground(wxSTC_INDIC2_MASK, GetIndicatorForeground(STE_STYLE_INDIC_2));
}

wxString StyledTextEditorStyles::LoadConfig( wxConfigBase &config,
                                             const wxString &configRoot,
                                             const wxString &configGroup )
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Styles not created"));
    wxString cfgPath = config.GetPath();
    config.SetPath(configRoot + configGroup);

    wxString errorMsg;
    long index = -1;
    wxString key, value;

    if (config.GetFirstEntry(key, index))
    {
        if (config.Read(key, &value))
            errorMsg += ParseConfigLine(key, value);

        while (config.GetNextEntry(key, index))
        {
            if (config.Read(key, &value))
                errorMsg += ParseConfigLine(key, value);
        }
    }

    if (!errorMsg.IsEmpty())
    {
        wxString msg = wxT("Error loading config data for editor.\n"
                           "Would you like to try to repair it?\n\n") + errorMsg;

        int ret = wxMessageBox( msg,
                                wxT("Configuration error"),
                                wxYES_NO );

        if (ret == wxYES)
        {
            // recreate group
            config.SetPath(cfgPath);
            if (config.HasGroup(configRoot + configGroup))
                config.DeleteGroup(configRoot + configGroup);

            SaveConfig(config, configRoot, configGroup);
        }
    }

    config.SetPath(cfgPath);

    return errorMsg;
}

wxString StyledTextEditorStyles::ParseConfigLine(const wxString &key, const wxString &value)
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Styles not created"));
    wxString errorMsg;

    wxString name = key;
    name.Replace(wxT("_"), wxT(" "), TRUE);

    int style_n = -1;
    long long_val = 0;
    wxString option, val;

    wxStringTokenizer tkz(value, wxT(","));

    // Get the number of the style
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        option = token.BeforeFirst(wxT(':')).Strip(wxString::both);
        val = token.AfterFirst(wxT(':')).Strip(wxString::both);

        if (option == wxT("type"))
        {
            if (val.ToLong(&long_val))
            {
                style_n = (int)long_val;
            }
            else
            {
                errorMsg += wxT("Invalid style number in '")+name+wxT("'\n");
                return errorMsg;
            }

            break;
        }
    }

    // oops - no style number
    if (style_n == -1)
        return wxT("Invalid style number in '")+name+wxT("'\n");

    tkz.SetString(value, wxT(",")); // reset tokenizer
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        option = token.BeforeFirst(wxT(':')).Strip(wxString::both);
        val = token.AfterFirst(wxT(':')).Strip(wxString::both);

        if (val.IsEmpty())
        {
            errorMsg += wxT("Empty style option '") + option + wxT("' in style '")+name+wxT("'\n");
            continue;
        }
        bool def = (val.GetChar(0) == wxT('*'));
        if (def)
            val = val.AfterFirst(wxT('*')).Strip(wxString::leading);

        if (option == wxT("fore"))
        {
            if (val.ToLong(&long_val, 16))
            {
                SetUseDefault(style_n, STE_STYLE_USEDEFAULT_FORECOLOUR, def);
                SetForegroundColour(style_n, (int)long_val);
            }
            else
                errorMsg += wxT("Invalid foreground colour in style '")+name+wxT("'\n");
        }
        else if (option == wxT("back"))
        {
            if (val.ToLong(&long_val, 16))
            {
                SetUseDefault(style_n, STE_STYLE_USEDEFAULT_BACKCOLOUR, def);
                SetBackgroundColourInt(style_n, (int)long_val);
            }
            else
                errorMsg += wxT("Invalid background colour in style '")+name+wxT("'\n");
        }
        else if (option == wxT("face"))
        {
            SetUseDefault(style_n, STE_STYLE_USEDEFAULT_FACENAME, def);
            SetFaceName(style_n, val);
        }
        else if (option == wxT("size"))
        {
            if (val.ToLong(&long_val))
            {
                SetUseDefault(style_n, STE_STYLE_USEDEFAULT_FONTSIZE, def);
                SetSize(style_n, long_val);
            }
            else
                errorMsg += wxT("Invalid font size in style '")+name+wxT("'\n");
        }
        else if (option == wxT("bold"))
        {
            SetBold(style_n, val != wxT("0"));
        }
        else if (option == wxT("italic"))
        {
            SetItalic(style_n, val != wxT("0"));
        }
        else if (option == wxT("underline"))
        {
            SetUnderlined(style_n, val != wxT("0"));
        }
        else if (option == wxT("hidden"))
        {
            SetUnderlined(style_n, val != wxT("0"));
        }
        else if (option == wxT("eol"))
        {
            SetEOLFilled(style_n, val != wxT("0"));
        }
        else if (option == wxT("hotspot"))
        {
            SetHotSpot(style_n, val != wxT("0"));
        }
        else if (option == wxT("case"))
        {
            if (val.ToLong(&long_val) &&
                ((long_val == wxSTC_CASE_MIXED)||(long_val == wxSTC_CASE_UPPER)||(long_val == wxSTC_CASE_LOWER)))
                SetCase(style_n, int(long_val));
            else
                errorMsg += wxT("Invalid letter case for style '")+name+wxT("'.\n");
        }
        else if (option == wxT("style")) // only for indicators
        {
            if ((style_n != STE_STYLE_INDIC_0) && (style_n != STE_STYLE_INDIC_1) && (style_n != STE_STYLE_INDIC_2))
            {
                errorMsg += wxT("Indicator style set for non indicator in '")+name+wxT("'\n");
            }
            else
            {
                if (val.ToLong(&long_val) && (long_val >= 0) && (long_val < wxSTC_INDIC_MAX))
                {
                    SetIndicatorStyle(style_n, (int)long_val);
                }
                else
                    errorMsg += wxT("Invalid indicator style in '")+name+wxT("'\n");
            }
        }
    }

    if ((style_n > 0) && (GetFontAttr(style_n) == GetFontAttr(0)))
        SetUseDefault(style_n, STE_STYLE_USEDEFAULT_FONTSTYLE, TRUE);

    return errorMsg;
}

//Default_text=fore:0x000000,back:0xFFFFFF,face:courier,size:12,bold:0,italic:0,underline:0,eol:0,hotspot:0,case:0 [style:0 only for indicators]

#define BOOL_CFG(val) ((val) ? wxString(wxT("1")) : wxString(wxT("0")))
#define DEF_CFG(mask) (GetUseDefault(n, mask) ? wxString(wxT("*")) : wxString(wxT("")))

wxString StyledTextEditorStyles::CreateConfigLine(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Styles not created"));
    wxString line = wxString::Format(wxT("type:%d,"), n);

    if ((GetStyleUsage(n) & STE_STYLE_USES_FORECOLOUR) != 0)
        line += wxT("fore:") + DEF_CFG(STE_STYLE_USEDEFAULT_FORECOLOUR) + wxString::Format(wxT("0x%06x"), GetForegroundColourInt(n)) + wxT(",");
    if ((GetStyleUsage(n) & STE_STYLE_USES_BACKCOLOUR) != 0)
        line += wxT("back:") + DEF_CFG(STE_STYLE_USEDEFAULT_BACKCOLOUR) + wxString::Format(wxT("0x%06x"), GetBackgroundColourInt(n)) + wxT(",");

    if ((GetStyleUsage(n) & STE_STYLE_USES_FONT) != 0)
    {
        line += wxT("face:")      + DEF_CFG(STE_STYLE_USEDEFAULT_FACENAME)  + GetFaceName(n) + wxT(",");
        line += wxT("size:")      + DEF_CFG(STE_STYLE_USEDEFAULT_FONTSIZE)  + wxString::Format(wxT("%d,"), GetSize(n));
        line += wxT("bold:")      + DEF_CFG(STE_STYLE_USEDEFAULT_FONTSTYLE) + BOOL_CFG(GetBold(n)) + wxT(",");
        line += wxT("italic:")    + DEF_CFG(STE_STYLE_USEDEFAULT_FONTSTYLE) + BOOL_CFG(GetItalic(n)) + wxT(",");
        line += wxT("underline:") + DEF_CFG(STE_STYLE_USEDEFAULT_FONTSTYLE) + BOOL_CFG(GetUnderlined(n)) + wxT(",");
        line += wxT("eol:")       + DEF_CFG(STE_STYLE_USEDEFAULT_FONTSTYLE) + BOOL_CFG(GetEOLFilled(n)) + wxT(",");
        line += wxT("hotspot:")   + DEF_CFG(STE_STYLE_USEDEFAULT_FONTSTYLE) + BOOL_CFG(GetHotSpot(n)) + wxT(",");
        line += wxT("case:")      + wxString::Format(wxT("%d"), GetCase(n));
    }
    else if ((n == STE_STYLE_INDIC_0)||(n == STE_STYLE_INDIC_1)||(n == STE_STYLE_INDIC_2))
    {
        line += wxT("style:") + wxString::Format(wxT("%d"), GetIndicatorStyle(n));
    }

    if ((line.Length() > 0u) && (line.Last() == wxT(',')))
        line = line.BeforeLast(wxT(','));

    return line;
}

void StyledTextEditorStyles::SaveConfig( wxConfigBase &config,
                                         const wxString &configRoot,
                                         const wxString &configGroup ) const
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    wxString key = configRoot + configGroup + wxT("/");

    //StyledTextEditorStyles defaultStyles(TRUE);

    wxArrayInt stylesArray = GetStylesArray(TRUE);
    stylesArray.Add(STE_STYLE_INDIC_0);
    stylesArray.Add(STE_STYLE_INDIC_1);
    stylesArray.Add(STE_STYLE_INDIC_2);

    for (size_t n = 0; n < stylesArray.GetCount(); n++)
    {
        int style_n = stylesArray[n];
        wxString name = GetStyleName(style_n);
        name.Replace(wxT(" "), wxT("_"), TRUE);

        wxString value = CreateConfigLine(style_n);
        //wxString defValue = defaultStyles.CreateConfigLine(style_n);

        //if (value != defValue) // FIXME only for testing
            config.Write(key + name, value);
    }
}

void StyledTextEditorStyles::DumpInternalStyleStrings(const wxString &fileName) const
{
    wxCHECK_RET(Ok(), wxT("Styles not created"));
    wxTextFile textFile(fileName);
    bool opened = textFile.Exists() ? textFile.Open() : textFile.Create();

    wxCHECK_RET(opened, wxT("Unable to open file in StyledTextEditorStyles::DumpInternalStyleStrings"));

    size_t count = M_STYLEDATA->m_pairArrayStyles.GetCount();
    textFile.AddLine(wxString::Format(wxT("        keyArr.Alloc(%d); valArr.Alloc(%d);"), (int)count, (int)count));
    wxString str;
    for (size_t n = 0; n < count; ++n)
    {
        str.Printf(wxT("        keyArr.Add(%d); valArr.Add(wxT(\""), M_STYLEDATA->m_pairArrayStyles.GetItemKey(n));
        textFile.AddLine(str+M_STYLEDATA->m_pairArrayStyles.GetItemValue(n)+wxT("\"));"));
    }

    textFile.Write();
    textFile.Close();
}

//-----------------------------------------------------------------------------
// StyledTextEditorLangs
//-----------------------------------------------------------------------------
class StyledTextEditorLangs_RefData : public StyledTextEditorPrefBase_RefData
{
public:
    StyledTextEditorLangs_RefData()
    {
        size_t n, count = WXSIZEOF(s_STE_Languages);
        for (n = 0; n < count; n++)
            m_langs.Add(&s_STE_Languages[n]);
    }

    ~StyledTextEditorLangs_RefData() {}
    
    STE_Language* GetLanguage(size_t n)
    {
        return (STE_Language*)m_langs.Item(n);
    }

    wxArrayPtrVoid m_langs;
    wxSTEPairArrayIntString m_filePatterns;
};

#define M_LANGDATA ((StyledTextEditorLangs_RefData *)m_refData)
#define M_LANGDATALANG(n) ((STE_Language *)(((StyledTextEditorLangs_RefData *)m_refData)->m_langs.Item(n)))

bool StyledTextEditorLangs::Create()
{
    UnRef();
    m_refData = new StyledTextEditorLangs_RefData();
    return TRUE;
}

bool StyledTextEditorLangs::Create(const StyledTextEditorLangs &other)
{
    UnRef();
    Ref(other);
    return TRUE;
}

void StyledTextEditorLangs::Copy(const StyledTextEditorLangs &other)
{
    wxCHECK_RET(other.Ok(), wxT("Langs not created"));
    if (!Ok()) Create();
    
    StyledTextEditorLangs_RefData *otherLangData = (StyledTextEditorLangs_RefData *)other.GetRefData();
    
    M_LANGDATA->m_langs = otherLangData->m_langs;
    M_LANGDATA->m_filePatterns = otherLangData->m_filePatterns;
    
    //size_t n, count = otherLangData->m_langs.GetCount();
    //for (n=0; n<count; n++)
    //    M_LANGDATA->m_langs.Add(otherLangData->GetLanguage(n));
}

void StyledTextEditorLangs::Reset() // FIXME remmed out
{
    wxCHECK_RET(Ok(), wxT("Langs not created"));
    M_LANGDATA->m_filePatterns.Clear();
}

void StyledTextEditorLangs::AddLanguage(STE_Language* lang)
{
    wxCHECK_RET(Ok() && lang, wxT("Langs not created"));
    M_LANGDATA->m_langs.Add(lang);
}

int StyledTextEditorLangs::GetCount() const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    return M_LANGDATA->m_langs.GetCount();
}

int StyledTextEditorLangs::FindLanguageByFilename(const wxString& fileName_) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));

    wxString fileName = fileName_;
    if (fileName_.Find(wxFILE_SEP_PATH) != wxNOT_FOUND)
        fileName = fileName_.AfterLast(wxFILE_SEP_PATH);

    wxString ext, name;
    if (fileName.Find(wxT('.')) != wxNOT_FOUND)
    {
        name = fileName.BeforeLast('.') + _T(".*");
        ext = _T("*.") + fileName.AfterLast(_T('.'));
    }
    else
        name = fileName + _T(".*");

    name.LowerCase();
    ext.LowerCase();

    // determine language from filepatterns
    int lang_count = GetCount();
    for (int n = 0; n < lang_count; n++)
    {
        wxString filePattern = GetFilePattern(n).Lower();

        while (!filePattern.IsEmpty())
        {
            wxString cur = filePattern.BeforeFirst (';');
            if ((cur == fileName) ||
                (cur == (fileName.BeforeLast(_T('.')) + _T(".*"))) ||
                (cur == (_T("*.") + fileName.AfterLast(_T('.')))))
            {
                return n;
            }
            filePattern = filePattern.AfterFirst(_T(';'));
        }
    }
    
    return 0;    
}

wxString StyledTextEditorLangs::GetName(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->name;
}
wxString StyledTextEditorLangs::GetFilePattern(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    if (M_LANGDATA->m_filePatterns.HasKey(n))
        return M_LANGDATA->m_filePatterns.GetValue(n);
    
    return M_LANGDATALANG(n)->filePattern;
}
wxString StyledTextEditorLangs::GetFileFilter(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    wxString name = GetName(n);
    wxString filePattern = GetFilePattern(n);
    if (filePattern.IsEmpty())
        return wxEmptyString;
    
    return name + wxT(" (") + filePattern + wxT(")|") + filePattern;
}

int StyledTextEditorLangs::GetLexer(int n) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), 0, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->lexer;
}

int StyledTextEditorLangs::GetStyleCount(int n) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), -1, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->styles_count;
}
int StyledTextEditorLangs::GetStyleType(int n, int style) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), -1, wxT("Invalid language info item"));
    wxCHECK_MSG((style>=0)&&(style<GetStyleCount(n)), -1, wxT("Invalid language style item"));
    return M_LANGDATALANG(n)->styles[style];
}

int StyledTextEditorLangs::GetKeyWordsCount(int n) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), 0, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->words_count;
}
wxString StyledTextEditorLangs::GetKeyWords(int n, int style) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    wxCHECK_MSG((style>=0)&&(style<GetKeyWordsCount(n)), wxEmptyString, wxT("Invalid language style item"));
    return M_LANGDATALANG(n)->words[style].words;
}

wxString StyledTextEditorLangs::GetBlockStart(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->block ? M_LANGDATALANG(n)->block->start : wxEmptyString;
}
wxString StyledTextEditorLangs::GetBlockEnd(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->block ? M_LANGDATALANG(n)->block->end : wxEmptyString;
}
wxString StyledTextEditorLangs::GetPreprocessorSymbol(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->preproc ? M_LANGDATALANG(n)->preproc->symbol : wxEmptyString;
}
wxString StyledTextEditorLangs::GetPreprocessorStart(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->preproc ? M_LANGDATALANG(n)->preproc->boxStart : wxEmptyString;
}
wxString StyledTextEditorLangs::GetPreprocessorMid(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->preproc ? M_LANGDATALANG(n)->preproc->boxMiddle : wxEmptyString;
}
wxString StyledTextEditorLangs::GetPreprocessorEnd(int n) const
{
    wxCHECK_MSG(Ok(), wxEmptyString, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), wxEmptyString, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->preproc ? M_LANGDATALANG(n)->preproc->boxEnd : wxEmptyString;
}
int StyledTextEditorLangs::GetFolds(int n) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), 0, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->folds;
}

//int StyledTextEditorLangs::GetIndent(int n) const
//{
//    wxCHECK_MSG(Ok(), 8, wxT("Langs not created"));
//    wxCHECK_MSG((n>=0)&&(n<STE_LANGUAGE_COUNT), 8, wxT("Invalid language info item"));
//    return m_languageInfo[n].indent;
//}
//int StyledTextEditorLangs::GetLongLine(int n) const
//{
//    wxCHECK_MSG(Ok(), 80, wxT("Langs not created"));
//    wxCHECK_MSG((n>=0)&&(n<STE_LANGUAGE_COUNT), 80, wxT("Invalid language info item"));
//    return m_languageInfo[n].longline;
//}

int StyledTextEditorLangs::GetFlags(int n) const
{
    wxCHECK_MSG(Ok(), 0, wxT("Langs not created"));
    wxCHECK_MSG((n>=0)&&(n<GetCount()), 0, wxT("Invalid language info item"));
    return M_LANGDATALANG(n)->flags;
}

void StyledTextEditorLangs::SetFilePattern(int n, const wxString &filePattern)
{
    wxCHECK_RET(Ok(), wxT("Langs not created"));
    wxCHECK_RET((n>=0)&&(n<GetCount()), wxT("Invalid language info item"));
    
    bool is_default = (filePattern == M_LANGDATALANG(n)->filePattern);
    
    if (M_LANGDATA->m_filePatterns.HasKey(n))
    {
        if ( is_default )
            M_LANGDATA->m_filePatterns.RemoveValue(n);
        else
            M_LANGDATA->m_filePatterns.SetValue(n, filePattern);
    }
    else if (!is_default)
    {
        M_LANGDATA->m_filePatterns.SetValue(n, filePattern);
    }
}

void StyledTextEditorLangs::LoadConfig( wxConfigBase &config,
                                        const wxString &configRoot,
                                        const wxString &configGroup )
{
    wxCHECK_RET(Ok(), wxT("Langs not created"));
    wxString name, value, key = configRoot + configGroup + wxT("/");

    if (!config.Exists(configRoot + configGroup))
        return;

    for (int n = 0; n < GetCount(); n++)
    {
        if (config.Read(key + GetName(n) + wxT("/FilePattern"), &value))
            SetFilePattern(n, value);
    }
}

void StyledTextEditorLangs::SaveConfig( wxConfigBase &config,
                                        const wxString &configRoot,
                                        const wxString &configGroup ) const
{
    wxCHECK_RET(Ok(), wxT("Langs not created"));
    wxString key = configRoot + configGroup + wxT("/");

    for (int n = 0; n < GetCount(); n++)
    {
        wxString keyName = key + GetName(n) + wxT("/FilePattern");

        if (M_LANGDATA->m_filePatterns.HasKey(n))
            config.Write(keyName, GetFilePattern(n));
        else if (config.HasEntry(keyName))
            config.DeleteEntry(keyName);
    }
}

void StyledTextEditorLangs::UpdateEditor( StyledTextEditor *editor )
{
    wxCHECK_RET(Ok(), wxT("Langs not created"));
    wxCHECK_RET(editor, wxT("Invalid StyledTextEditor"));

    int lang = editor->GetLanguageId();
    wxCHECK_RET((lang>=0) && (lang < GetCount()), wxT("Invalid language for stc lexer"))

    editor->SetLexer(GetLexer(lang));

    // initialize settings
    StyledTextEditorPrefs prefs = editor->GetEditorPrefs();
    bool syntax_enable = prefs.Ok() ? prefs.GetPrefBool(STE_PREF_SYNTAXHILIGHT) : TRUE;
    StyledTextEditorStyles steStyles = editor->GetEditorStyles();
    if (!steStyles.Ok())
        steStyles = StyledTextEditorStyles(TRUE);

    int n, count = GetStyleCount(lang);
    
    // Match the style bits of the editor with that of the lexer
    // typically only 5 bits are needed, but HTML requires all 7
    // resets it to use as few bits as possible.
    int current_style_bits = editor->GetStyleBits();   
    int style_bits = (count <= 32 ? 5 : (count <= 64 ? 6 : 7));
    if (style_bits != current_style_bits) 
        editor->SetStyleBits(style_bits);
    
    for (n = 0; n < count; n++)
    {
        int ste_style = GetStyleType(lang, n);
        if (ste_style == -1)
            continue;
        if (!syntax_enable)
            ste_style = 0;

        steStyles.SetEditorStyle(n, (STE_StyleType)ste_style, steStyles, editor);
    }

    count = GetKeyWordsCount(lang);
    for (n = 0; n < count; n++)
        editor->SetKeyWords(n, GetKeyWords(lang, n));

    // folding
    editor->SetMarginType(StyledTextEditor::marginFold, wxSTC_MARGIN_SYMBOL);
    editor->SetMarginMask(StyledTextEditor::marginFold, wxSTC_MASK_FOLDERS);
    editor->SetFoldFlags(wxSTC_FOLDFLAG_LINEBEFORE_CONTRACTED | wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED);

    int folds = GetFolds(lang);
    editor->SetMarginSensitive(StyledTextEditor::marginFold, folds != 0);
    editor->SetProperty(wxT("fold"),                   (folds != 0) ? wxT("1"): wxT("0"));
    editor->SetProperty(wxT("fold.comment"),           (folds & STE_FOLD_COMMENT)   != 0 ? wxT("1") : wxT("0"));
    // now in pref
    //editor->SetProperty(wxT("fold.compact"),           (folds & STE_FOLD_COMPACT)   != 0 ? wxT("1") : wxT("0"));
    editor->SetProperty(wxT("fold.preprocessor"),      (folds & STE_FOLD_PREPROC)   != 0 ? wxT("1") : wxT("0"));
    editor->SetProperty(wxT("fold.at.else"),           (folds & STE_FOLD_ATELSE)    != 0 ? wxT("1") : wxT("0"));
    editor->SetProperty(wxT("fold.html"),              (folds & STE_FOLD_HTML)      != 0 ? wxT("1") : wxT("0"));
    editor->SetProperty(wxT("fold.html.preprocessor"), (folds & STE_FOLD_HTMLPREP)  != 0 ? wxT("1") : wxT("0"));
    editor->SetProperty(wxT("fold.comment.python"),    (folds & STE_FOLD_COMMENTPY) != 0 ? wxT("1") : wxT("0"));
    editor->SetProperty(wxT("fold.quotes.python"),     (folds & STE_FOLD_QUOTESPY)  != 0 ? wxT("1") : wxT("0"));

    editor->Colourise(0, -1);
}

extern StyledTextEditorPrefs  s_StyledTextEditorPrefs;
extern StyledTextEditorStyles s_StyledTextEditorStyles;
extern StyledTextEditorLangs  s_StyledTextEditorLangs;

// global precreated versions
StyledTextEditorPrefs  s_StyledTextEditorPrefs(TRUE);
StyledTextEditorStyles s_StyledTextEditorStyles(TRUE);
StyledTextEditorLangs  s_StyledTextEditorLangs(TRUE);
