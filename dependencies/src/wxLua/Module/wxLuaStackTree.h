/////////////////////////////////////////////////////////////////////////////
// Name:         wxLuaStackTree.h
// Purpose:      Interface to display the lua stack in wxLua
// Author:       J. Winwood
// Created:      April 2002
// Copyright:    (c) 2002. Lomtick Software. All rights reserved.
// Licence:      wxWidgets license.
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_LUA_STACKTREE_H_
#define _WX_LUA_STACKTREE_H_

#ifdef __GNUG__
    #pragma interface "wxLuaStackTree.h"
#endif

#include "wxLuaSplitTree.h"

extern "C"
{
    typedef struct lua_State lua_State;
    typedef struct lua_Debug lua_Debug;
}

class wxLuaStackDataWindow;
class wxLuaDebugServer;

// ----------------------------------------------------------------------------
// wxLuaDebugDataItem
// ----------------------------------------------------------------------------

class wxLuaDebugDataItem : public wxTreeItemData
{
public:
    wxLuaDebugDataItem(const wxLuaDebugDataItem &debugDataItem);
    wxLuaDebugDataItem(const wxString &itemName,
                       const wxString &itemType,
                       const wxString &itemValue,
                       int             nReference,
                       int             nIndex    = 0,
                       bool            fExpanded = false);

    wxString GetName() const        { return m_itemName; }
    wxString GetType() const        { return m_itemType; }
    wxString GetValue() const       { return m_itemValue; }
    int      GetReference() const   { return m_nReference; }
    int      GetIndex() const       { return m_nIndex; }
    bool     IsExpanded() const     { return m_fExpanded; }

    void     SetExpanded(bool fExpanded) {  m_fExpanded = fExpanded; }

private:
    wxString m_itemName;
    wxString m_itemType;
    wxString m_itemValue;
    int      m_nReference;
    int      m_nIndex;
    bool     m_fExpanded;
};

WX_DEFINE_SORTED_ARRAY(wxLuaDebugDataItem *, wxLuaDebugDataItemArray);

// ----------------------------------------------------------------------------
// wxLuaDebugData
// ----------------------------------------------------------------------------

class wxLuaDebugData : public wxLuaDebugDataItemArray
{
public:
    wxLuaDebugData();
    ~wxLuaDebugData();

    wxLuaDebugData *Clone();
    static int SortFunction(wxLuaDebugDataItem *elem1, wxLuaDebugDataItem *elem2 );
};

// ----------------------------------------------------------------------------
// wxLuaInterface
// ----------------------------------------------------------------------------

class wxLuaInterface
{
public:
	wxLuaInterface(lua_State *luaState);
    virtual ~wxLuaInterface();

    wxLuaDebugData *BuildStack();
    wxLuaDebugData *BuildStackList(int nEntry);
    wxLuaDebugData *BuildTableList(int nRef, int nEntry);
    wxLuaDebugData *GetGlobalData();

    void GetDerivedAndTrackedItems(wxRemotelyScrolledTreeCtrl *treeControl, wxTreeItemId rootItem);

private:
    int         GetStack(int nIndex, lua_Debug *luaDebug);
    bool        GetInfo(const wxString &opts, lua_Debug *luaDebug);
    wxString    GetLocal(lua_Debug *luaDebug, int index);
    void        GetGlobals();
    int	        GetTop();
    int		Type(int index);
    double	ToNumber(int index);
    int         ToBoolean(int index);
    wxString    ToString(int index);
    const void *ToPointer(int index);
    bool	IsCFunction(int index);
    const void *ToCFunction(int index);
    const void *ToUserData(int index);
    int         GetTag(int index);
    int         GetN(int index);
    int		Ref();
    int		GetRef(int ref);
    void	Pop(int count);
    void	PushNil();
    void	PushValue(int index);
    int		Next(int index);
    bool	IsLuaTable(int index) const;
    lua_State  *GetLuaState() const { return m_luaState; }

    wxString GetTableInfo(int index);
    wxString GetUserDataInfo(int index, bool full = true);

