// =============================================================================
// DHTMLWindow__AppLeaves2008Marshaller.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DHTMLWindow__AppLeaves2008Marshaller.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "AppLeaves2008/Marshaller2008.h"
#include "util/standardout.h"

Marshaller::Marshaller(DWORD threadId) : useCount(0)
{
    this->threadId = threadId;
    Create(NULL, NULL, NULL, WS_POPUP);
}

Marshaller::~Marshaller()
{
}

LRESULT Marshaller::onExecute(UINT, WPARAM, LPARAM, BOOL&)
{
    try
    {
        boost::function0<void> function;
        {
            boost::mutex::scoped_lock lock(mutex);
            function = queue.front();
            queue.pop_front();
        }
        function();
    }
    catch (std::exception& e)
    {
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
    }
    return 0;
}

void Marshaller::post(boost::function0<void> function)
{
    {
        boost::mutex::scoped_lock lock(mutex);
        queue.push_back(function);
    }
    ::PostMessage(m_hWnd, 0x465, 0, 0);
}

void Marshaller::OnFinalMessage(HWND)
{
    delete this;
}

template class std::_Container_base_aux_alloc_real<std::allocator<boost::function0<void,std::allocator<boost::function_base> > > >;
template class std::_Deque_const_iterator<boost::function0<void,std::allocator<boost::function_base> >,std::allocator<boost::function0<void,std::allocator<boost::function_base> > >,1>;
template class std::_Deque_iterator<boost::function0<void,std::allocator<boost::function_base> >,std::allocator<boost::function0<void,std::allocator<boost::function_base> > >,1>;
