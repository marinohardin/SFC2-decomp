// Unit:      unsorted/fn_00451380.cpp
// Functions: 0x00451380 to 0x0045147a, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tStoresState.h"
#include "unsorted/tStoresState__tFighterInfo.h"

namespace nDataStore {
// MATCH-ONLY: operator>>( double& ) is declared inline in Common/DataStore, so the compiler emits its
// out-of-line copy (0x00451380) only for a use it cannot inline; this pointer is that use.
tInput& (tInput::*gEmitInputReadDouble)( double& ) = &tInput::operator>>;

// FUNCTION: STARFLEETOP 0x00451380
tInput& tInput::operator>>( double& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}
}

// FUNCTION: STARFLEETOP 0x0045139e
double tStoresState::tItemRates::fn_0045139e( long index )
{
	return m10[index];
}

// FUNCTION: STARFLEETOP 0x004513a9
double tStoresState::tItemRates::fn_004513a9( long index )
{
	return m30[index];
}

// FUNCTION: STARFLEETOP 0x004513b4
void tStoresState::tItemRates::fn_004513b4( long index, double value )
{
	m10[index] = value;
}

// FUNCTION: STARFLEETOP 0x004513c3
void tStoresState::tItemRates::fn_004513c3( long index, double value )
{
	m30[index] = value;
}

// HYPOTHESIS: a member of tItemRates, whose vector of fighters at +0x48 it searches; parameter
// names and types.
// FUNCTION: STARFLEETOP 0x004513d2
bool tStoresState::tItemRates::fn_004513d2( std::string& name, long* value, long step )
{
	long index = 0;

	if( !name.empty() )
	{
		long count = m48.size();

		for( std::vector<tFighterInfo>::iterator i = m48.begin(); i != m48.end(); ++i, ++index )
		{
			if( i->m0c == name )
			{
				if( step != -1 )
				{
					if( step == 1 && ++index >= count )
						index = 0;
				}
				else if( --index < 0 )
					index = count - 1;
				name = m48[index].m0c;
				*value = m48[index].m1c;
				return true;
			}
		}
	}
	return false;
}

// HYPOTHESIS: a member of tItemRates, as the functions it calls on the same object are.
// FUNCTION: STARFLEETOP 0x0045147a
bool tStoresState::tItemRates::fn_0045147a( const std::string& name, long* value )
{
	std::string found = name;
	bool result = fn_004513d2( found, value, 0 );

	if( result )
		*value *= fn_0045139e( 2 );
	return result;
}
