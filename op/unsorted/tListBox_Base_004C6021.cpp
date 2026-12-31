// Unit:      unsorted/tListBox_Base_004C6021.cpp
// Functions: 0x004c6021 to 0x004c619e, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/KeyName_00854220.h"

// HYPOTHESIS: a second table of the same layout as 0x00854220.
extern KeyName_00854220 g_008543c0[];
// HYPOTHESIS: the two-byte buffer a code without a name is returned in.
extern char g_0092548c[];

// FUNCTION: STARFLEETOP 0x004c6021
int fn_004c6021(int code)
{
    for (int i = 0; *g_008543c0[i].name; i++)
        if (code == g_008543c0[i].code)
            return (int)g_008543c0[i].name;
    g_0092548c[0] = code;
    g_0092548c[1] = 0;
    return (int)g_0092548c;
}

extern "C" int atexit( void ( *func )( void ) );
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global with an empty destructor (the lone
// `ret` at 0x004bd431); the object is not known, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004c6079
void fn_004c6079()
{
    atexit( fn_004bd431 );
}
