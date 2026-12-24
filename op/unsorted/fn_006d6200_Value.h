#pragma once

// HYPOTHESIS: the value the call at 0x006d6200 destroys; its class is not known. The tree of
// 0x006d34a0 keeps its colour byte 8 bytes into the value.
struct fn_006d6200_Value
{
    void fn_006d6200();

    int field_0;
    int field_4;
};
