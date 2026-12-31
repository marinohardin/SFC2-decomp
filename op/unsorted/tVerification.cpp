// Unit: unsorted/tVerification.cpp
//
// Functions of tVerification (RTTI); the original file is not known.

#include "unsorted/tVerification.h"
#include "Common/DataStore/DataStoreOutput.h"	// MATCH-ONLY: VC6 needs the type fn_005d1101 returns
#include "Common/DataStore/DataStoreInput.h"	// MATCH-ONLY: and the one fn_005d115f returns

template<> void fn_0055dd78_tree::_Init();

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

// The set-up of the tree whose one-node erase is 0x0055dd78: 0x24-byte nodes (a 0x14-byte value).

// FUNCTION: STARFLEETOP 0x0055fd14
template<> void fn_0055dd78_tree::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d0927
void fn_005d0927()
{
	atexit( fn_004bd431 );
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
