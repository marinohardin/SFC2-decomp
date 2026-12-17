//	nStoredProcedureArguments__tRequestChangeHexAttribute.cpp
//
#include "unsorted/nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0054eb26
nStoredProcedureArguments::tRequestChangeHexAttribute::tRequestChangeHexAttribute()
{
}

// FUNCTION: STARFLEETOP 0x0054eb87
nStoredProcedureArguments::tRequestChangeHexAttribute::tRequestChangeHexAttribute( long a, long b, const tPlayLoad& playLoad, const tHexPoint& hex )
: field_0c( a )
, field_10( b )
, field_14( playLoad )
, field_2c( hex )
{
}

// FUNCTION: STARFLEETOP 0x0054eb6b
// FUNCTION: STARFLEETOP 0x0054ec20
nStoredProcedureArguments::tRequestChangeHexAttribute::~tRequestChangeHexAttribute()
{
}

// FUNCTION: STARFLEETOP 0x0054ec6a
void nStoredProcedureArguments::tRequestChangeHexAttribute::StreamOut( nDataStore::tOutput& output ) const
{
	output << (int32u)field_0c << (int32u)field_10 << field_14 << field_2c;
}

// FUNCTION: STARFLEETOP 0x0054ec9b
void nStoredProcedureArguments::tRequestChangeHexAttribute::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_10 >> field_14 >> field_2c;
}
