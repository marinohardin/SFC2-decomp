// Unit:      unsorted/tDamageState.cpp

#define DATASTORE_OUT_OF_LINE_GET
#include "unsorted/tShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x00450dc1
tDamageState::tDamageState()
{
	for( int i = 0; i < 25; i++ )
	{
		field_0xc[i] = 0;
		field_0x25[i] = 0;
	}
	for( int j = 0; j < 25; j++ )
	{
		field_0x3e[j] = 0;
		field_0x57[j] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00450e04
tDamageState::tDamageState( const tDamageState& source )
{
	fn_00450e41( source );
}

// FUNCTION: STARFLEETOP 0x00450e41
tDamageState& tDamageState::fn_00450e41( const tDamageState& source )
{
	for( int i = 0; i < 25; i++ )
	{
		field_0xc[i] = source.field_0xc[i];
		field_0x25[i] = source.field_0x25[i];
	}
	for( int j = 0; j < 25; j++ )
	{
		field_0x3e[j] = source.field_0x3e[j];
		field_0x57[j] = source.field_0x57[j];
	}
	return *this;
}

// HYPOTHESIS: free __stdcall functions (both pop their argument); the argument's type is not
// known, and neither function has a name or class in the symbol table.
bool __stdcall fn_00450e9c( int param_1 );

// The body of 0x00450e9c, exact when claimed. It is left unclaimed because 0x00450eed still calls
// it by a free function's name, which this member would leave undefined.
bool tDamageState::fn_00450e9c( const tDamageState& other ) const
{
	for( int i = 0; i < 25; i++ )
	{
		if( field_0xc[i] != other.field_0xc[i] || field_0x25[i] != other.field_0x25[i] )
			return false;
	}
	for( int j = 0; j < 25; j++ )
	{
		if( field_0x3e[j] != other.field_0x3e[j] || field_0x57[j] != other.field_0x57[j] )
			return false;
	}
	return true;
}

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

// FUNCTION: STARFLEETOP 0x00450f94
void tDamageState::StreamIn( nDataStore::tInput& input )
{
	for( int i = 0; i < 25; i++ )
	{
		input >> field_0xc[i] >> field_0x25[i];
	}
	for( int j = 0; j < 25; j++ )
	{
		input >> field_0x3e[j] >> field_0x57[j];
	}
}

// HYPOTHESIS: says whether the first pair of arrays is a usable state; the name is not known.
// FUNCTION: STARFLEETOP 0x00450fef
bool tDamageState::vfunction4()
{
	int total = 0;
	for( int i = 0; i < 25; i++ )
	{
		if( (char)field_0xc[i] < (char)field_0x25[i] || (char)field_0xc[i] < 0 || (char)field_0x25[i] < 0
			|| (char)field_0xc[i] > 1000 || (char)field_0x25[i] > 1000 )
		{
			return false;
		}
		total += (char)field_0xc[i] + (char)field_0x25[i];
	}
	return total > 0;
}
