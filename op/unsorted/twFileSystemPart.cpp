// unsorted/twFileSystemPart.cpp

#define TGFILESYSTEMPART_INLINE_DESTRUCTOR
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x004350a9
twFileSystemPart::twFileSystemPart()
    : tgFileSystemPart()
{
}

// MATCH-ONLY: the original's destructor body is empty; the deleting destructor is exact with it.
// HYPOTHESIS: tgFileSystemPart's destructor is inline and empty, so this one stores only that
// class's vftable; the symbol table gives it this symbol.
// FUNCTION: STARFLEETOP 0x004350be
// FUNCTION: STARFLEETOP 0x004350da
twFileSystemPart::~twFileSystemPart()
{
}
