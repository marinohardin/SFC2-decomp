// Unit:      unsorted/fn_0040BB5E.cpp
// Functions: 0x0040bb5e to 0x0040bd1c, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>

#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/tSfcMouseMgr_Ex.h"

// HYPOTHESIS: a record of three 2-byte values read one by one from a stream; class unknown.
class fn_0040bb5e_Rec
{
public:
    void fn_0040bb5e(tStream_Base* stream);
    short m_00;
    short m_02;
    short m_04;
};

// FUNCTION: STARFLEETOP 0x0040bb5e
void fn_0040bb5e_Rec::fn_0040bb5e(tStream_Base* stream)
{
    stream->mByteInput(&m_00, 2);
    stream->mByteInput(&m_02, 2);
    stream->mByteInput(&m_04, 2);
}

// HYPOTHESIS: a record of four bytes, two 2-byte and two 4-byte values read one by one from a
// stream; class unknown.
class fn_0040bb8f_Rec
{
public:
    void fn_0040bb8f(tStream_Base* stream);
    char m_00;
    char m_01;
    char m_02;
    char m_03;
    short m_04;
    short m_06;
    int m_08;
    int m_0c;
};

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

// HYPOTHESIS: a record of three 4-byte, two 2-byte and six 4-byte values read one by one from a
// stream; class unknown.
class fn_0040bc01_Rec
{
public:
    void fn_0040bc01(tStream_Base* stream);
    int m_00;
    int m_04;
    int m_08;
    short m_0c;
    short m_0e;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
};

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

// HYPOTHESIS: a record of four bytes read one by one from a stream; class unknown.
class fn_0040bc96_Rec
{
public:
    void fn_0040bc96(tStream_Base* stream);
    char m_00;
    char m_01;
    char m_02;
    char m_03;
};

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
