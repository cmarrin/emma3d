README.txt for wxStEdit 

Copyright : 2004, John Labenski, Otto Wyss.
License   : wxWindows license.

This library/program is free software; you can redistribute it and/or modify it 
under the terms of the wxWindows Licence; either version 3 of the Licence, 
or (at your option) any later version.

This library is distributed in the hope that it will be useful, but WITHOUT ANY 
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A 
PARTICULAR PURPOSE. See the wxWindows Licence for more details.

If you use this program/library and find any bugs or have added any features
that you feel may be generally useful, please feel free to contact me by 
e-mail at jrl1[at]lehigh[dot]edu.

===============================================================================
Summary:

wxStEdit is a library and sample program for the wxWindow's wxStyledTextControl
that is a wrapper around the Scintilla text editor widget. It is meant to be 
used as a component of a larger program and while it tries to manage as much as
possible it's fairly extensible as well.

It has been tested in MS Windows OS >= 95 and *nix using GTK 1.2 or 2.0.

Originally based on Otto Wyss's wxGuide.

===============================================================================
Provides:

StyledTextEditor - an enhanced wxStyledTextControl.
StyledTextSplitter - wxSplitterWindow to split the editor. 
StyledTextNotebook - wxNotebook to manage multiple editors.
StyledTextFrame - wxFrame that creates it's own wxMenuBar/wxToolBar/wxStatusBar
 (or not) and can have a StyledTextNotebook or a single StyledTextSplitter as a
 child. 
Management of all wxStyledTextControl preferences, styles (colouring), and
 languages.
Preference dialog.
Enhanced Find/Replace dialog.
Right click menu for editor, splitter, notebook (or not). 
Printing dialogs and management.
Additional notification events and more...

Each component of the library can be used independently of the higher level 
controls. In other words you can use the StyledTextEditor class independently
of the others. The StyledTextSplitter only depends on the StyledTextEditor, the
notebook depends on the splitter and editor, and finally the frame on any one 
or all of the above.

You can subclass each any any of the controls and use them in conjuction with
the others. The order of what control is parent to what is not important so long
as the functions like GetEditor works appropriately.

===============================================================================
Example usages:

1) You're making an IDE type program, use the notebook to manage your editor 
pages keeping the styles and preferences between all of them in sync. 
Your output window can also be assigned the same styles to make sure 
that it's colours stays in line with the editors, but not the preferences 
since the user shouldn't be allowed to change anything. All editors should 
probably share the same languages. Adjust what menus to create for the 
different editors and that's it.

2) The user needs to edit a file in a frame, just create a StyledTextFrame and 
set the text or load a file. Thats it!

You can build it as a library and link to it or just add the files to your 
existing project.

===============================================================================
Compilation:

Compiles for wxWindows ver 2.4 and up. 

Tested in Linux using gcc and wxGTK and wxMSW using MSVS 6&7. 

Linux - type make in the the src directory and it creates a library in 
wxWindows/lib dir and the sample program wxstedit in the src dir. Copy the
program to anywhere and run. Depends on wx-config being in the path. The 
Makefile should be relatively easy to modify for your usage.

MSW using MSVS - Use the correct wxstedit_wx2X.dsp for the standalone editor
sample and steditlib_wx2X.dsp for a library to link to. You must have the 
WXWIN environment variable set to the location of your copy of the wxWindows
source to use the project files. In MS Win 9x you must edit your config.sys file
and reboot. In 2k/XP you can right click on 
My Computer->Properties->Advanced->Environment Variables and add a user
variable, you must restart MSVS for the change to take effect.

===============================================================================
Class list:

The "full documentation" is included in the headers.

-------------------------------------------------------------------------------
-- wxstedit.cpp (wxstedit.exe for MSW, wxstedit for *nix)
-------------------------------------------------------------------------------
Sample program that uses the StyledTextFrame to create a standalone editor
executable. The program uses a wxFileConfig meaning that NO registry entries
in MSW are created. Therefore no (un)installer needed. It only creates a 
"Documents and Settings/user/wxStEditit.ini" in MSW's NT OSs and 
"~/.wxStEdit in" *nix.

-------------------------------------------------------------------------------
-- stedit.h stedit.cpp
-------------------------------------------------------------------------------
StyledTextEditor :
    Subclassed from the wxStyledTextControl it provides some simplified methods
and many additional features. The internal data it uses is the ref counted 
StyledTextEditorData so that you can ref an editor (splitting for example) and
the rest of the data goes with it.

Extra events: 
    Alerts parent of changes to Cut/Copy/Paste/Save... ability (for menus)
    Event at the end of the constructor to allow parent classes to add/change 
        features and styles to the editor without having to subclass it.
    Focus event so parent can know who's focused and update GUI items.
Set Toolbar and MenuBar for the editor to manage and update as necessary.
Find/Replace dialog management that automatically finds a splitter or notebook
    parent so that it works in both splitter panes or on all the notebook pages.
Additional functions, upper/lowercase, remove trailing whitespace, 
    word count, EOL count, Load/Save dialogs, check for disk modified, 
    ask for confirm if modified, GotoLine dialog...
Customizeable popup right click dialog, or set your own
Function to handle menu events, returning if anything was done.
Load/Save config to a wxConfigBase class
Abililty to have preferences/styles/languages managed by
    StyledTextEditorPrefs/Styles/Langs (or some or none)
More... see stedit.h
-------------------------------------------------------------------------------
StyledTextSplitter :
    wxSplitter window to split editor document horizontally or vertically. 
