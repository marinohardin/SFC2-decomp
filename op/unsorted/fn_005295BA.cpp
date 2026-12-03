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

// HYPOTHESIS: frees the two buffers of the object fn_005295da clears (it may be its
// destructor; the class is not known).
// FUNCTION: STARFLEETOP 0x005295ed
void __fastcall fn_005295ed(char* data)
{
    if (*(char**)(data + 4))
        delete *(char**)(data + 4);
    if (*(char**)(data + 0x14))
        delete *(char**)(data + 0x14);
}

// HYPOTHESIS: a free __fastcall function on the same object; 0x0052960e takes it in ecx.
void __fastcall fn_0052960e(char* data);

// FUNCTION: STARFLEETOP 0x00529741
char __fastcall fn_00529741(char* data)
{
    fn_0052960e(data);
    return data[1];
}

// FUNCTION: STARFLEETOP 0x0052974e
char __fastcall fn_0052974e(char* data)
{
    fn_0052960e(data);
    return data[0x10];
}

// FUNCTION: STARFLEETOP 0x0052975b
char* __fastcall fn_0052975b(char* data)
{
    fn_0052960e(data);
    return *(char**)(data + 0x14);
}
