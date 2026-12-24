// Unit:      unsorted/tServCharacter__tShipCache.cpp
// Functions: 0x005417ff to 0x00541990, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the original calls the out-of-line string and int32u stream functions here.
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_READ_STRING
#define DATASTORE_OUT_OF_LINE_READ_INT32U

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tShip.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/c_00546027.h"

// FUNCTION: STARFLEETOP 0x005417ff
tServCharacter::tShipCache::tShipCache()
	: nDataStore::tStreamable( 0 )
{
}

// HYPOTHESIS: the argument is a tShip (0x434 bytes, and the getters called are its); the header
// keeps the placeholder other units name. Three of the getters are claimed on other classes, whose
// identical copies share the addresses.
// FUNCTION: STARFLEETOP 0x0054185f
tServCharacter::tShipCache::tShipCache( const fn_0054185f_ship& ship )
	: nDataStore::tStreamable( 0 ),
	field_0c( ((const tShip&)ship).GetID() ),
	field_1c( ((const tShip&)ship).fn_00410223() ),
	field_20( ((const tShip&)ship).fn_00546292() ),
	field_24( ((const tShip&)ship).fn_00546296() ),
	field_34( (const std::string&)((tAIHelmOfficer&)ship).fn_005462d0() ),
	field_44( ((c_00546027&)ship).fn_005462d7() ),
	field_48( 1.0 - ((c_00546027&)ship).fn_005462de()->fn_00451045( 0, 0 ) )
{
}

// HYPOTHESIS: field_48 holds a float (it is loaded through the x87 stack here) and the other three
// numbers are integers, whose int32s write the linker folded into the float one at 0x00535919.
// MATCH-ONLY: the casts pick those overloads; the reads all name the 4-byte read at 0x00535998.
// FUNCTION: STARFLEETOP 0x0054193c
void tServCharacter::tShipCache::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << (int32s)field_1c << (int32s)field_20 << field_24
		<< *(const float*)&field_48 << field_34 << (int32s)field_44;
}

// FUNCTION: STARFLEETOP 0x00541990
void tServCharacter::tShipCache::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> *(int32u*)&field_1c >> *(int32u*)&field_20 >> field_24
		>> *(int32u*)&field_48 >> field_34 >> *(int32u*)&field_44;
}
