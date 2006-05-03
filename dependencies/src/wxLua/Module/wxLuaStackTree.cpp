/////////////////////////////////////////////////////////////////////////////
// Name:        StackTree.cpp
// Purpose:     Display the lua stack in a dialog.
// Author:      J. Winwood
// Created:     February 2002
// Copyright:   (c) 2002 Lomtick Software. All rights reserved.
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#ifdef __GNUG__
    #pragma implementation "wxLuaStackTree.h"
#endif

#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include "wx/imaglist.h"
#include "wxLuaStackTree.h"
#include "wxLuaInternals.h"
#include "wxLua.h"
#include "wxLuaDebugIO.h"
#include "wxLuaDebugServer.h"
#include "wxLuaLibrary.h"

#if defined(__WXGTK__) || defined(__WXMAC__) || defined(__WXMOTIF__)
    #include "../wxLua.xpm"
#endif

#if !defined(__WXMSW__) || wxUSE_XPM_IN_MSW
/* Closed folder */
static char * icon1_xpm[] = 
{
    /* width height ncolors chars_per_pixel */
    "16 16 6 1",
    /* colors */
    "   s None  c None",
    ".  c #000000",
    "+  c #c0c0c0",
    "@  c #808080",
    "#  c #ffff00",
    "$  c #ffffff",
    /* pixels */
    "                ",
    "   @@@@@        ",
    "  @#+#+#@       ",
    " @#+#+#+#@@@@@@ ",
    " @$$$$$$$$$$$$@.",
    " @$#+#+#+#+#+#@.",
    " @$+#+#+#+#+#+@.",
    " @$#+#+#+#+#+#@.",
    " @$+#+#+#+#+#+@.",
    " @$#+#+#+#+#+#@.",
    " @$+#+#+#+#+#+@.",
    " @$#+#+#+#+#+#@.",
    " @@@@@@@@@@@@@@.",
    "  ..............",
    "                ",
    "                "
};

/* File */
static char * icon2_xpm[] = 
{
    /* width height ncolors chars_per_pixel */
    "16 16 3 1",
    /* colors */
    "     s None    c None",
    ".    c #000000",
    "+    c #ffffff",
    /* pixels */
    "                ",
    "  ........      ",
    "  .++++++..     ",
    "  .+.+.++.+.    ",
    "  .++++++....   ",
    "  .+.+.+++++.   ",
    "  .+++++++++.   ",
    "  .+.+.+.+.+.   ",
    "  .+++++++++.   ",
    "  .+.+.+.+.+.   ",
    "  .+++++++++.   ",
    "  .+.+.+.+.+.   ",
    "  .+++++++++.   ",
    "  ...........   ",
    "                ",
    "                "
};
#endif

wxLuaDebugDataItem::wxLuaDebugDataItem(const wxString &itemName,
                                       const wxString &itemType,
                                       const wxString &itemValue,
                                       int         nReference,
                                       int         nIndex,
                                       bool        fExpanded)
{
    m_itemName    = itemName;
    m_itemType    = itemType;
    m_itemValue   = itemValue;
    m_nReference  = nReference;
    m_nIndex      = nIndex;
    m_fExpanded   = fExpanded;
}

wxLuaDebugDataItem::wxLuaDebugDataItem(const wxLuaDebugDataItem &treeItem)
{
    m_itemName    = treeItem.m_itemName;
    m_itemType    = treeItem.m_itemType;
    m_itemValue   = treeItem.m_itemValue;
    m_nReference  = treeItem.m_nReference;
    m_nIndex      = treeItem.m_nIndex;
    m_fExpanded   = treeItem.m_fExpanded;
}

wxLuaDebugData::wxLuaDebugData() :
    wxLuaDebugDataItemArray(SortFunction)
{
}

wxLuaDebugData::~wxLuaDebugData()
{
    size_t idx;
    for (idx = 0; idx < Count(); ++idx)
    {
        const wxLuaDebugDataItem *pData = Item(idx);
        delete pData;
    }
}

wxLuaDebugData *wxLuaDebugData::Clone()
{
    wxLuaDebugData *pCloneData = new wxLuaDebugData;
    if (pCloneData != NULL)
    {
        size_t idx;
        for (idx = 0; idx < Count(); ++idx)
        {
            const wxLuaDebugDataItem *pOldData = Item(idx);
            if (pOldData != NULL)
                pCloneData->Add(new wxLuaDebugDataItem(*pOldData));
        }
    }
    return pCloneData;
}