    static wxString MakeNumber(double dnum);
    static wxString MakeBoolean(int num);

    lua_State *m_luaState;
    wxArrayInt m_references;
};

// ----------------------------------------------------------------------------
// wxLuaStackFrame
// ----------------------------------------------------------------------------

class wxLuaStackFrame : public wxDialog
{
public:
    wxLuaStackFrame(wxWindow    *parent,
               const wxString   &title,
               const wxPoint    &pos,
               const wxSize     &size,
               wxLuaDebugServer *pServer);

    wxLuaStackFrame(wxWindow    *parent,
               const wxString   &title,
               const wxPoint    &pos,
               const wxSize     &size,
               wxLuaInterface   *luaInterface);

    ~wxLuaStackFrame();

    void OnSizeWindow(wxSizeEvent& event);
    void OnSelectStack(wxCommandEvent &event);
    void OnItemExpanding(wxTreeEvent &event);
    void OnCloseDialog(wxCommandEvent &event);

    void SelectStack(int nCurrentSel);
    void ItemExpanding(const wxTreeItemId &itemId);
    void SizeWindow(int nWidth, int nHeight);

    void FillStackCombobox(const wxLuaDebugData *pDebugData);
    void FillStackEntry(int nEntry, const wxLuaDebugData *pSortedList);
    void FillTableEntry(wxTreeItemId itemNode, const wxLuaDebugData *pSortedList);

private:
    void Construct();

protected:
    wxComboBox                 *m_stackComboBox;
    wxRemotelyScrolledTreeCtrl *m_treeControl;
    wxThinSplitterWindow       *m_treeSplitter;
    wxThinSplitterWindow       *m_valueSplitter;
    wxSplitterScrolledWindow   *m_scrolledWindow;
    wxButton                   *m_dismissButton;
    wxLuaStackDataWindow       *m_firstValueWindow;
    wxLuaStackDataWindow       *m_secondValueWindow;
    wxLuaInterface             *m_luaInterface;
    wxLuaDebugServer           *m_pServer;
    int				m_nCurrentSel;

    DECLARE_EVENT_TABLE()

private:

    friend class wxLuaStackDataWindow;
};

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

#define idSTACK_FRAME             2000
#define idSTACK_COMBOBOX          2001
#define idSCROLLED_WINDOW         2002
#define idSPLITTER_WINDOW         2003
#define idSTACKTREE_CTRL      	  2004
#define idVALUE_SPLITTER_WINDOW	  2005
#define idFIRST_VALUE_WINDOW      2006
#define idSECOND_VALUE_WINDOW     2007
#define idDISMISS_BUTTON          2008

// ----------------------------------------------------------------------------
// wxLuaStackTree
// ----------------------------------------------------------------------------

class wxLuaStackTree: public wxRemotelyScrolledTreeCtrl
{
	DECLARE_CLASS(wxLuaStackTree)
public:
    wxLuaStackTree(wxWindow     *parent,
                   wxWindowID	 id,
                   const wxPoint &pt    = wxDefaultPosition,
                   const wxSize  &sz    = wxDefaultSize,
                   long		  style = wxTR_HAS_BUTTONS);
    ~wxLuaStackTree();

    void DeleteAllItems();

    DECLARE_EVENT_TABLE()

private:
    wxImageList *m_imageList;
};

// ----------------------------------------------------------------------------
// wxLuaStackDataWindow
// ----------------------------------------------------------------------------

class wxLuaStackDataWindow : public wxTreeCompanionWindow
{
public:
    wxLuaStackDataWindow(wxWindow      *parent,
                         wxWindowID		id      = -1,
                         const wxPoint &pos     = wxDefaultPosition,
                         const wxSize  &sz		= wxDefaultSize,
                         long			style   = 0,
                         bool			fFirst  = true);

// Overrides
    virtual void DrawItem(wxDC &dc, wxTreeItemId id, const wxRect &rect);

private:
    bool        m_fFirst;

    DECLARE_EVENT_TABLE()
};
#endif //_WX_LUA_STACKTREE_H_
