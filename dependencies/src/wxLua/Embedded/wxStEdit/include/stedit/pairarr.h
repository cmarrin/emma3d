///////////////////////////////////////////////////////////////////////////////
// Name:        pairarr.h
// Purpose:     Sorted Key/Value pairs of wxArrays using a binary search lookup
// Author:      John Labenski
// Modified by: 
// Created:     1/08/2004
// RCS-ID:      $Id: pairarr.h,v 1.10 2004/07/23 15:43:41 john Exp $
// Copyright:   (c) John Labenski
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

#ifndef __WX_PAIRARR_H__
#define __WX_PAIRARR_H__

#include "wx/dynarray.h"

// ----------------------------------------------------------------------------
// DECLARE_PAIRED_DATA_ARRAYS(Tkey, TkeyArray, Tval, TvalArray, name, classexp)
// DEFINE_PAIRED_DATA_ARRAYS(Tkey, Tval, name)
//   Tkey must have the operators =, ==, <, >, <=, >=
//     They'll be sorted by using the <, >, <=, >= operators
//   Tval must have a default constructor and be able to be passed as const Tval& val
//   You must have created wxObjectArrays of Tkey with name TkeyArray
//     and of Tval named TvalArray, for example wxArrayInt and wxArrayString
//
// Creates a class named "name" that manages the TkeyArray, TvalArray data.
//   It keeps the pairs sorted in order of Tkey and uses a binary search
//   to retrieve and set the values.
//
// ----------------------------------------------------------------------------
// DECLARE_PAIREDSHIFT_DATA_ARRAYS(Tkey, TkeyArray, Tval, TvalArray, name, classexp)
// DEFINE_PAIREDSHIFT_DATA_ARRAYS(Tkey, Tval, name)
//   Tkey must have the operators =, ==, <, >, <=, >=, +=, -=, +, -
//   These are useful for integer keys since this adds the functions 
//     InsertPos and DeletePos that can be used to shift values over
//
// ----------------------------------------------------------------------------
// name() - default constructor
// name(const Tval& defaultVal) - initialize the class with the default value, 
//     see Get/SetDefaultValue.
// name(const name& other) - full copy constructor
// name(Tkey key, const Tval& val) - create with the first pair 
// int GetCount() - get the number of pairs
// int FindIndex(Tkey) - find this key returning position in pair array or wxNOT_FOUND
// size_t FindInsertIndex(Tkey) - find array position to insert key at, returns 
//     GetCount for append (check first in case count=0), the pos to insert
//     before, or the pos with existing key  (see SetValue for code)
// bool HasKey(Tkey) - does this key exist
// Tval& GetValue(Tkey) - get the value for this key or it it doesn't exist 
//     the default value, see also Get/SetDefaultValue.
// Tval& GetOrCreateValue(Tkey key) - get or create a Tval() value for this key
// void SetValue(Tkey, Tval) - set the Tval for this Tkey, replacing if exists
// bool RemoveValue(Tkey) - remove pair with this Tkey, returns if it existed
// void Clear() - clears the pair arrays
// const Tval& GetItemValue(index) const - get the Tval at this array index
// const Tkey& GetItemKey(index) const - get the Tkey at this array index
// Tval& GetItemValue(index) - get the Tval at this array index
// Tkey& GetItemKey(index) - get the Tkey at this array index
// void RemoveAt(index) - remove the key and value at this array index
// TvalArray& GetValues() - get the TvalArray
// TkeyArray& GetKeys() - get the TkeyArray (don't unsort them)
// const Tval& GetDefaultValue() const - get the default value to return for 
//   GetValue(Tkey) when the key doesn't exist. (inits to Tval())
// void SetDefaultValue(const Tval& val) - set the default value to return for
//   GetValue(Tkey) when the key doesn't exist. If your values don't have a 
//   default constructor (eg. ints) you'll want to set this.
// void Copy(const name& other) - make full copy of other
// void Sort() - sort the pairs by the keys (only necessary if you want to  
//   quickly add unorderered pairs using GetKeys().Add(x); GetValues().Add(x);)
//   You MUST keep them sorted for the lookup mechanism to work.
// name& operator=(const name& other) - make full copy of other
//
// ----------------------------------------------------------------------------
// DECLARE_PAIREDSHIFT_DATA_ARRAYS - specific functions
// bool InsertPos(Tkey pos, Tkey numPos) - for int keys, shifts pair keys 
//   greater pos by numPos up, who knows what happens for other key types
// bool DeletePos(Tkey pos, Tkey numPos) - for int keys, shifts pair keys 
//   greater than pos+numPos down and deletes pairs with keys between 
//   pos->pos+numPos, who knows what happens for other key types
//
// ============================================================================
// Examples:
//
// In you header file write this to have a pair of int keys and wxString values
// DECLARE_PAIREDSHIFT_DATA_ARRAYS(int, wxArrayInt, wxString, wxArrayString, 
//                            wxPairArrayIntSheetString, class WXDLLIMPEXP_ADV)
//
// You can even make nested pair arrays, 2D arrays (wxSheetStringSparseTable)
// WX_DECLARE_OBJARRAY_WITH_DECL(wxPairArrayIntSheetString, 
//                               wxArrayPairArrayIntSheetString,
//                               class WXDLLIMPEXP_ADV);
// DECLARE_PAIREDSHIFT_DATA_ARRAYS(int, wxArrayInt, wxPairArrayIntSheetString, 
//       wxArrayPairArrayIntSheetString, wxPairArrayIntPairArraySheetStringBase,
//       class WXDLLIMPEXP_ADV)
//
// In your source file write this to get the code for the pair array
// DEFINE_PAIREDSHIFT_DATA_ARRAYS(int, wxString, wxPairArrayIntSheetString)
// DEFINE_PAIREDSHIFT_DATA_ARRAYS(int, wxPairArrayIntSheetString, 
//                           wxPairArrayIntPairArraySheetStringBase)
//
// For string arrays you'll want this
// DECLARE_PAIRED_DATA_ARRAYS(wxString, wxArrayString, wxString, wxArrayString, 
//                            wxPairArrayStringString, class WXDLLIMPEXP_ADV)
// DEFINE_PAIRED_DATA_ARRAYS(wxString, wxString, wxPairArrayStringString)
// ============================================================================