int wxLuaDebugData::SortFunction(wxLuaDebugDataItem *elem1, wxLuaDebugDataItem *elem2 )
{
    return wxStrcmp(elem1->GetName(), elem2->GetName());
}

// ----------------------------------------------------------------------------
// wxLuaStackFrame
// ----------------------------------------------------------------------------

wxLuaStackFrame::wxLuaStackFrame(wxWindow         *parent, 
                                 const wxString   &title, 
                                 const wxPoint    &pos, 
                                 const wxSize     &size, 
                                 wxLuaDebugServer *pServer)
    : wxDialog(parent, idSTACK_FRAME, title, pos, size, wxCAPTION | wxSYSTEM_MENU | wxDIALOG_MODAL | wxRESIZE_BORDER),
         m_luaInterface(NULL),
         m_pServer(pServer)
{
    Construct();
}

wxLuaStackFrame::wxLuaStackFrame(wxWindow	  *parent, 
                                 const wxString   &title, 
                                 const wxPoint    &pos, 
                                 const wxSize     &size, 
                                 wxLuaInterface   *luaInterface)
       : wxDialog(parent, idSTACK_FRAME, title, pos, size,  wxCAPTION | wxSYSTEM_MENU | wxDIALOG_MODAL | wxRESIZE_BORDER),
         m_luaInterface(luaInterface),
         m_pServer(NULL)
{
    Construct();
}

wxLuaStackFrame::~wxLuaStackFrame()
{
    if (m_pServer != NULL)
        m_pServer->CleanupDebugReferences();		

    if (m_pServer != NULL)
        wxGetBaseApp()->SetStackFrame(NULL);
}

void wxLuaStackFrame::Construct()
{
    m_treeSplitter      = NULL;
    m_valueSplitter     = NULL;
    m_scrolledWindow    = NULL;
    m_treeControl       = NULL;
    m_firstValueWindow  = NULL;
    m_secondValueWindow = NULL;

    if (m_pServer != NULL)
        wxGetBaseApp()->SetStackFrame(this);

    m_stackComboBox = new wxComboBox( this,
                                      idSTACK_COMBOBOX,
                                      wxEmptyString,
                                      wxPoint(0, 0),
                                      wxDefaultSize,
                                      0, 
                                      NULL,
                                      wxCB_DROPDOWN | wxCB_READONLY);
    
    m_scrolledWindow = new wxSplitterScrolledWindow(this, 
                                                    idSCROLLED_WINDOW, 
                                                    wxDefaultPosition,
                                                    wxDefaultSize, 
                                                    wxNO_BORDER | wxCLIP_CHILDREN | wxVSCROLL);
                                                    

#if wxCHECK_VERSION(2, 3, 0)	
    m_dismissButton = new wxButton(this,
                                   idDISMISS_BUTTON,
                                   _("Cancel"),
                                   wxDefaultPosition,
                                   wxDefaultSize,
                                   wxBU_EXACTFIT);
#else
    m_dismissButton = new wxButton(this,
                                   idDISMISS_BUTTON,
                                   _("Cancel"),
                                   wxDefaultPosition,
                                   wxDefaultSize);
#endif
    m_dismissButton->SetDefault();
    m_treeSplitter = new wxThinSplitterWindow(m_scrolledWindow, 
                                              idSPLITTER_WINDOW, 
                                              wxDefaultPosition,
                                              wxDefaultSize, 
                                              wxSP_3DBORDER | wxCLIP_CHILDREN);
    m_treeSplitter->SetSashSize(2);

	/* Note the wxTR_ROW_LINES style: draws horizontal lines between items */
#if wxCHECK_VERSION(2, 3, 0)	
    m_treeControl = new wxLuaStackTree(m_treeSplitter, 
                                       idSTACKTREE_CTRL, 
                                       wxDefaultPosition,
                                       wxDefaultSize, 
                                       wxTR_HAS_BUTTONS | wxTR_NO_LINES | wxNO_BORDER | wxTR_ROW_LINES );
#else
    m_treeControl = new wxLuaStackTree(m_treeSplitter, 
                                       idSTACKTREE_CTRL, 
                                       wxDefaultPosition,
                                       wxDefaultSize, 
                                       wxTR_HAS_BUTTONS | wxTR_NO_LINES | wxNO_BORDER);
#endif
    m_valueSplitter = new wxThinSplitterWindow(m_treeSplitter, 
                                               idVALUE_SPLITTER_WINDOW, 
                                               wxDefaultPosition,
                                               wxDefaultSize, 
                                               wxSP_NOBORDER | wxCLIP_CHILDREN);
    m_valueSplitter->SetSashSize(2);
    
    m_firstValueWindow = new wxLuaStackDataWindow(m_valueSplitter, 
                                                  idFIRST_VALUE_WINDOW, 
                                                  wxDefaultPosition,
                                                  wxDefaultSize, 
                                                  wxNO_BORDER);
    m_secondValueWindow = new wxLuaStackDataWindow(m_valueSplitter, 
                                                   idSECOND_VALUE_WINDOW, 
                                                   wxDefaultPosition,
                                                   wxDefaultSize, 
                                                   wxNO_BORDER,
                                                   false);    
                                             
    m_treeSplitter->SetSashPosition(25);
    m_treeSplitter->SetMinimumPaneSize(10);
    m_treeSplitter->SplitVertically(m_treeControl, m_valueSplitter);
    
    m_valueSplitter->SetSashPosition(125);
    m_valueSplitter->SetMinimumPaneSize(10);
    m_valueSplitter->SplitVertically(m_firstValueWindow, m_secondValueWindow);
    
    m_scrolledWindow->SetTargetWindow(m_treeControl);
    m_scrolledWindow->EnableScrolling(FALSE, FALSE);

    // Let the two controls know about each other
    m_firstValueWindow->SetTreeCtrl(m_treeControl);
    m_secondValueWindow->SetTreeCtrl(m_treeControl);
    m_treeControl->SetCompanionWindows(m_firstValueWindow, m_secondValueWindow);
    
    // set the frame icon
#if wxCHECK_VERSION(2, 3, 0)	
    SetIcon(wxICON(LUA));
#endif

    int nWidth, nHeight;
    GetClientSize(&nWidth, &nHeight);
    SizeWindow(nWidth, nHeight);

    if (m_pServer != NULL)
	m_pServer->EnumerateStack();		
    else
    {	
	wxLuaDebugData *pSortedList = m_luaInterface->BuildStack();
	if (pSortedList != NULL)        
        {
            FillStackCombobox(pSortedList);
            delete pSortedList;
        }
    }
}

