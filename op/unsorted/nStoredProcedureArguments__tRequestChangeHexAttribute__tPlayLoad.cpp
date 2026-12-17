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

// FUNCTION: STARFLEETOP 0x0054ed07
tHexPoint nStoredProcedureArguments::tRequestChangeHexAttribute::fn_0054ed07() const
{
	return field_2c;
}

// HYPOTHESIS: the constructor takes no argument and starts the stream version at 0; the
// last member's initial value -2 is read from the bytes.
// FUNCTION: STARFLEETOP 0x0054ed22
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad::tPlayLoad()
: nDataStore::tStreamable( 0 )
, field_0c( 0 )
, field_10( 0 )
, field_14( -2 )
{
}

// HYPOTHESIS: the three arguments initialise the three members in order.
// FUNCTION: STARFLEETOP 0x0054ed45
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad::tPlayLoad( long a, long b, long c )
: nDataStore::tStreamable( 0 )
, field_0c( a )
, field_10( b )
, field_14( c )
{
}

// The original's destructor is 11 bytes: it stores the class's vftable and jumps to
// nDataStore::tStreamable's destructor. The three members at +0xc are plain dwords, so
// the body has nothing of its own to destroy.
// FUNCTION: STARFLEETOP 0x0054ec04
// FUNCTION: STARFLEETOP 0x0054ed70
nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad::~tPlayLoad()
{
}
