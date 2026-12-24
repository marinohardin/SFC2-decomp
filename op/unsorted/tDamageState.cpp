// Unit:      unsorted/tDamageState.cpp

#include "unsorted/tShip.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x00450e04
tDamageState::tDamageState( const tDamageState& source )
{
	fn_00450e41( source );
}

// HYPOTHESIS: free __stdcall functions (both pop their argument); the argument's type is not
// known, and neither function has a name or class in the symbol table.
bool __stdcall fn_00450e9c( int param_1 );

// FUNCTION: STARFLEETOP 0x00450eed
int __stdcall fn_00450eed( int param_1 )
{
	return !fn_00450e9c( param_1 );
}

// FUNCTION: STARFLEETOP 0x00450efe
void tDamageState::StreamOut( nDataStore::tOutput& output ) const
{
	for( int i = 0; i < 25; i++ )
	{
		output << field_0xc[i] << field_0x25[i];
	}
	for( int j = 0; j < 25; j++ )
	{
		output << field_0x3e[j] << field_0x57[j];
	}
}