void wxLuaStackFrame::FillStackCombobox(const wxLuaDebugData *pSortedList)
{
    size_t idx;

    m_stackComboBox->Clear();

    for (idx = 0; idx < pSortedList->Count(); ++idx)
    {
	const wxLuaDebugDataItem *item = pSortedList->Item(idx);
#if defined(__WXMAC__)
	// Mac is dying on the two parameter version...don't know how to fix.
	m_stackComboBox->Append(item->GetName());
#else
	m_stackComboBox->Append(item->GetName(), (void *) item->GetReference());        
#endif
    }
	
    if (pSortedList->Count() > 0)
    {
	m_stackComboBox->SetSelection(0);
	SelectStack(0);
    }
}

BEGIN_EVENT_TABLE(wxLuaStackFrame, wxDialog)
    EVT_SIZE(wxLuaStackFrame::OnSizeWindow)
    EVT_COMBOBOX(idSTACK_COMBOBOX, wxLuaStackFrame::OnSelectStack)
    EVT_TREE_ITEM_EXPANDING(idSTACKTREE_CTRL, wxLuaStackFrame::OnItemExpanding)
    EVT_BUTTON(idDISMISS_BUTTON, wxLuaStackFrame::OnCloseDialog) 
END_EVENT_TABLE()

void wxLuaStackFrame::OnSizeWindow(wxSizeEvent &event)
{
    wxSize size = event.GetSize();
    SizeWindow(size.x, size.y);
}

void wxLuaStackFrame::SizeWindow(int nWidth, int nHeight)
{
    int nComboWidth, nComboHeight, nButtonWidth, nButtonHeight;
    m_stackComboBox->GetSize(&nComboWidth, &nComboHeight);
    m_dismissButton->GetSize(&nButtonWidth, &nButtonHeight);
    nComboHeight += 2; // makes it look a little better
    m_stackComboBox->SetSize(0, 0, nWidth, -1);
    m_scrolledWindow->SetSize(0, 
                              nComboHeight, 
                              nWidth, 
                              nHeight - 15 - nComboHeight - nButtonHeight);
    m_dismissButton->SetSize((nWidth / 2) - (nButtonWidth / 2),
                             nHeight - 5 - nComboHeight,
                             nButtonWidth,
                             nButtonHeight);
}

