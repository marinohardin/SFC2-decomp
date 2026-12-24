// Unit:      unsorted/tServerManager.cpp
// Functions: 0x005d41c8 to 0x005d41e4, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerManager.h"

// FUNCTION: STARFLEETOP 0x005d41c8
// FUNCTION: STARFLEETOP 0x005d41e4
tServerManager::~tServerManager()
{
    if (field_14)
    {
        delete field_14;
        field_14 = 0;
    }

    for (void** it = field_04.m_first; it != field_04.m_last; ++it)
        delete (tCallback<tServerInitInfo>*)*it;
    ((std::vector<void*>*)&field_04)->clear();
}
