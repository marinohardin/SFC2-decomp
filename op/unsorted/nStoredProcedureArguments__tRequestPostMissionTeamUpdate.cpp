// Unit:      unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.cpp
// Functions: 0x0055e63c to 0x0055e811, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tInput::Get is called out of line (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

// MATCH-ONLY: +0x18 and +0x28 are one std::pair member here; the header says why it is a switch.
#define TEAM_UPDATE_REQUEST_PAIR_MEMBER

#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0040a6c3_owner.h"

// HYPOTHESIS: 0x0053e8db is declared on the input stream, as tSupplyDockInfo declares it.
nDataStore::tInput& fn_0053e8db( nDataStore::tInput& input, void* value );

namespace nDataStore
{
// HYPOTHESIS: the symbol table's name for 0x0053e950.
tInput& operator>>( tInput& input, std::vector<tShip>& value );
}

void __fastcall fn_005c7fc6( char* param_1, int, float param_2 );

// MATCH-ONLY: the vector's copy constructor is the library's, written out in the unit that holds
// its copy (0x00427bb2); declared here so that it is called, not inlined.
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X );

// FUNCTION: STARFLEETOP 0x0055e63c
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::tRequestPostMissionTeamUpdate( const nDatabase::tID& param_1, bool param_2, const std::vector<tShip>& param_3, const tCompressedPosition& param_4, int32 param_5 )
	: field_18p( param_1, param_2 ), field_2c( param_3 ), field_3c( param_4 ), field_50( param_5 )
{
}

// MATCH-ONLY: the bodies below name the two halves of the pair as the header's other form does.
#define field_18 field_18p.first
#define field_28 field_18p.second

// FUNCTION: STARFLEETOP 0x0055e6ef
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::tRequestPostMissionTeamUpdate()
	: field_3c( -1, -1 )
{
}

// FUNCTION: STARFLEETOP 0x0055e6d3
// FUNCTION: STARFLEETOP 0x0055e750
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::~tRequestPostMissionTeamUpdate()
{
}

// HYPOTHESIS: the three words are written by operator<<( long ), which the linker folded into the
// write at 0x00535919.
// FUNCTION: STARFLEETOP 0x0055e7a6
void nStoredProcedureArguments::tRequestPostMissionTeamUpdate::StreamOut( nDataStore::tOutput& output ) const
{
	nDataStore::tOutput& out = output << field_18;
	out << field_28;
	( (nDataStore::tOutput&)fn_0053e8db( (nDataStore::tInput&)out, (void*)&field_2c ) )
		<< reinterpret_cast<const tHexPoint&>( field_3c ).fn_0055f269()
		<< reinterpret_cast<const tHexPoint&>( field_3c ).fn_005e8f21() << field_50;
}

// MATCH-ONLY: the two words are read through the float read and handed on as their bits.
// FUNCTION: STARFLEETOP 0x0055e811
void nStoredProcedureArguments::tRequestPostMissionTeamUpdate::StreamIn( nDataStore::tInput& input )
{
	long x;
	long y;
	nDataStore::operator>>( input >> field_18 >> field_28, field_2c ) >> reinterpret_cast<float&>( x ) >> reinterpret_cast<float&>( y );

	union
	{
		void (__fastcall* function)( char*, int, float );
		void (tCompressedPosition::*member)( long );
	} setX;
	setX.function = fn_005c7fc6;
	( field_3c.*setX.member )( x );
	reinterpret_cast<fn_0040a6c3_owner*>( &field_3c )->fn_0040a6c3( y );
}
