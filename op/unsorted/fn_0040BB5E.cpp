// Unit:      unsorted/fn_0040BB5E.cpp
// Functions: 0x0040bb5e to 0x0040bd1c, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>

#include "dmp3d/common/stream_basicfile.h"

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