#define DECLARE_PAIRED_DATA_ARRAYS_BASE(Tkey, TkeyArray, Tval, TvalArray, name, classexp) \
\
classexp name                                                                \
{                                                                            \
public:                                                                      \
    name() {}                                                                \
    name(const Tval& defaultVal) : m_defaultValue(defaultVal) {}             \
    name(const name& other) { Copy(other); }                                 \
    name(const Tkey& key, const Tval& val) { m_keys.Add(key); m_values.Add(val); }  \
    int GetCount() const { return m_keys.GetCount(); }                       \
    int FindIndex(const Tkey& key) const;                                    \
    size_t FindInsertIndex(const Tkey& pos) const;                           \
    bool HasKey(const Tkey& key) const { return FindIndex(key) != wxNOT_FOUND; } \
    const Tval& GetValue(const Tkey& key) const;                             \
    Tval& GetValue(const Tkey& key);                                         \
    Tval& GetOrCreateValue(const Tkey& key);                                 \
    void SetValue(const Tkey& key, const Tval& value);                       \
    bool RemoveValue(const Tkey& key);                                       \
    void Clear() { m_keys.Clear(); m_values.Clear(); }                       \
    const Tval& GetItemValue(size_t index) const { return m_values[index]; } \
    const Tkey& GetItemKey(size_t index)   const { return m_keys[index]; }   \
    Tval& GetItemValue(size_t index) { return m_values[index]; }             \
    Tkey& GetItemKey(size_t index)   { return m_keys[index]; }               \
    void RemoveAt(size_t index) { m_keys.RemoveAt(index); m_values.RemoveAt(index); } \
    const TvalArray& GetValues() const { return m_values; }                  \
    const TkeyArray& GetKeys()   const { return m_keys; }                    \
    TvalArray & GetValues() { return m_values; }                             \
    TkeyArray & GetKeys()   { return m_keys; }                               \
    const Tval& GetDefaultValue() const { return m_defaultValue; }           \
    void SetDefaultValue(const Tval& val) { m_defaultValue = val; }          \
    void Copy(const name& other) { m_keys = other.GetKeys(); m_values = other.GetValues(); } \
    void Sort() { if (GetCount() > 1) q_sort(0, GetCount()-1); }             \
    name& operator=(const name& other) { Copy(other); return *this; }        \
protected :                                                                  \
    void q_sort(int left, int right);                                        \
    TkeyArray m_keys;                                                        \
    TvalArray m_values;                                                      \
    Tval m_defaultValue;                                                     
 

#define DECLARE_PAIRED_DATA_ARRAYS(Tkey, TkeyArray, Tval, TvalArray, name, classexp) \
DECLARE_PAIRED_DATA_ARRAYS_BASE(Tkey, TkeyArray, Tval, TvalArray, name, classexp) \
};