void wxLuaStackFrame::OnSelectStack(wxCommandEvent &event)
{
    SelectStack(event.GetSelection());
}

void wxLuaStackFrame::SelectStack(int nCurrentSel)
{
    m_nCurrentSel = nCurrentSel;
    int nEntry = (int) m_stackComboBox->GetClientData(nCurrentSel);

    if (m_pServer != NULL)
    {
        m_pServer->EnumerateStackEntry(nEntry);
    }
    else
    {	    
        wxLuaDebugData *pSortedList = m_luaInterface->BuildStackList(nEntry);
        if (pSortedList != NULL)
        {
            FillStackEntry(nEntry, pSortedList);
            delete pSortedList;
        }
    }
}

void wxLuaStackFrame::FillStackEntry(int /*nEntry*/, const wxLuaDebugData *pSortedList)
{
    m_treeControl->DeleteAllItems();
    wxTreeItemId rootItem = m_treeControl->AddRoot(_("Locals"), -1, -1);
    m_treeControl->AdjustRemoteScrollbars();
    
    size_t idx;
    for (idx = 0; idx < pSortedList->Count(); ++idx)
    {
        const wxLuaDebugDataItem *item = pSortedList->Item(idx);
	    
        int nOffset = 1;
        if (item->GetReference() != LUA_NOREF)
            nOffset = 0;
	    
        wxTreeItemId treeNode = m_treeControl->AppendItem(rootItem, 
                                                          item->GetName(), 
							  nOffset, 
							  nOffset, 
							  new wxLuaDebugDataItem(*item));
	    
        if (item->GetReference() != LUA_NOREF)
            m_treeControl->SetItemHasChildren(treeNode);            
    }        

//  If at global scope, process globals
    if (m_nCurrentSel == m_stackComboBox->GetCount() - 1)
    {
	if (m_pServer != NULL)
            m_pServer->EnumerateTable(-1, -1, rootItem);
        else
        {
            wxLuaDebugData *pSortedList = m_luaInterface->GetGlobalData();
            const wxLuaDebugDataItem *item = pSortedList->Item(0);

            wxTreeItemId treeNode = m_treeControl->AppendItem (rootItem, 
							       item->GetName(), 
                                                               0, 
                                                               0,
                                                               new wxLuaDebugDataItem(*item));
			
            if (item->GetReference() != LUA_NOREF)
                m_treeControl->SetItemHasChildren(treeNode);

            m_luaInterface->GetDerivedAndTrackedItems(m_treeControl, rootItem);

            delete pSortedList;
        }
    }

    m_treeControl->Expand(rootItem);
}

void wxLuaStackFrame::OnItemExpanding(wxTreeEvent &event)
{
    ItemExpanding(event.GetItem());
}

void wxLuaStackFrame::ItemExpanding(const wxTreeItemId &itemNode)
{
    if (itemNode)
    {
	wxLuaDebugDataItem *pDebugData = (wxLuaDebugDataItem *)m_treeControl->GetItemData(itemNode);
	if (pDebugData != NULL)
	{
            int nRef = pDebugData->GetReference();
            if (nRef != LUA_NOREF)
            {
		int nIndex = pDebugData->GetIndex() + 1;
		if (!pDebugData->IsExpanded())
		{
                    pDebugData->SetExpanded(true);
                    
                    if (m_pServer != NULL)
                    {
                        m_pServer->EnumerateTable(nRef, nIndex, itemNode);
                    }
                    else
                    {
			// insert items
			wxLuaDebugData *pSortedList = m_luaInterface->BuildTableList(nRef, nIndex);
			if (pSortedList != NULL)
			{
                            FillTableEntry(itemNode, pSortedList);
                            delete pSortedList;
                        }
                    }
                }
            }
        }
    }
}

