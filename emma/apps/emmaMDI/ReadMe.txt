================================================================================
    MICROSOFT FOUNDATION CLASS LIBRARY : EmmaMFCApp Project Overview
===============================================================================

The application wizard has created this EmmaMFCApp application for 
you.  This application not only demonstrates the basics of using the Microsoft 
Foundation Classes but is also a starting point for writing your application.

This file contains a summary of what you will find in each of the files that
make up your EmmaMFCApp application.

EmmaMFCApp.vcproj
    This is the main project file for VC++ projects generated using an application wizard. 
    It contains information about the version of Visual C++ that generated the file, and 
    information about the platforms, configurations, and project features selected with the
    application wizard.

EmmaMFCApp.h
    This is the main header file for the application.  It includes other
    project specific headers (including Resource.h) and declares the
    CEmmaMFCAppApp application class.

EmmaMFCApp.cpp
    This is the main application source file that contains the application
    class CEmmaMFCAppApp.

EmmaMFCApp.rc
    This is a listing of all of the Microsoft Windows resources that the
    program uses.  It includes the icons, bitmaps, and cursors that are stored
    in the RES subdirectory.  This file can be directly edited in Microsoft
    Visual C++. Your project resources are in 1033.

res\EmmaMFCApp.ico
    This is an icon file, which is used as the application's icon.  This
    icon is included by the main resource file EmmaMFCApp.rc.

res\EmmaMFCApp.rc2
    This file contains resources that are not edited by Microsoft 
    Visual C++. You should place all resources not editable by
    the resource editor in this file.
EmmaMFCApp.reg
    This is an example .reg file that shows you the kind of registration
    settings the framework will set for you.  You can use this as a .reg
    file to go along with your application or just delete it and rely
    on the default RegisterShellFileTypes registration.
EmmaMFCApp.idl
    This file contains the Interface Description Language source code for the
    type library of your application.
/////////////////////////////////////////////////////////////////////////////

For the main frame window:
    Windows Explorer Style: The project will include a Windows Explorer-like
    interface, with two frames.
MainFrm.h, MainFrm.cpp
    These files contain the frame class CMainFrame, which is derived from
    CMDIFrameWnd and controls all MDI frame features.
LeftView.h, LeftView.cpp
    These files contain the left frame class CLeftView, which is derived from
    CTreeView.
res\Toolbar.bmp
    This bitmap file is used to create tiled images for the toolbar.
    The initial toolbar and status bar are constructed in the CMainFrame
    class. Edit this toolbar bitmap using the resource editor, and
    update the IDR_MAINFRAME TOOLBAR array in EmmaMFCApp.rc to add
    toolbar buttons.
/////////////////////////////////////////////////////////////////////////////

For the child frame window:

ChildFrm.h, ChildFrm.cpp
    These files define and implement the CChildFrame class, which
    supports the child windows in an MDI application.

/////////////////////////////////////////////////////////////////////////////

The application wizard creates one document type and one view:

EmmaMFCAppDoc.h, EmmaMFCAppDoc.cpp - the document
    These files contain your CEmmaMFCAppDoc class.  Edit these files to
    add your special document data and to implement file saving and loading
    (via CEmmaMFCAppDoc::Serialize).
EmmaMFCAppView.h, EmmaMFCAppView.cpp - the view of the document
    These files contain your CEmmaMFCAppView class.
    CEmmaMFCAppView objects are used to view CEmmaMFCAppDoc objects.
res\EmmaMFCAppDoc.ico
    This is an icon file, which is used as the icon for MDI child windows
    for the CEmmaMFCAppDoc class.  This icon is included by the main
    resource file EmmaMFCApp.rc.
/////////////////////////////////////////////////////////////////////////////

Help Support:

hlp\EmmaMFCApp.hpj
    This file is the help project file used by the help compiler to create
    your application's help file.

hlp\*.bmp
    These are bitmap files required by the standard HELP file topics for
    Microsoft Foundation Class Library standard commands.

hlp\*.rtf
    These files contain the standard help topics for standard MFC
    commands and screen objects.
/////////////////////////////////////////////////////////////////////////////

Other Features:

ActiveX Controls
    The application includes support to use ActiveX controls.
/////////////////////////////////////////////////////////////////////////////

Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named EmmaMFCApp.pch and a precompiled types file named StdAfx.obj.

Resource.h
    This is the standard header file, which defines new resource IDs.
    Microsoft Visual C++ reads and updates this file.

EmmaMFCApp.manifest
	Application manifest files are used by Windows XP to describe an applications 
	dependency on specific versions of Side-by-Side assemblies. The loader uses this 
	information to load the appropriate assembly from the assembly cache or private 
	from the application. The Application manifest  maybe included for redistribution 
	as an external .manifest file that is installed in the same folder as the application 
	executable or it may be included in the executable in the form of a resource. 
/////////////////////////////////////////////////////////////////////////////

Other notes:

The application wizard uses "TODO:" to indicate parts of the source code you
should add to or customize.

If your application uses MFC in a shared DLL, and your application is in a 
language other than the operating system's current language, you will need 
to copy the corresponding localized resources MFC70XXX.DLL from the Microsoft
Visual C++ CD-ROM under the Win\System directory to your computer's system or 
system32 directory, and rename it to be MFCLOC.DLL.  ("XXX" stands for the 
language abbreviation.  For example, MFC70DEU.DLL contains resources 
translated to German.)  If you don't do this, some of the UI elements of 
your application will remain in the language of the operating system.

/////////////////////////////////////////////////////////////////////////////
