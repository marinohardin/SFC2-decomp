// Unit:      unsorted/fn_0040AA23.cpp
// Functions: 0x0040aa23 to 0x0040aa67, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tZipInfoMgr.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x0040aa0d
void fn_0040aa0d()
{
    atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0040aa39
// FUNCTION: STARFLEETOP 0x0040aa2d
// FUNCTION: STARFLEETOP 0x0040aa23
tZipInfoMgr g_00894a18;

#include "unsorted/tFontFileIOBase.h"

tBasicFile *_NewBasicFileZip( tZipInfoMgr * );

// FUNCTION: STARFLEETOP 0x0040aa43
tBasicFile* tFontFileIOBase::mNewBasicFile(void)
{
    if (g_00894a18.field_10c == 0)
        g_00894a18.mInit("assets/fonts.zip");
    return _NewBasicFileZip(&g_00894a18);
}

extern const char g_0083b3f4[];

// FUNCTION: STARFLEETOP 0x0040aa67
const char* tFontFileIOBase::mGetFontIndexFilename(void)
{
    return g_0083b3f4;
}
