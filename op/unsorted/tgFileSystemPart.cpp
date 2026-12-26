// Unit:      unsorted/tgFileSystemPart.cpp
// Functions: 0x004350da to 0x004350da, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define TGFILESYSTEMPART_INLINE_DESTRUCTOR
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"

// HYPOTHESIS: tgFileSystemPart's destructor is inline and empty, so this one stores only that
// class's vftable; the symbol table gives it this symbol.
// FUNCTION: STARFLEETOP 0x004350da
twFileSystemPart::~twFileSystemPart()
{
}
