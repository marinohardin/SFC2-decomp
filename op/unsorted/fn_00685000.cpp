// Unit:      unsorted/fn_00685000.cpp
// Functions: 0x00685090 to 0x00685ac0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tSpriteCntl_stream 1
#include "unsorted/tSpriteCntl.h"
#include "Tiger/tStream.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_00685a90_owner.h"
#include "unsorted/fn_00685ac0_owner.h"
#include "unsorted/tVisObject.h"

long fn_004d406d( const char* name );

// HYPOTHESIS: the elements' type; writes a vector, its length first, and returns the stream.
// FUNCTION: STARFLEETOP 0x00685090
tStream& fn_00685090( tStream& s, const std::vector<void*>& v )
{
	unsigned long n = v.size();
	s << n;
	for ( unsigned long i = 0; i < n; i++ )
		s << (unsigned long)v[ i ];
	return s;
}

class tCoopThread;

// HYPOTHESIS: the reader beside tStream::operator<<( unsigned long ), inline as that one is; the exe
// has no copy of it.
inline tStream& operator>>( tStream& s, unsigned long& v )
{
	s.fn_slot2( &v, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = ( (unsigned short*)&v )[1];
		unsigned short lo = ( (unsigned short*)&v )[0];
		( (unsigned short*)&v )[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		( (unsigned short*)&v )[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return s;
}

// HYPOTHESIS: the elements' type; reads a vector, its length first, and returns the stream.
// MATCH-ONLY: the casts name the folded _Construct (0x006727e0), size (0x00677940) and insert
// (0x0071b780) by their one symbol each.
// FUNCTION: STARFLEETOP 0x00685140
tStream& fn_00685140( tStream& s, std::vector<void*>& v )
{
	unsigned long n;
	unsigned long value;
	s >> n;
	v.clear();
	( (std::vector<tCoopThread*>&)v ).reserve( n );
	for ( unsigned long i = 0; i < n; i++ )
	{
		s >> value;
		( (std::vector<unsigned long>&)v ).push_back( value );
	}
	return s;
}

// FUNCTION: STARFLEETOP 0x006852a0
class tStream& tSpriteCntl::fn_006852a0( class tStream& s )
{
	fn_00685140( fn_00685140( fn_00685140( s, field_08 ), field_18 ), field_28 );
	return s;
}

// FUNCTION: STARFLEETOP 0x006852e0
class tStream& tSpriteCntl::fn_006852e0( class tStream& s )
{
	fn_00685090( fn_00685090( fn_00685090( s, field_08 ), field_18 ), field_28 );
	return s;
}

// Finds the child of the name given by the id the name is turned into.
// FUNCTION: STARFLEETOP 0x00685a90
tVisObject* fn_00685a90_owner::fn_00685a90( const tString& arg1 )
{
	return ( (fn_00685ac0_owner*)this )->fn_00685ac0( fn_004d406d( ( (tString&)arg1 ).mCharStr( 0 ) ) );
}

// HYPOTHESIS: the object is a tObjBase; searches it and then its children for the id at +0x48.
// FUNCTION: STARFLEETOP 0x00685ac0
tVisObject* fn_00685ac0_owner::fn_00685ac0( long id )
{
	tVisObject* found = 0;
	if ( ( (tVisObject*)this )->field_48 == id )
		found = (tVisObject*)this;
	for ( tVisObject* child = ( (tVisObject*)this )->field_24; child && !found; child = (tVisObject*)child->field_04 )
		found = ( (fn_00685ac0_owner*)child )->fn_00685ac0( id );
	return found;
}
