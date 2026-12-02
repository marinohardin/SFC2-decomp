// HYPOTHESIS: 0x005289e7 initialises the part of the object at +0x1a4; its class is unknown.
void __fastcall fn_005289e7(void* p);

// HYPOTHESIS: this is the constructor of an unnamed class (five dwords, a hundred dwords and a
// member at +0x1a4); with no class to name it is written as a __fastcall function returning
// its object.
// FUNCTION: STARFLEETOP 0x005288a4
void* __fastcall fn_005288a4(void* p)
{
    fn_005289e7((char*)p + 0x1a4);
    long* values = (long*)p;
    int i;
    for (i = 0; i < 5; i++)
        values[i] = 0;
    for (i = 0; i < 100; i++)
        values[5 + i] = 0;
    return p;
}
