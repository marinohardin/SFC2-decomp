//	nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.cpp
//
#include "unsorted/nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h"

// The symbol table files this address as tPlayLoad's copy constructor, but the source is
// this (the request) at +0x14 and the copy goes to the hidden return pointer.
// FUNCTION: STARFLEETOP 0x0054ecce
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad nStoredProcedureArguments::tRequestChangeHexAttribute::fn_0054ecce() const
{
	return field_14;
}

// The original's destructor is 11 bytes: it stores the class's vftable and jumps to
// nDataStore::tStreamable's destructor. The three members at +0xc are plain dwords, so
// the body has nothing of its own to destroy.
// FUNCTION: STARFLEETOP 0x0054ec04
// FUNCTION: STARFLEETOP 0x0054ed70
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad::~tPlayLoad()
{
}
