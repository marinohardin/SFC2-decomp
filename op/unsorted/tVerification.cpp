// Unit: unsorted/tVerification.cpp
//
// Functions of tVerification (RTTI); the original file is not known.

#include "unsorted/tVerification.h"

template<> void std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::_Init();

// HYPOTHESIS: the original may have left this copy constructor to the compiler; it copies the
// base, the map and the CRC table member by member.
// FUNCTION: STARFLEETOP 0x0055fae0
tVerification::tVerification( const tVerification& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_20( other.field_20 )
{
}

// MATCH-ONLY: the class's own destructor (0x005d098d); its body is empty, the map at +0x0c and
// the tCRC32 at +0x20 are destroyed implicitly, and it compiles to the original's 74 bytes.
// FUNCTION: STARFLEETOP 0x0055fb62
// FUNCTION: STARFLEETOP 0x005d098d
tVerification::~tVerification()
{
}

// HYPOTHESIS: the table's std::map<int, int>, which the callers of this address are written
// against; the original allocates 0x24-byte nodes (a 0x14-byte value), so its value type differs.
// FUNCTION: STARFLEETOP 0x0055fd14
template<> void std::_Tree<int, std::pair<const int, int>, std::map<int, int>::_Kfn, std::less<int>, std::allocator<int> >::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// FUNCTION: STARFLEETOP 0x005d0933
tVerification::tVerification()
{
}

// FUNCTION: STARFLEETOP 0x005d09d7
void tVerification::StreamOut( nDataStore::tOutput& output ) const
{
	fn_005d1101( output, field_0c );
}

// FUNCTION: STARFLEETOP 0x005d09e9
void tVerification::StreamIn( nDataStore::tInput& input )
{
	fn_005d115f( input, field_0c );
}
