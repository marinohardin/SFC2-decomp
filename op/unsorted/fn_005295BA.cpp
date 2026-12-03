// Unit:      unsorted/fn_005295BA.cpp
// Functions: 0x005295ba to 0x0052975b, 8 in op/UNITS.tsv

// HYPOTHESIS: a free __fastcall function that clears the object in ecx and returns it
// (it may be a constructor; the class is not known).
// FUNCTION: STARFLEETOP 0x005295da
char* __fastcall fn_005295da(char* data)
{
    data[0] = 0;
    *(long*)(data + 4) = 0;
    data[0x10] = 0;
    *(long*)(data + 0x14) = 0;
    data[0x18] = 0;
    return data;
}
