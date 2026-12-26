#pragma once

// HYPOTHESIS: the value the call at 0x006dbd80 destroys; its class is not known.
struct fn_006dbd80_Value
{
    void fn_006dbd80();

    char field_0[0x24]; // the tree's erase (0x006dc870) keeps its colour byte after 0x24 bytes
};
