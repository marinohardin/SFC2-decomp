//	tShip.cpp

// MATCH-ONLY: the string writes call the out-of-line copy (0x0042a116), and the reads call
// theirs (0x0042a309, 0x0042a397).
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_READ_STRING
// MATCH-ONLY: the buffer's vector is destroyed through the folded 0x00571a7a.
#include "unsorted/fn_005d6617_bytes.h"
#define DATASTORE_BUFFER_VECTOR fn_005d6617_bytes
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

#include "unsorted/fn_00402fe2_sstream.h"

#include "unsorted/tShip.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/tBattles.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00573a8a_Object.h"
#include "unsorted/fn_0053f5ad_owner.h"

// The SDK's inline destructors of the buffer and its writer, expanded into the SQL functions
// below as in the original.
inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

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

// HYPOTHESIS: the classes c_00546027 and c_00546296 are tShip; the setters are claimed on them.
// FUNCTION: STARFLEETOP 0x00545806
tShip::tShip( tSpecEntry* spec, int32s turnCreated, const std::string& name )
	: tDatabaseObject( 0 ),
	  field_0x430( 0 )
{
	field_0x7c = turnCreated;
	field_0x58 = false;

	( (c_00546027*)this )->fn_00546325( (int)spec->fn_005915fe() );
	( (c_00546027*)this )->fn_00546480( (int)spec->fn_0054a889() );
	// The getter and the setters below are claimed on other classes, whose bodies are the same.
	fn_005d58e4( ( (tCurrentTime*)spec )->fn_0055f269() );
	( (vfunction33_result*)this )->fn_00410227( spec->fn_0054deec() );
	( (vfunction33_result*)this )->fn_00410239( spec->fn_0055657f() );
	( (c_00546296*)this )->fn_00546799( spec->fn_0055d2b3() );
	( (tBattles*)this )->fn_00548192( spec->fn_00559cb4() );
	( (c_00546296*)this )->fn_005467b0( name );

	switch ( fn_00546292() )
	{
	case 13:
	case 14:
	case 15:
	case 16:
		( (c_00546027*)this )->fn_005467ca( ( (c_00546027*)this )->fn_005462d7() | 1 );
		break;
	case 18:
		( (c_00546027*)this )->fn_005467ca( ( (c_00546027*)this )->fn_005462d7() | 2 );
		break;
	}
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
	// HYPOTHESIS: the casts; the two words are read through the signed reader (0x00535998).
	input >> field_0x48 >> field_0x58 >> (int32s&)field_0x5c >> (int32s&)field_0x60
		  >> field_0x64 >> field_0x68 >> field_0x6c >> field_0x80
		  >> field_0x7c >> field_0x90 >> field_0x100 >> field_0x30c
		  >> field_0x430;
}

// FUNCTION: STARFLEETOP 0x00545ad1
void tShip::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillInsertStream( SQL );

	// HYPOTHESIS: the casts; the race and the class type are written as ints, enumerations say.
	*SQL << field_0x48.GetObjectID() << ", " << field_0x58 << ", " << (int)field_0x5c << ", "
		 << (int)field_0x60 << ", " << field_0x64 << ", " << field_0x68 << ", '"
		 << fn_006fc200( field_0x6c ) << "', " << field_0x7c << ", '"
		 << fn_006fc200( field_0x80 ) << "', ";

	output << field_0x90;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	buffer.Clear();

	output << field_0x100;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	( (fn_0053f5ad_owner*)( (char*)&buffer + 0x08 ) )->fn_0053f461();	// buffer.Clear(), expanded (0x0053f461)

	output << field_0x30c;
	fn_00573882()->fn_00573978( SQL, &buffer, 0 );
	( (fn_0053f5ad_owner*)( (char*)&buffer + 0x08 ) )->fn_0053f461();	// buffer.Clear(), expanded (0x0053f461)

	*SQL << field_0x430 << ") ";
}

// FUNCTION: STARFLEETOP 0x00545d13
void tShip::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
	nDataStore::tBuffer buffer;
	nDataStore::tOutput output( &buffer );

	tDatabaseObject::SQLFillUpdateStream( SQL, lastOne );

	*SQL << "Owner=" << field_0x48.GetObjectID() << ", IsInAuction=" << field_0x58
		 << ", Race=" << (int)field_0x5c << ", ClassType=" << (int)field_0x60
		 << ", BPV=" << field_0x64 << ", EPV=" << field_0x68
		 << ", ShipClassName='" << fn_006fc200( field_0x6c ) << "', TurnCreated=" << field_0x7c
		 << ", Name='" << fn_006fc200( field_0x80 ) << "', ";

	output << field_0x90;
	fn_00573882()->fn_00573a8a( SQL, "DamageSize", "Damage", buffer, 0 );
	buffer.Clear();

	output << field_0x100;
	fn_00573882()->fn_00573a8a( SQL, "StoresSize", "Stores", buffer, 0 );
	( (fn_0053f5ad_owner*)( (char*)&buffer + 0x08 ) )->fn_0053f461();	// buffer.Clear(), expanded (0x0053f461)

	output << field_0x30c;
	fn_00573882()->fn_00573a8a( SQL, "OfficersSize", "Officers", buffer, 0 );
	( (fn_0053f5ad_owner*)( (char*)&buffer + 0x08 ) )->fn_0053f461();	// buffer.Clear(), expanded (0x0053f461)

	*SQL << "Flags=" << field_0x430;
}

// MATCH-ONLY: tBuffer::Clear (0x0053efc7) has no body here; VC6 would expand the calls the original
// makes out of line. The calls the original expanded are written so above.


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
