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

#include "wx/treectrl.h"
#include "wxLuaSocket.h"

class wxLuaDebugData;

// ----------------------------------------------------------------------------
// wxLuaBuffer
// ----------------------------------------------------------------------------

class wxLuaBuffer : public wxObject
{
public:
    wxLuaBuffer(const wxString &fileName, const wxString &buffer);

    wxString GetBuffer() const { return m_buffer; }
    wxString GetFileName() const { return m_fileName; }
    int      GetBufferLength() const { return m_buffer.Length(); }

private:
    wxString m_fileName;
    wxString m_buffer;
	DECLARE_CLASS(wxLuaBuffer)
};

WX_DEFINE_ARRAY(wxLuaBuffer *, wxLuaBufferArray);

enum debugEvents
{
    EVENT_DEBUG_BREAK,
    EVENT_DEBUG_PRINT,
    EVENT_DEBUG_ERROR,
    EVENT_DEBUG_EXIT,
    EVENT_DEBUG_STACK_ENUM,
    EVENT_DEBUG_STACK_ENTRY_ENUM,
    EVENT_DEBUG_TABLE_ENUM,
    EVENT_DEBUG_EVALUATE_EXPR
};

enum debugCommands
{
    CMD_ADD_BREAKPOINT,
    CMD_REMOVE_BREAKPOINT,
    CMD_CLEAR_ALL_BREAKPOINTS,
    CMD_RUN_BUFFER,
    CMD_DEBUG_STEP,
    CMD_DEBUG_STEPOVER,
    CMD_DEBUG_STEPOUT,
    CMD_DEBUG_CONTINUE,
    CMD_DEBUG_BREAK,
    CMD_ENUMERATE_STACK,
    CMD_ENUMERATE_STACK_ENTRY,
    CMD_ENUMERATE_TABLE_REF,
    CMD_EVALUATE_EXPR,
    CMD_RESET,
    CMD_CLEAR_DEBUG_REFERENCES
};

// ----------------------------------------------------------------------------
// wxLuaDebugIO
// ----------------------------------------------------------------------------

class wxLuaDebugIO
{
protected:

    static unsigned char  ReadByte(wxLuaSocket *);
    static short ReadWord(wxLuaSocket *);
    static unsigned short ReadUWord(wxLuaSocket *);
    static int ReadInt(wxLuaSocket *);
    static unsigned int ReadUInt(wxLuaSocket *);
    static long ReadLong(wxLuaSocket *);
    static unsigned long  ReadULong(wxLuaSocket *);
    static wxString ReadString(wxLuaSocket *);
    static wxLuaDebugData *ReadDebugData(wxLuaSocket *);

    static bool WriteByte(wxLuaSocket *, unsigned char value);
    static bool WriteWord(wxLuaSocket *, short value);
    static bool WriteUWord(wxLuaSocket *, unsigned short value);
    static bool WriteInt(wxLuaSocket *, int value);
    static bool WriteUInt(wxLuaSocket *, unsigned int value);
    static bool WriteLong(wxLuaSocket *, long value);
    static bool WriteULong(wxLuaSocket *, unsigned long value);
    static bool WriteString(wxLuaSocket *, const wxString &value);
    static bool WriteDebugData(wxLuaSocket *, const wxLuaDebugData *pData);
};

#endif // WX_LUA_DEBUG_IO_H
