#pragma once
#include "afxwin.h"
#include <vector>
#include <map>
#include <list>
template<class ARG_KEY> inline UINT AFXAPI HashKey(ARG_KEY key) { return (UINT)(uintptr_t)key; }
template<class T, class A=const T&> class CArray : public std::vector<T> { public: int GetSize() const { return (int)this->size(); } int Add(A v){ this->push_back(v); return (int)this->size()-1; } void RemoveAll(){ this->clear(); } };
template<class KEY, class ARG_KEY, class VALUE, class ARG_VALUE> class CMap {
public:
    std::map<KEY, VALUE> m;
    CMap(int = 10) {}
    int GetCount() const { return (int)m.size(); }
    BOOL IsEmpty() const { return m.empty() ? TRUE : FALSE; }
    BOOL Lookup(ARG_KEY k, VALUE& v) const { auto it = m.find(k); if (it == m.end()) return FALSE; v = it->second; return TRUE; }
    VALUE& operator[](ARG_KEY k) { return m[k]; }
    void SetAt(ARG_KEY k, ARG_VALUE v) { m[k] = v; }
    BOOL RemoveKey(ARG_KEY k) { return m.erase(k) ? TRUE : FALSE; }
    void RemoveAll() { m.clear(); }
    POSITION GetStartPosition() const { return m.empty() ? nullptr : (POSITION)1; }
    void GetNextAssoc(POSITION& pos, KEY& k, VALUE& v) const {
        size_t idx = (size_t)pos - 1;
        auto it = m.begin(); std::advance(it, idx);
        k = it->first; v = it->second;
        pos = (idx + 1 < m.size()) ? (POSITION)(idx + 2) : nullptr;
    }
};
template<class T, class A=const T&> class CList : public std::list<T> {
public:
    int GetCount() const { return (int)this->size(); }
    BOOL IsEmpty() const { return this->empty() ? TRUE : FALSE; }
    void AddTail(A v) { this->push_back(v); }
    void AddHead(A v) { this->push_front(v); }
    void RemoveAll() { this->clear(); }
};