#define DECLARE_PAIREDSHIFT_DATA_ARRAYS(Tkey, TkeyArray, Tval, TvalArray, name, classexp) \
DECLARE_PAIRED_DATA_ARRAYS_BASE(Tkey, TkeyArray, Tval, TvalArray, name, classexp) \
public: \
    bool InsertPos( Tkey pos, Tkey numPos ); \
    bool DeletePos( Tkey pos, Tkey numPos ); \
};

// ============================================================================

#define DEFINE_PAIRED_DATA_ARRAYS(Tkey, Tval, name) \
\
const Tval& name::GetValue(const Tkey& key) const \
{ \
    int n = FindIndex(key); \
    if (n != wxNOT_FOUND) return m_values[n]; \
    return m_defaultValue; \
} \
Tval& name::GetValue(const Tkey& key) \
{ \
    int n = FindIndex(key); \
    if (n != wxNOT_FOUND) return m_values[n]; \
    return m_defaultValue; \
} \
Tval& name::GetOrCreateValue(const Tkey& key) \
{ \
    size_t n = FindInsertIndex(key); \
    if (n == m_keys.GetCount())  \
        { m_keys.Add(key); m_values.Add(Tval()); } \
    else if (key != m_keys[n])  \
        { m_keys.Insert(key, n); m_values.Insert(Tval(), n); } \
    return m_values[n]; \
} \
void name::SetValue(const Tkey& key, const Tval& value) \
{ \
    size_t n = FindInsertIndex(key); \
    if (n == m_keys.GetCount())  \
        { m_keys.Add(key); m_values.Add(value); } \
    else if (key == m_keys[n])  \
        m_values[n] = value; \
    else \
        { m_keys.Insert(key, n); m_values.Insert(value, n); } \
} \
bool name::RemoveValue(const Tkey& key) \
{ \
    int n = FindIndex(key); \
    if (n != wxNOT_FOUND) { RemoveAt(n); return TRUE; } \
    return FALSE; \
} \
int name::FindIndex(const Tkey& key) const \
{ \
    int n, count = m_keys.GetCount(); int lo = 0, hi = count; \
    while ( lo < hi ) \
    { \
        n = (lo + hi)/2;             \
        const Tkey &tmp = m_keys[n]; \
        if (tmp == key) return n;    \
        if (tmp  > key) hi = n;      \
        else            lo = n + 1;  \
    } \
    return wxNOT_FOUND; \
} \
size_t name::FindInsertIndex(const Tkey& key) const \
{ \
    size_t n, count = m_keys.GetCount(); size_t lo = 0, hi = count; \
    if ((count == 0) || (key < m_keys[0])) return 0;     \
    if (key > m_keys[count-1])             return count; \
    while ( lo < hi ) \
    { \
        n = (lo + hi)/2;              \
        const Tkey &tmp = m_keys[n];  \
        if (tmp == key) return n;     \
        if (tmp  > key) hi = n;       \
        else            lo = n + 1;   \
    } \
    return lo; \
} \
void name::q_sort(int left, int right) \
{ \
    int l_hold = left, r_hold = right; \
    Tkey pivot = m_keys[left]; Tval pivotVal = m_values[left]; \
    while (left < right) \
    { \
        while ((m_keys[right] >= pivot) && (left < right)) right--;       \
        if (left != right) { m_keys[left]   = m_keys[right];              \
                             m_values[left] = m_values[right]; left++; }  \
        while ((m_keys[left] <= pivot) && (left < right)) left++;         \
        if (left != right) { m_keys[right]   = m_keys[left];              \
                             m_values[right] = m_values[left]; right--; } \
    } \
    m_keys[left] = pivot; m_values[left] = pivotVal; \
    if (l_hold < left) q_sort(l_hold, left-1); \
    if (r_hold > left) q_sort(left+1, r_hold); \
}

#define DEFINE_PAIREDSHIFT_DATA_ARRAYS(Tkey, Tval, name) \
DEFINE_PAIRED_DATA_ARRAYS(Tkey, Tval, name) \
bool name::InsertPos( Tkey key, Tkey numPos ) \
{ \
    size_t n, count = GetCount();              \
    for (n=FindInsertIndex(key); n<count; n++) \
        m_keys[n] += numPos;                   \
    return TRUE;                               \
} \
bool name::DeletePos( Tkey key, Tkey numPos ) \
{ \
    Tkey pos_right = key+numPos;               \
    int n, count = GetCount();                 \
    for (n=FindInsertIndex(key); n<count; n++) \
    { \
        Tkey &k = m_keys[n];                              \
        if (k < pos_right) { RemoveAt(n); n--; count--; } \
        else if (k >= pos_right) { k -= numPos; }         \
    } \
    return TRUE; \
}


#endif  // __WX_PAIRARR_H__