void wxLuaStackFrame::FillTableEntry(wxTreeItemId itemNode, const wxLuaDebugData *pSortedList)
{
    if (pSortedList->Count() == 0)
        m_treeControl->SetItemHasChildren(itemNode, false);
    else
    {
        size_t count;
        for (count = 0; count < pSortedList->Count(); ++count)
        {
            const wxLuaDebugDataItem *item = pSortedList->Item(count);

            int nOffset = 1;
            if (item->GetReference() != LUA_NOREF)
                nOffset = 0;
		
            wxTreeItemId treeNode = m_treeControl->AppendItem(itemNode, 
                                                              item->GetName(), 
                                                              nOffset, 
                                                              nOffset, 
                                                              new wxLuaDebugDataItem(*item));    
            if (item->GetReference() != LUA_NOREF)
		m_treeControl->SetItemHasChildren(treeNode);
        }
    }
    m_treeControl->Expand(itemNode);
}

void wxLuaStackFrame::OnCloseDialog(wxCommandEvent & /*event*/)
{
    EndModal(0);
}

// ----------------------------------------------------------------------------
// wxLuaStackTree
// ----------------------------------------------------------------------------

wxLuaStackTree::wxLuaStackTree(wxWindow	     *parent, 
                               wxWindowID     id, 
                               const wxPoint &pt,
                               const wxSize  &sz, 
                               long           style):
        wxRemotelyScrolledTreeCtrl(parent, id, pt, sz, style)
{
    m_imageList = new wxImageList(16, 16, TRUE);
#if !defined(__WXMSW__) // || wxUSE_XPM_IN_MSW
    m_imageList->Add(wxIcon(icon1_xpm));
    m_imageList->Add(wxIcon(icon2_xpm));
#elif defined(__WXMSW__)
    m_imageList->Add(wxIcon(wxT("wxICON_SMALL_CLOSED_FOLDER"), wxBITMAP_TYPE_ICO_RESOURCE));
    m_imageList->Add(wxIcon(wxT("wxICON_SMALL_FILE"),	       wxBITMAP_TYPE_ICO_RESOURCE));
#else
#error "Sorry, we don't have icons available for this platforms."
#endif
    SetImageList(m_imageList);
}

IMPLEMENT_CLASS(wxLuaStackTree, wxRemotelyScrolledTreeCtrl)

BEGIN_EVENT_TABLE(wxLuaStackTree, wxRemotelyScrolledTreeCtrl)
END_EVENT_TABLE()

wxLuaStackTree::~wxLuaStackTree()
{
    SetImageList(NULL);
    delete m_imageList;
}

// ----------------------------------------------------------------------------
// wxLuaStackDataWindow
// ----------------------------------------------------------------------------
BEGIN_EVENT_TABLE(wxLuaStackDataWindow, wxTreeCompanionWindow)
END_EVENT_TABLE()

wxLuaStackDataWindow::wxLuaStackDataWindow(wxWindow      *parent, 
                                           wxWindowID     id,
                                           const wxPoint &pos,
                                           const wxSize  &sz,
                                           long           style,
                                           bool           fFirst):
    wxTreeCompanionWindow(parent, id, pos, sz, style),
    m_fFirst(fFirst)
{
    SetBackgroundColour(*wxWHITE);
}

void wxLuaStackDataWindow::DrawItem(wxDC &dc, wxTreeItemId id, const wxRect &rect)
{
    if (m_treeControl)
    {
        wxLuaDebugDataItem *itemData = (wxLuaDebugDataItem *) m_treeControl->GetItemData(id);

        dc.SetTextForeground(*wxBLACK);
        dc.SetBackgroundMode(wxTRANSPARENT);

        int textWidth, textHeight = 0;
	if (itemData != NULL)
	{
            if (m_fFirst)
		dc.GetTextExtent(itemData->GetType(), &textWidth, &textHeight);
            else
		dc.GetTextExtent(itemData->GetValue(), &textWidth, &textHeight);
        }

        int x = 5;
        int y = rect.GetY() + wxMax(0, (rect.GetHeight() - textHeight) / 2);

	if (itemData != NULL)
	{
            if (m_fFirst)
		dc.DrawText(itemData->GetType(), x, y);
            else
		dc.DrawText(itemData->GetValue(), x, y);
        }
    }
}

// ----------------------------------------------------------------------------
// wxLuaInterface (local)
// ----------------------------------------------------------------------------

wxLuaInterface::wxLuaInterface(lua_State *luaState) : m_luaState(luaState)
{
}

