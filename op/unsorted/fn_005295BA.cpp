// Unit:      unsorted/fn_005295BA.cpp
// Functions: 0x005295ba to 0x0052975b, 8 in op/UNITS.tsv

extern "C" int atexit(void (*func)(void));

char* __fastcall fn_005295da(char* data);
extern char g_0096ecf8[];

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x005295a4
void fn_005295a4()
{
    atexit(fn_004bd431);
}

// HYPOTHESIS: the dynamic initializer of the global at 0x0096ecf8, written as a function.
// FUNCTION: STARFLEETOP 0x005295ba
void fn_005295ba()
{
    fn_005295da(g_0096ecf8);
}

// HYPOTHESIS: the atexit registration of the global at 0x0096ecf8.
void fn_005295d0();

// FUNCTION: STARFLEETOP 0x005295c4
void fn_005295c4()
{
    atexit(fn_005295d0);
}

void __fastcall fn_005295ed(char* data);

// HYPOTHESIS: the atexit destructor of the global at 0x0096ecf8, written as a function.
// FUNCTION: STARFLEETOP 0x005295d0
void fn_005295d0()
{
    fn_005295ed(g_0096ecf8);
}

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

#include "unsorted/tApplication.h"    // g_p008cc580

// HYPOTHESIS: the name of the settings section the object is read from, "DebugScripts".
extern const char* g_p008595f0;

// HYPOTHESIS: the class of the object, by the stores in 0x0052960e; its name is not known. The
// comments give the setting each member is read from.
class fn_0052960e_Object
{
public:
    // Reads the settings, once.
    void fn_0052960e();

    bool field_0;       // set once the settings are read
    char field_1;       // AutoRunScript
    char* field_4;      // ScriptName
    int field_8;        // Race
    int field_c;        // SaveGame
    bool field_10;      // MultiPlayer
    char* field_14;     // MultiGameName
    bool field_18;      // MultiAIControlOn
};

// FUNCTION: STARFLEETOP 0x0052960e
void fn_0052960e_Object::fn_0052960e()
{
    if (field_0)
        return;
    field_0 = true;
    field_1 = g_p008cc580->vfunction5(g_p008595f0, "AutoRunScript", 0);
    if (field_1)
    {
        int length = g_p008cc580->vfunction9(g_p008595f0, "ScriptName", 0, 0, 0);
        field_4 = new char[length + 1];
        g_p008cc580->vfunction9(g_p008595f0, "ScriptName", 0, field_4, length);
        field_8 = g_p008cc580->vfunction5(g_p008595f0, "Race", 0);
        field_c = g_p008cc580->vfunction5(g_p008595f0, "SaveGame", -1);
        if (g_p008cc580->vfunction5(g_p008595f0, "MultiPlayer", 0))
            field_10 = true;
        else
            field_10 = false;
        length = g_p008cc580->vfunction9(g_p008595f0, "MultiGameName", 0, 0, 0);
        field_14 = new char[length + 1];
        g_p008cc580->vfunction9(g_p008595f0, "MultiGameName", 0, field_14, length);
        if (g_p008cc580->vfunction5(g_p008595f0, "MultiAIControlOn", 0))
            field_18 = true;
        else
            field_18 = false;
    }
}

// MATCH-ONLY: the three functions below are claimed as free functions on the object's bytes; this
// makes their call the member's.
inline void fn_0052960e(char* data)
{
    ((fn_0052960e_Object*)data)->fn_0052960e();
}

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