Additionaly, it gets rid of gtk errors when wxSTC is in a notebook
so it's a good idea to always use this even if you don't want to allow 
unsplitting.
-------------------------------------------------------------------------------
StyledTextNotebook :
    A notebook that can manage the tab names, adds a right click menu to add
and remove pages. Also handles loading/saving multiple files and searching
though all files.
-------------------------------------------------------------------------------
StyledTextFrame :
    A wxFrame that can have a toolbar or not and either a single page editor
or a notebook for them. 
    StyledTextFrame *f = new StyledTextFrame(...);
    f->CreateOptions(StyledTextEditorOptions); // set up frame and children
-------------------------------------------------------------------------------
-------------------------------------------------------------------------------
StyledTextEditorFindReplaceData (StyledTextEditorFindReplaceDialog) :
    An enhanced find/replace dialog that uses all the find/replace functionality
of Scintilla. It stores multiple find/replace strings and shows them in a 
wxComboBox. It operates in the same way as the wxFindReplaceDialog by sending
events back to the parent. Use StyledTextEditor::ShowFindReplaceDialog and it
will create one for you. If the editor's parent is a splitter then the splitter
will be the parent of the dialog, if grandparent is the notebook then that will
be the parent. That way you can split/unsplit without loosing the dialog and
search through all the notebook pages.
-------------------------------------------------------------------------------
StyledTextEditorOptions :
    A simple class that stores the different options for the editor, splitter, 
notebook, frame, as well as the menu items. This class is passes from parent to
child so that once you set it up the way you want for the frame for example the
frame will know how to create it's children and they will be automatically 
setup the way you want. Use wxEVT_STE_CREATED to setup an editor after it's
constructor if you want to tweak it even more.
-------------------------------------------------------------------------------
StyledTextEditorPrintout :
    Print management/preview window. You can use your own wxPrintData and/or
wxPageSetupData or this will create it's own copy and delete it when done.
-------------------------------------------------------------------------------
-- stedlgs.h stedlgs.cpp
-------------------------------------------------------------------------------
StyledTextEditorPrefDialog & StyledTextEditorPrefDialogPageBase...
    Shows all the preferences that the wxSTC can have in a compact dialog. Also
lets you setup the styles (colouring for the editor) and view how the lexer
handles different languages. You can probably add more pages, but I haven't 
checked that.
-------------------------------------------------------------------------------
StyledTextEditorPropertiesDialog :
    Gives for the properties for the editor page, word count, eol, etc.
-------------------------------------------------------------------------------
StyledTextEditorFindReplaceDialog (StyledTextEditorFindReplaceData) :
    Enhanced find/replace dialog, uses comboboxes to store strings so you can 
refer to old searches easily.
-------------------------------------------------------------------------------
StyledTextEditorPrintOptionsDialog :
    A print options dialog to adjust how Scintilla will print the pages. Set the
font zoom, wrap lines, and colour mode.
-------------------------------------------------------------------------------
StyledTextEditorNumberDialog :
    A copy of the wxWindow's number dialog which is unfortunately internal so I
had to rewrite it to allow for negative numbers.
-------------------------------------------------------------------------------
-- stepref.h stepref.cpp
-------------------------------------------------------------------------------
StyledTextEditorPrefs :
    A ref counted preference class for the StyledTextEditor that you attach to
one or many editors. It updates all the editors to have the same preferences
automatically. This stores all the bool/int wxSTC preferences like tab width,
wraplines, etc... Also can updates menu items and load/save to a wxConfigBase.
-------------------------------------------------------------------------------
StyledTextEditorStyles :
    A ref counted styles class to stores all the styles that the wxSTC uses for
colourizing a document. Comes with predefined values for styles 0-37 which you
can (of course) change. Also stores some GUI styles like cursor colour and what
not as well as the indicator colours and can load/save to a wxConfigBase.
-------------------------------------------------------------------------------
StyledTextEditorLangs :
    A ref counted language class for the wxSTC lexer to use. It uses the 
StyledTextEditorStyles to set the colours and stores it's own words for each
language. You probably only need one of these since the only thing that you can
currently change is what file extensions to associate with what files.

===============================================================================
Notes:

*******************************************************************************
IMPORTANT! Some systems will send focus events when shutting the app down.
Since the StyledTextEditor sends it's own focus event to the parents to help
you update toolbars and whatnot, the window gets destroyed behind your back and
causes a segfault.

The solution is simple! Call StyledTextEditor::ShutDown() in you wxApp's
OnExit or in your wxFrame's EVT_CLOSE handler to block all StyledTextEditor
event processing.
*******************************************************************************

All options are passed down to the children of each window. For example, look
at the declaration of the constructor for the StylesTextFrame and see how it
gets the styles for the notebook, splitter, and editor too.
  *Yes I know there are too many styles, is there a simplier way? I'm just 
   trying to avoid having to subclass everything or have to catch 
   EVT_STE_CREATED. The latter is not too bad, but would still be weird
   for a top level frame since you'd get the event in your wxApp.

Events are passed to each child, eg. frame gets an event and calls HandleEvent
for the notebook which calls HandleEvent for the splitter which calls 
HandleEvent for the current editor. Each HandleEvent function returns true if it
knows about the event ID and has dealt with it. All the known event IDs are
in stedit.h

There are global versions of the preferences, styles, and languages that are
always created. You should use these for at least one "set" of editors and
create new ones for other editors if you want to allow different prefs/styles
for different editors. (you probably don't need to create multiple languages)