wxLuaInterface::~wxLuaInterface()
{
    size_t idx, idxMax = m_references.GetCount();
    for (idx = 0; idx < idxMax; ++idx)
    {
        int iItem = m_references.Item(idx);
        tremove(m_luaState, iItem);
    }
}

int wxLuaInterface::GetStack(int nIndex, lua_Debug *luaDebug)
{
    return lua_getstack(m_luaState, nIndex, luaDebug);
}

bool wxLuaInterface::GetInfo(const wxString &what, lua_Debug *luaDebug)
{
    return (lua_getinfo(m_luaState, wx2lua(what), luaDebug) != 0);
}

wxString wxLuaInterface::GetLocal(lua_Debug *luaDebug, int index)
{
    return lua2wx(lua_getlocal(m_luaState, luaDebug, index));
}

void wxLuaInterface::GetGlobals()
{
    lua_pushvalue(m_luaState, LUA_GLOBALSINDEX);
}

int	wxLuaInterface::GetTop()
{
    return lua_gettop(m_luaState);
}

int	wxLuaInterface::Type(int index)
{
    return lua_type(m_luaState, index);
}

double wxLuaInterface::ToNumber(int index)
{
    return lua_tonumber(m_luaState, index);
}

int wxLuaInterface::ToBoolean(int index)
{
    return lua_toboolean(m_luaState, index);
}

wxString wxLuaInterface::ToString(int index)
{
    return lua2wx(lua_tostring(m_luaState, index));
}

const void *wxLuaInterface::ToPointer(int index)
{
    return lua_topointer(m_luaState, index);
}

bool wxLuaInterface::IsCFunction(int index)
{
    return lua_iscfunction(m_luaState, index) != 0;
}

const void *wxLuaInterface::ToCFunction(int index)
{
    return (const void *) lua_tocfunction(m_luaState, index);
}

const void *wxLuaInterface::ToUserData(int index)
{
    return lua_touserdata(m_luaState, index);
}

int wxLuaInterface::GetTag(int index)
{
    return ttag(m_luaState, index);
}

int wxLuaInterface::GetN(int index)
{
    return luaL_getn(m_luaState, index);
}

int wxLuaInterface::Ref()
{
    int nReference = tinsert(m_luaState, -1);
    m_references.Add(nReference);
    return nReference;
}

int wxLuaInterface::GetRef(int ref)
{
    return tget(m_luaState, ref);
}

void wxLuaInterface::Pop(int count)
{
    lua_pop(m_luaState, count);
}

void wxLuaInterface::PushNil()
{
    lua_pushnil(m_luaState);
}

void wxLuaInterface::PushValue(int index)
{
    lua_pushvalue(m_luaState, index);
}

int wxLuaInterface::Next(int index)
{
    return lua_next(m_luaState, index);
}

wxLuaDebugData *wxLuaInterface::BuildStack()
{
    wxLuaDebugData *pSortedList = new wxLuaDebugData();
    
    int       nIndex    = 0;
    lua_Debug luaDebug;
    
    bool fFirst = true;

    while (GetStack(nIndex, &luaDebug) != 0)
    {
	if (GetInfo(wxT("Sln"), &luaDebug))
	{
            wxString itemName;

            // skip stack frames that do not have line number
            int  currentLine = luaDebug.currentline;
            if (!fFirst || (currentLine != -1))
            {
                if (currentLine == -1)
                    currentLine = 0;
                
                if (luaDebug.name != NULL)
                    itemName.Printf(_("function %s line %u"), luaDebug.name, currentLine);
                else
                    itemName.Printf(_("line %u"), currentLine);

                wxLuaDebugDataItem *item = new wxLuaDebugDataItem(itemName, wxT(""), wxT(""), nIndex, 0);
                pSortedList->Add(item);
                
                fFirst = false;
            }
        }
        
	++nIndex;
    }
    return pSortedList;
}

