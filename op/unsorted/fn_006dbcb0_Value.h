#pragma once

// HYPOTHESIS: the value the call at 0x006dbcb0 destroys; its class is not known.
struct fn_006dbcb0_Value
{
    void fn_006dbcb0();

    char field_0[0x20]; // the tree's erase (0x006dd420) keeps its colour byte after 0x20 bytes
};
