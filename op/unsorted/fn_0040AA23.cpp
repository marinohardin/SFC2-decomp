// Unit:      unsorted/fn_0040AA23.cpp
// Functions: 0x0040aa23 to 0x0040aa67, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tZipInfoMgr.h"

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
