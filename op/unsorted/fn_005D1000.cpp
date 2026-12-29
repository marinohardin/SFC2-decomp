// Unit:      unsorted/fn_005D1000.cpp
// Functions: 0x005d1101 to 0x005d11f8, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: the copy at 0x00535998
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in nDataStore__tBuffer_00428313.cpp

#include "unsorted/tVerification.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/fn_005d0d65_map.h"

#include <ctype.h>

// HYPOTHESIS: the map's stream-out; its values are written through the unsigned write, which the
// linker folded into 0x00535919.
// FUNCTION: STARFLEETOP 0x005d1101
nDataStore::tOutput& fn_005d1101( nDataStore::tOutput& output, const std::map<std::string, int, fn_0055dd78_less>& map )
{
	typedef std::map<std::string, int, fn_0055dd78_less> tMap;

	int32u size = map.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( tMap::const_iterator it = map.begin(); it != map.end(); ((fn_0052aad3_Iterator*)&it)->fn_0052aad3() )
	{
		output << (*it).first << (int32u)(*it).second;
	}

	return output;
}

// HYPOTHESIS: the map's stream-in; its values are read through the unsigned read, which the linker
// folded into 0x00535998.
// MATCH-ONLY: the casts name the map's clear (0x005d0e80) and operator[] (0x005d0d65) by their
// placeholder classes.
// FUNCTION: STARFLEETOP 0x005d115f
nDataStore::tInput& fn_005d115f( nDataStore::tInput& input, std::map<std::string, int, fn_0055dd78_less>& map )
{
	( (fn_005d0e0c_tree*)&map )->fn_005d0e80();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		std::string key;
		int32u value;

		input >> key >> value;
		( (fn_005d0d65_map*)&map )->fn_005d0d65( key ) = value;
	}

	return input;
}

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw() as in
// unsorted/fn_005C8CAF.cpp: the original's compiler knew that it cannot throw and keeps no unwind
// state for the string the function below returns.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if( !_Built || _Ptr == 0 )
		;
	else if( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// Returns the text in lower case.
// FUNCTION: STARFLEETOP 0x005d11f8
std::string fn_005d11f8( const std::string& text )
{
	std::string result;

	for( std::string::const_iterator it = text.begin(); it != text.end(); ++it )
	{
		result.append( 1, tolower( *it ) );
	}

	return result;
}
