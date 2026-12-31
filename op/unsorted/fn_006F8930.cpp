// Unit:      unsorted/fn_006F8930.cpp
// Functions: 0x006f8930 to 0x006f8ae0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_BUFFER_READ_LINE	// MATCH-ONLY: StreamIn's inlined read throws with the original's line
#include <xutility>

// MATCH-ONLY: the specialization of std::copy defined below, declared before the headers that
// use it.
namespace std
{
template<> inline unsigned char* copy( const unsigned char* first, const unsigned char* last, unsigned char* dest );
}

#include "Common/DateAndTime.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

inline nDataStore::tInput& nDataStore::tInput::operator>>( int32s& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}

// FUNCTION: STARFLEETOP 0x006f8930
void tDateAndTime::StreamIn( nDataStore::tInput& input )
{
	input >> fTime;
}

// The library's copy of bytes.
// MATCH-ONLY: written as a specialization so its body sits in this unit. Its symbol is the one
// the units that declare a plain overload call.
namespace std
{
// FUNCTION: STARFLEETOP 0x006f89c0
template<> inline unsigned char* copy( const unsigned char* first, const unsigned char* last, unsigned char* dest )
{
	for( ; first != last; ++dest, ++first )
	{
		*dest = *first;
	}

	return dest;
}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization of std::copy above.
void fn_emit_006f89c0( const unsigned char* first, const unsigned char* last, unsigned char* dest )
{
	unsigned char* (*copyBytes)( const unsigned char*, const unsigned char*, unsigned char* ) = &std::copy;
	copyBytes( first, last, dest );
}

// The library's _Construct for bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as the
// library's template is.
namespace std
{
// FUNCTION: STARFLEETOP 0x006f89e0
template<> inline void _Construct( unsigned char* _P, const unsigned char& _V )
{
	new( (void*)_P ) unsigned char( _V );
}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_006f89e0_use( unsigned char* p, const unsigned char& value )
{
	void (*construct)( unsigned char*, const unsigned char& ) = &std::_Construct;
	construct( p, value );
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006f8a50
void fn_006f8a50()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006f8a60
void fn_006f8a60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006f8a70
void fn_006f8a70()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f87d; its name is not known.
// FUNCTION: STARFLEETOP 0x006f8ab0
// FUNCTION: STARFLEETOP 0x006f8aa0
// FUNCTION: STARFLEETOP 0x006f8a90
fn_0074d41f_Object g_00c7f87d;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f87c; its name is not known.
// FUNCTION: STARFLEETOP 0x006f8af0
// FUNCTION: STARFLEETOP 0x006f8ae0
// FUNCTION: STARFLEETOP 0x006f8ad0
fn_0074d8ad_Object g_00c7f87c;
