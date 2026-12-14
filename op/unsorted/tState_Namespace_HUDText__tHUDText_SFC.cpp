// Unit:      unsorted/tState_Namespace_HUDText__tHUDText_SFC.cpp
// Functions: 0x0050a321 to 0x0050a360, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHUDText_SFC.h"

using namespace tState_Namespace_HUDText;

// FUNCTION: STARFLEETOP 0x0050a321
tHUDText_SFC::tHUDText_SFC()
{
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_2c = 0;
    field_28 = 0;
}

// FUNCTION: STARFLEETOP 0x0050b3c8
void tHUDText_SFC::vfunction2()
{
    while (field_4 != 0)
    {
        fn_0050b4d9();
    }
}
