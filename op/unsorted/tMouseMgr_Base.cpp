// tMouseMgr_Base: base class of the game's mouse managers.
// Original source file unknown; functions grouped by class (op/UNITS.tsv).

// The class is in unsorted/tMouseMgr_Base.h; empty lines keep the line numbers.
#include "unsorted/tMouseMgr_Base.h"





// FUNCTION: STARFLEETOP 0x0040bd69
inline tMouseMgr_Base::~tMouseMgr_Base()
{
}

// FUNCTION: STARFLEETOP 0x0040bd70
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no
// source line; it is written out as a member. The original inlines the empty
// destructor here, so the destructor is inline (HYPOTHESIS: defined in the class).
tMouseMgr_Base *tMouseMgr_Base::scalar_deleting_destructor(unsigned char flags)
{ tMouseMgr_Base::~tMouseMgr_Base(); if (flags & 1) ::operator delete(this); return this; }

// tTimerResponse: the callback interface twClock::mSetTimer takes (SDK
// symbol). Its first virtual is what a timer calls when it fires.
#include "Tiger/tTimerResponse.h"
#include "Tiger/tatomic.h"








// The class is in unsorted/tMouseMgr_Ex.h; empty lines keep the line numbers.
#include "unsorted/tMouseMgr_Ex.h"



















// The destructor calls mDone, then destroys the tAtomicLock member at +0x14; the original
// inlines ~tMouseMgr_Base here.
#include "Tiger/tatomic.h"
// FUNCTION: STARFLEETOP 0x0040bd95
// FUNCTION: STARFLEETOP 0x0040bdb1
inline tMouseMgr_Ex::~tMouseMgr_Ex()
{
    mDone();
}
// MATCH-ONLY: the destructor is inline (tSfcMouseMgr_Ex expands it); this exists only to make this
// unit emit it and its scalar deleting destructor; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_0040bdb1()
{
    tMouseMgr_Ex mgr;
}
#pragma inline_depth()
// FUNCTION: STARFLEETOP 0x0040bd8d
void tMouseMgr_Ex::tTimer::fn_0040bd8d()
{
    m_owner->mAsync();
}
