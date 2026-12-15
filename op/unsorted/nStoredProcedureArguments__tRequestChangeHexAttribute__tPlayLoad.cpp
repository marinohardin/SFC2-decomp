//	nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.cpp
//
#include "unsorted/nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h"

// FUNCTION: STARFLEETOP 0x0054ecce
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad::tPlayLoad( const tPlayLoad& other )
{
	field_0c = other.field_0c;
	field_10 = other.field_10;
	field_14 = other.field_14;
}

// The original's destructor is 11 bytes: it stores the class's vftable and jumps to
// nDataStore::tStreamable's destructor. The three members at +0xc are plain dwords, so
// the body has nothing of its own to destroy.
// FUNCTION: STARFLEETOP 0x0054ec04
// FUNCTION: STARFLEETOP 0x0054ed70
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad::~tPlayLoad()
{
}
