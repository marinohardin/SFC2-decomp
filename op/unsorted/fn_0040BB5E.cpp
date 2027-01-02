// Unit:      unsorted/fn_0040BB5E.cpp
// Functions: 0x0040bb5e to 0x0040bd1c, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>

#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/tSfcMouseMgr_Ex.h"

// The records are in headers of their own; empty lines keep the line numbers.
#include "unsorted/fn_0040bb5e_Rec.h"
#include "unsorted/fn_0040bb8f_Rec.h"
#include "unsorted/fn_0040bc01_Rec.h"
#include "unsorted/fn_0040bc96_Rec.h"





// FUNCTION: STARFLEETOP 0x0040bb5e
void fn_0040bb5e_Rec::fn_0040bb5e(tStream_Base* stream)
{
    stream->mByteInput(&m_00, 2);
    stream->mByteInput(&m_02, 2);
    stream->mByteInput(&m_04, 2);
}

















// FUNCTION: STARFLEETOP 0x0040bb8f
void fn_0040bb8f_Rec::fn_0040bb8f(tStream_Base* stream)
{
    stream->mByteInput(&m_00, 1);
    stream->mByteInput(&m_01, 1);
    stream->mByteInput(&m_02, 1);
    stream->mByteInput(&m_03, 1);
    stream->mByteInput(&m_04, 2);
    stream->mByteInput(&m_06, 2);
    stream->mByteInput(&m_08, 4);
    stream->mByteInput(&m_0c, 4);
}



















// FUNCTION: STARFLEETOP 0x0040bc01
void fn_0040bc01_Rec::fn_0040bc01(tStream_Base* stream)
{
    stream->mByteInput(&m_00, 4);
    stream->mByteInput(&m_04, 4);
    stream->mByteInput(&m_08, 4);
    stream->mByteInput(&m_0c, 2);
    stream->mByteInput(&m_0e, 2);
    stream->mByteInput(&m_10, 4);
    stream->mByteInput(&m_14, 4);
    stream->mByteInput(&m_18, 4);
    stream->mByteInput(&m_1c, 4);
    stream->mByteInput(&m_20, 4);
    stream->mByteInput(&m_24, 4);
}












// FUNCTION: STARFLEETOP 0x0040bc96
void fn_0040bc96_Rec::fn_0040bc96(tStream_Base* stream)
{
    stream->mByteInput(&m_00, 1);
    stream->mByteInput(&m_01, 1);
    stream->mByteInput(&m_02, 1);
    stream->mByteInput(&m_03, 1);
}

// MATCH-ONLY: inline as in tSfcMouseMgr.cpp, so that this unit's copy of the base's deleting
// destructor (0x0040bdfa) is the same.
inline tSfcMouseMgr::~tSfcMouseMgr()
{
}

// FUNCTION: STARFLEETOP 0x0040bcd4
tSfcMouseMgr_Ex::tSfcMouseMgr_Ex()
{
    m_cursors = 0;
    m_8 = 0;
    ShowCursor(FALSE);
}

// FUNCTION: STARFLEETOP 0x0040bd1c
tMouseMgr_Ex::tMouseMgr_Ex() : m_timer(this)
{
    mResetMembers();
}
