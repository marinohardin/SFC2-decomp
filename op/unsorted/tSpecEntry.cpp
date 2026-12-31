// Unit:      unsorted/tSpecEntry.cpp
// Functions: 0x0058ff4d to 0x0059037f, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the stream functions call the out-of-line copies of tBuffer::Write (0x0042a0fc),
// tInput::Read (0x0042a377) and the two string operators (0x0042a116, 0x0042a397).
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_READ
#define DATASTORE_OUT_OF_LINE_READ_STRING
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tSpecEntry.h"

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0058ff41 _$E26
fn_004bd431_Object g_0058ff41_object;

// FUNCTION: STARFLEETOP 0x0058ff4d
tSpecEntry::tSpecEntry()
	: field_0xc( 23 ), field_0x30( 7 ), field_0x34( 0 ), field_0x38( 0 ), field_0x3c( 1 ),
	  field_0x40( 11 ), field_0x44( 0 ), field_0x48( 999 ), field_0x4c( 3 ), field_0x50( 4 ),
	  field_0x54( 0.0f ), field_0x58( 0 ), field_0x5c( 0 ), field_0x60( 0 ), field_0x64( 0 ),
	  field_0x68( 0 ), field_0x6c( 0 ), field_0x70( 0 ), field_0x74( 0 ), field_0x78( 0 ),
	  field_0x7c( 0 ), field_0x80( 0 ), field_0x84( 0 )
{
}

// HYPOTHESIS: the destructor differs in one call: the original destroys the member at +0x88 with
// tStreamable's destructor, this one with tDamageState's.
// FUNCTION: STARFLEETOP 0x00590028
// FUNCTION: STARFLEETOP 0x00590044
tSpecEntry::~tSpecEntry()
{
}

// MATCH-ONLY: defined here because StreamOut inlines the signed write but calls the unsigned one
// (0x00535919); DATASTORE_INLINE_NUMBER_WRITE in DataStoreOutput.h makes both inline.
inline nDataStore::tOutput& nDataStore::tOutput::operator<<( int32s value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

// HYPOTHESIS: the casts here and in StreamIn; the original inlines the operators of the words
// before +0x48 and calls the unsigned writer (0x00535919) and the signed reader (0x00535998) for
// the later ones.
// FUNCTION: STARFLEETOP 0x005900b0
void tSpecEntry::StreamOut( nDataStore::tOutput& output ) const
{
	output << (int32s)field_0xc << field_0x10 << field_0x20 << (int32s)field_0x30 << field_0x34
		   << (int32s)field_0x38 << field_0x3c << field_0x40 << field_0x44
		   << (int32u)field_0x48 << (int32u)field_0x4c << (int32u)field_0x50 << field_0x54
		   << (int32u)field_0x58 << (int32u)field_0x5c << (int32u)field_0x60
		   << (int32u)field_0x64 << (int32u)field_0x68 << (int32u)field_0x6c
		   << (int32u)field_0x70 << (int32u)field_0x74 << (int32u)field_0x78
		   << (int32u)field_0x7c << (int32u)field_0x80 << (int32u)field_0x84
		   << field_0x88 << field_0xf8;
}

// FUNCTION: STARFLEETOP 0x0059022d
void tSpecEntry::StreamIn( nDataStore::tInput& input )
{
	input >> (int32u&)field_0xc >> field_0x10 >> field_0x20 >> (int32u&)field_0x30
		  >> (int32u&)field_0x34 >> (int32u&)field_0x38 >> (int32u&)field_0x3c
		  >> (int32u&)field_0x40 >> (int32u&)field_0x44 >> field_0x48 >> field_0x4c
		  >> field_0x50 >> field_0x54 >> field_0x58 >> field_0x5c >> field_0x60 >> field_0x64
		  >> field_0x68 >> field_0x6c >> field_0x70 >> field_0x74 >> field_0x78 >> field_0x7c
		  >> field_0x80 >> field_0x84 >> field_0x88 >> field_0xf8;
}

// FUNCTION: STARFLEETOP 0x0059037f
tSpecEntry::tSpecEntry( const void* param_1 )
{
	fn_00590400( param_1 );
}
