// Unit:      unsorted/tState_Namespace_Credits__tState_Credits.cpp
// Functions: 0x00461946 to 0x00461bd0, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"

namespace tState_Namespace_Credits
{

// HYPOTHESIS: derives from tGameState, as the other states do, with a string at +0x1c after
// 0x10 unrecovered bytes; only the override of the pure virtual is declared beside them. The
// destructor is implicit.
class tState_Credits : public tGameState
{
public:
    tState_Credits();
    virtual char *vfunction13();

    char field_0c[0x10];
    tString field_1c;
};

}
// FUNCTION: STARFLEETOP 0x00461b85
// FUNCTION: STARFLEETOP 0x00461b7b
tState_Namespace_Credits::tState_Credits g_0090d2b0;

// The constructor's definition below makes this unit emit the implicit destructor with the
// vftable.
// FUNCTION: STARFLEETOP 0x00461b9b ??1tState_Credits@tState_Namespace_Credits@@UAE@XZ

namespace tState_Namespace_Credits
{

// FUNCTION: STARFLEETOP 0x00461bd0
tState_Credits::tState_Credits()
{
}

}
