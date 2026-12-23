//	tEngineGroupSystem.cpp: tEngineGroupSystem, the group of the ship's engines.
// Unit:      unsorted/tEngineGroupSystem.cpp
// Functions: 0x0043933f to 0x00439a0b, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEngineGroupSystem.h"

// FUNCTION: STARFLEETOP 0x00439588
int tEngineGroupSystem::vfunction17()
{
    float warp = field_58 ? field_58->vfunction17() : 0;
    warp += field_5c ? field_5c->vfunction17() : 0;
    warp += field_60 ? field_60->vfunction17() : 0;

    int other = (int)warp;
    other += field_64 ? field_64->vfunction17() : 0;
    other += field_68 ? field_68->vfunction17() : 0;

    return (int)(other / 3 + warp * 0.1f);
}
