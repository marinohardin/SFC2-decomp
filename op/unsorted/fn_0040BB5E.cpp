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
