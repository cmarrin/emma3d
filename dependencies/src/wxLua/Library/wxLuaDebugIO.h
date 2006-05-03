/////////////////////////////////////////////////////////////////////////////
// Purpose:     Implements the debugger end of wxLua debugging session
// Author:      J. Winwood
// Created:     April 2002
// Copyright:   (c) 2002 Lomtick Software. All rights reserved.
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

#ifndef WX_LUA_DEBUG_IO_H
#define WX_LUA_DEBUG_IO_H

#ifdef __GNUG__
    #pragma interface "wxLuaDebugIO.h"
#endif

class wxLuaDebugData;
class wxLuaSocket;

// ----------------------------------------------------------------------------
// wxLuaDebugIO
// ----------------------------------------------------------------------------

class wxLuaDebugIO
{
protected:

    unsigned char  ReadByte(wxLuaSocket *);
    short ReadWord(wxLuaSocket *);
    unsigned short ReadUWord(wxLuaSocket *);
    int ReadInt(wxLuaSocket *);
    unsigned int ReadUInt(wxLuaSocket *);
    long ReadLong(wxLuaSocket *);
    unsigned long  ReadULong(wxLuaSocket *);
    wxString ReadString(wxLuaSocket *);
    wxLuaDebugData *ReadDebugData(wxLuaSocket *);

    bool WriteByte(wxLuaSocket *, unsigned char value);
    bool WriteWord(wxLuaSocket *, short value);
    bool WriteUWord(wxLuaSocket *, unsigned short value);
    bool WriteInt(wxLuaSocket *, int value);
    bool WriteUInt(wxLuaSocket *, unsigned int value);
    bool WriteLong(wxLuaSocket *, long value);
    bool WriteULong(wxLuaSocket *, unsigned long value);
    bool WriteString(wxLuaSocket *, const wxString &value);
    bool WriteDebugData(wxLuaSocket *, const wxLuaDebugData *pData);
};

#endif // WX_LUA_DEBUG_IO_H
