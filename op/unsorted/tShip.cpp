//	tShip.cpp

// MATCH-ONLY: the string writes call the out-of-line copy (0x0042a116), and the reads call
// theirs (0x0042a309, 0x0042a397).
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_READ_STRING
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

#include "unsorted/tShip.h"

// FUNCTION: STARFLEETOP 0x00545737
tShip::tShip()
	: tDatabaseObject( 0 ),
	  field_0x58( 0 ),
	  field_0x5c( 0 ),
	  field_0x60( 3 ),
	  field_0x64( 0 ),
	  field_0x68( 0 ),
	  field_0x7c( 0 ),
	  field_0x80( "NoName" ),
	  field_0x430( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0054595b
void tShip::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );
	output << field_0x48 << field_0x58 << field_0x5c << field_0x60 << field_0x64 << field_0x68
		   << field_0x6c << field_0x80 << field_0x7c << field_0x90 << field_0x100 << field_0x30c
		   << field_0x430;
}

// FUNCTION: STARFLEETOP 0x00545a17
void tShip::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );
	// HYPOTHESIS: the casts; the flag is read as a bool and the words through the signed
	// reader (0x00535998).
	input >> field_0x48 >> (bool&)field_0x58 >> (int32s&)field_0x5c >> (int32s&)field_0x60
		  >> (int32s&)field_0x64 >> (int32s&)field_0x68 >> field_0x6c >> field_0x80
		  >> (int32s&)field_0x7c >> field_0x90 >> field_0x100 >> field_0x30c
		  >> (int32s&)field_0x430;
}

// FUNCTION: STARFLEETOP 0x0054601b
const char* tShip::SQLTableName() const
{
	return "Ship";
}

// FUNCTION: STARFLEETOP 0x00546021
const char* tShip::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, Owner, IsInAuction, Race, ClassType, BPV, EPV, ShipClassName, TurnCreated, Name, DamageSize, Damage, StoresSize, Stores, OfficersSize, Officers, Flags ) ";
}
