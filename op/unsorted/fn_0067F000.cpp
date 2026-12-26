// Unit:      unsorted/fn_0067F000.cpp
// Functions: 0x0067f5d0 to 0x0067ff90, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "Tiger/tStream.h"
#include "unsorted/fn_006795f0_write.h"
#include "unsorted/c_00678500_members.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tSeqScene.h"

void fn_00676a00( unsigned short* p );
int fn_00675ec0( const tString& name );

extern c_00c690d0_Object *g_00c690d0;

// HYPOTHESIS: the writer (0x00683120) and the reader (0x00683400) of the map at +0x10 of
// c_00678500, and the reader of the vector at its start (0x00683230), which returns the stream.
tStream& fn_00683120( tStream& s, c_00678500_members::tree& map );
tStream& fn_00683230( tStream& s, c_00678500_members::vector& entries );
tStream& fn_00683400( tStream& s, c_00678500_members::tree& map );

// HYPOTHESIS: the original expands the read of a 4-byte value here; its name is not known.
inline tStream& fn_0067f6e0_read( tStream& s, int& value )
{
	unsigned short* p = (unsigned short*)&value;
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return s;
}

// HYPOTHESIS: the writer of the count, which calls the swap that the other writes expand.
inline tStream& fn_0067f5d0_write( tStream& s, unsigned long count )
{
	unsigned long out = count;
	if ( s.fSwap )
		fn_00676a00( (unsigned short*)&out );
	return s.fn_slot3( &out, 4 );
}

// HYPOTHESIS: the writer of the vector was an inline of its own: the count, then a name and a value
// for each entry; the value is the first word after an entry's name.
inline tStream& fn_0067f5d0_write( tStream& s, c_00678500_members::vector& entries )
{
	fn_0067f5d0_write( s, entries.size() );
	for ( c_00678500_members::entry* it = entries.m_first; it != entries.m_last; ++it )
		fn_006795f0_write( s << it->m_string, *(unsigned long*)it->m_pad );
	return s;
}

// Writes the entries, a word and a string, and the map when the string is not empty.
// FUNCTION: STARFLEETOP 0x0067f5d0
void c_00678500::fn_0067f5d0( tStream& s )
{
	c_00678500_members* m = (c_00678500_members*)this;
	fn_006795f0_write( fn_0067f5d0_write( s, m->field_00 ), m->field_24 ) << m->field_28;
	if ( m->field_28.mStrLen() )
		fn_00683120( s, m->field_10 );
}

// Reads what 0x0067f5d0 writes; the map only when the string's first number is above 8.
// HYPOTHESIS: the string's first four characters hold two numbers, high byte first.
// FUNCTION: STARFLEETOP 0x0067f6e0
void c_00678500::fn_0067f6e0( tStream& s )
{
	c_00678500_members* m = (c_00678500_members*)this;
	fn_0067f6e0_read( fn_00683230( s, m->field_00 ), m->field_24 ) >> m->field_28;
	if ( m->field_28.mStrLen() )
	{
		if ( (unsigned char)m->field_28[ 0 ] * 256 + (unsigned char)m->field_28[ 1 ] > 8
			&& (unsigned char)m->field_28[ 2 ] * 256 + (unsigned char)m->field_28[ 3 ] > 0 )
			fn_00683400( s, m->field_10 );
	}
}

// The sequence scene of a name, or 0.
// FUNCTION: STARFLEETOP 0x0067f7a0
tSeqScene* fn_0067f7a0( const char* name )
{
	int id = fn_00675ec0( tString( name ) );
	if ( id )
	{
		tObjBase* object = g_00c690d0 ? g_00c690d0->fn_00674750( id ) : 0;
		if ( object )
		{
			tSeqScene* scene = dynamic_cast< tSeqScene* >( object );
			if ( scene )
				return scene;
		}
	}
	return 0;
}