wxLuaDebugData *wxLuaInterface::BuildStackList(int nEntry)
{
    wxLuaDebugData *pSortedList = new wxLuaDebugData();
    if (pSortedList != NULL)
    {
        lua_Debug luaDebug;    
        if (GetStack(nEntry, &luaDebug) != 0)
        {
            int idx  = 1;
            wxString name = GetLocal(&luaDebug, idx);
            while (!name.IsEmpty())
            {                        
                bool fIsTable = false;
                wxString type;
                wxString value;
    
                switch (Type(-1))
                {
                    case LUA_TNIL:
                        type  = wxT("Nil");
                        value = wxT("nil");
                        break;
    
                    case LUA_TBOOLEAN:
                        type = wxT("Boolean");
                        value = MakeBoolean(ToBoolean(-1));
                        break;

                    case LUA_TNUMBER:
                        type = wxT("Number");
                        value = MakeNumber(ToNumber(-1));
                        break;
                    
                    case LUA_TSTRING:
                        type  = wxT("String");
                        value = ToString(-1);
                        break;
    
                    case LUA_TTABLE:
                        type  = wxT("Table");
                        value = GetTableInfo(-1);
                        fIsTable = true;
                        break;
    
                    case LUA_TFUNCTION:
                        if (IsCFunction(-1))
                        {
                            type  = wxT("C Function");
                            value.Printf(wxT("%p"), ToCFunction(-1));
                        }
                        else
                        {
                            type = wxT("Lua Function");
                            value.Printf(wxT("%p"), ToPointer(-1));
                        }
                        break;
    
                    case LUA_TUSERDATA:
                        type  = wxT("User Data");
                        value = GetUserDataInfo(-1);
                        break;
                    
                    case LUA_TLIGHTUSERDATA:
                        type  = wxT("Light User Data");
                        value = GetUserDataInfo(-1, false);
                        break;

                    case LUA_TTHREAD:
                        type  = wxT("Thread");
                        value.Printf(wxT("%p"), ToPointer(-1));
                        break;
                }
    
                int nRef = LUA_NOREF;
    
                if (fIsTable)
		{
                    nRef = Ref();
		}
		else
                    Pop(1);
    
                wxLuaDebugDataItem *item = new wxLuaDebugDataItem(name, type, value, nRef, 0);
                pSortedList->Add(item);
                
                name = GetLocal(&luaDebug, ++idx);
            }
        }    
    }
    
    return pSortedList;
}

wxLuaDebugData *wxLuaInterface::BuildTableList(int nRef, int nIndex)
{
    wxLuaDebugData *pSortedList = new wxLuaDebugData();
    if (pSortedList != NULL && GetRef(nRef) != 0)
    {
        int nTop = GetTop();
    
        // start iterating
        PushNil();    
        while (Next(nTop) != 0)
        {
            bool     fIsTable = false;
            wxString type;
            wxString value;
            wxString name;
    
            // get the index
            switch (Type(-2))
            {
                case LUA_TNIL:
                    name = wxT("Nil");
                    break;

                case LUA_TBOOLEAN:
                    name = MakeBoolean(ToBoolean(-2));
                    break;
                
                case LUA_TNUMBER:
                    name = MakeNumber(ToNumber(-2));
                    break;
    
                case LUA_TSTRING:
                    name = ToString(-2);
                    break;
    
                case LUA_TTABLE:
                    name = GetTableInfo(-2);
                    break;
    
                case LUA_TFUNCTION:
                    if (IsCFunction(-2))
                        name.Printf(wxT("%p"), ToCFunction(-2));
                    else
                        name.Printf(wxT("%p"), ToPointer(-2));
                    break;
    
                case LUA_TUSERDATA:
                    name = GetUserDataInfo(-2);
                    break;
                
                case LUA_TLIGHTUSERDATA:
                    name = GetUserDataInfo(-2, false);
                    break;
            }
    
            // get the value
            switch (Type(-1))
            {
                case LUA_TNIL:
                    type  = wxT("Nil");
                    value = wxT("nil");
                    break;
    
                case LUA_TBOOLEAN:
                    value = MakeBoolean(ToBoolean(-1));
                    type = wxT("Boolean");
                    break;

                case LUA_TNUMBER:
                    value = MakeNumber(ToNumber(-1));
                    type = wxT("Number");
                    break;
    
                case LUA_TSTRING:
                    type  = wxT("String");
                    value = ToString(-1);
                    break;
    
                case LUA_TTABLE:
                    type  = wxT("Table");
                    value = GetTableInfo(-1);
                    fIsTable = true;
                    break;
    
                case LUA_TFUNCTION:
                    if (IsCFunction(-1))
                    {
                        type  = wxT("C Function");
                        value.Printf(wxT("%p"), ToCFunction(-1));
                    }
                    else
                    {
                        type = wxT("Lua Function");
                        value.Printf(wxT("%p"), ToPointer(-1));
                    }
                    break;
    
                case LUA_TUSERDATA:
                    type  = wxT("User Data");
                    value = GetUserDataInfo(-1);
                    break;
                
                case LUA_TLIGHTUSERDATA:
                    type  = wxT("Light User Data");
                    value = GetUserDataInfo(-1, false);
                    break;
                
                case LUA_TTHREAD:
                    type = wxT("Thread");
                    value.Printf(wxT("%p"), ToPointer(-1));
                    break;
            }
    
            int nRef = LUA_NOREF;
            if (fIsTable)
                nRef = Ref();
            else
                Pop(1);
    
            wxLuaDebugDataItem *item = new wxLuaDebugDataItem(name, type, value, nRef, nIndex);
            pSortedList->Add(item);    
        }
    
        // remove reference
        Pop(1);
    }
    return pSortedList;
}

wxString wxLuaInterface::GetTableInfo(int index)
{
    wxString tableInfo;
    
    int         nItems = GetN(index); 
    const void *pItem  = ToPointer(index);
    
    if (nItems == 0)
        tableInfo.Printf(wxT("%p"), pItem);
    else
        tableInfo.Printf(wxT("%p approx %u items)"), pItem, nItems);        
    
    return tableInfo;
}

wxString wxLuaInterface::GetUserDataInfo(int index, bool full)
{
    wxString userdatainfo;
    
    if (full)
    {
        wxString pTagName;
        int nTag = GetTag(index);
        
        if (nTag != TLUA_NOTAG)
            pTagName = lua2wx(GetLuaTagName(m_luaState, nTag));
        
        if (pTagName != wxEmptyString)
            userdatainfo.Printf(wxT("%p (%s)"), ToUserData(index), pTagName.c_str());
        else
            userdatainfo.Printf(wxT("%p (%u)"), ToUserData(index), nTag);
    }
    else
        userdatainfo.Printf(wxT("%p"), ToUserData(index));
    
    return userdatainfo;
}

wxString wxLuaInterface::MakeNumber(double dnum)
{
    wxString number;
    
    long num = (long) dnum;
    if ((double) num == dnum)
    {
        if (num >= 0)
            number.Printf(wxT("%lu (0x%lx)"), num, num);
        else
            number.Printf(wxT("%ld (0x%lx)"), num, num);
    }
    else
        number.Printf(wxT("%g"), dnum);
    
    return number;
}

wxString wxLuaInterface::MakeBoolean(int num)
{
    if (num)
        return wxT("True");
    return wxT("False");
}

void wxLuaInterface::GetDerivedAndTrackedItems(wxRemotelyScrolledTreeCtrl *treeControl, wxTreeItemId rootItem)
{
    GET_LUASTATEVARS_RET(m_luaState);

    int derivedCount = 0, trackedCount = 0, appHandlerCount = 0;

    if (stateVars->m_pDerivedList)
        derivedCount = stateVars->m_pDerivedList->GetCount();
    if (stateVars->m_pTrackedList)
        trackedCount = stateVars->m_pTrackedList->GetCount();
    if (stateVars->m_pAppHandlerList)
        appHandlerCount = stateVars->m_pAppHandlerList->GetCount();

    treeControl->AppendItem (rootItem, wxT("Derived List"), 1, 1, new wxLuaDebugDataItem(_("Derived List"),  wxT("wxLuaData"), wxString::Format(wxT("%d"), derivedCount), LUA_NOREF, 0));
    treeControl->AppendItem (rootItem, wxT("Tracked List"), 1, 1, new wxLuaDebugDataItem(_("Tracked List"), wxT("wxLuaData"), wxString::Format(wxT("%d"), trackedCount), LUA_NOREF, 0));
    treeControl->AppendItem (rootItem, wxT("AppHandler List"), 1, 1, new wxLuaDebugDataItem(_("AppHandler List"), wxT("wxLuaData"), wxString::Format(wxT("%d"), appHandlerCount), LUA_NOREF, 0));
}

wxLuaDebugData *wxLuaInterface::GetGlobalData()
{
    wxLuaDebugData *pSortedList = new wxLuaDebugData();
    if (pSortedList != NULL)
    {    
        GetGlobals();
		int nRef = Ref();
        pSortedList->Add(new wxLuaDebugDataItem(wxT("Globals"), wxT(""), wxT(""), nRef, 0));
    }
    return pSortedList;
}
