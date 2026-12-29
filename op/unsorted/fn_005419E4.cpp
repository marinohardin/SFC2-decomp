// Unit:      unsorted/fn_005419E4.cpp
// Functions: 0x005419e4 to 0x00541a72, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "Common/Settings.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00544725_elem.h"

#include <time.h>

// Defined in unsorted/fn_0053D691.cpp, unsorted/fn_0042C000.cpp and unsorted/fn_00544000.cpp.
template<> std::vector< nDatabase::tID >::~vector();
template<> inline void tSingleAccessWrapper< std::vector< fn_00544725_elem > >::SetPointer( std::vector< fn_00544725_elem >* copy ) { Delete(); fpPointer = copy; }	// MATCH-ONLY: still expanded below
extern template class tSingleAccessWrapper< std::vector< fn_00544725_elem > >;
extern template class tSingleAccessWrapper< std::vector< int > >;

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

#include "unsorted/fn_005419ed_owner.h"
#include "unsorted/fn_0053434b_object.h"

// HYPOTHESIS: the low bit of what 0x0053434b reads from the element.
// FUNCTION: STARFLEETOP 0x005419e4
bool fn_005419e4_entry::fn_005419e4() const
{
	return ( ( (const fn_0053434b_object*)this )->fn_0053434b() & 1 ) != 0;
}
// FUNCTION: STARFLEETOP 0x005419ed
nDatabase::tID fn_005419ed_owner::fn_005419ed() const
{
	return m_0c;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_00541a1a_owner.h"








// FUNCTION: STARFLEETOP 0x00541a1a
float fn_00541a1a_owner::fn_00541a1a() const
{
	return field_48 * 100.0f;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the list that every character with flag 2 shares; its name is not known.
// FUNCTION: STARFLEETOP 0x00541a2e
std::vector< fn_00544725_elem > g_00c384b8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00541a57 is not defined in a unit yet.
void fn_00541a57();

// FUNCTION: STARFLEETOP 0x00541a4b
void fn_00541a4b()
{
	atexit(fn_00541a57);
}

// HYPOTHESIS: the list that every character with flag 2 shares, whether the starting prestige has
// been read, and its value; their names are not known.
extern std::vector< fn_00544725_elem > g_00c384b8;
extern bool g_00c384cc;
extern long g_00c384d0;

// FUNCTION: STARFLEETOP 0x00541a72
tServCharacter::tServCharacter( bool param_1 )
	: field_58( time( NULL ) ),
	field_f0( new std::vector< int > ),
	field_108( 0 ),
	field_10c( (unsigned int)-1 ),
	field_110( 0x17 ),
	field_114( 0x10 ),
	field_118( 0.0f ),
	field_130( 1500 ),
	field_134( 0 ),
	field_140( 0 ),
	field_144( -1 ),
	field_148( 0 )
{
	fObjectVersion = 4;

	( (fn_005430ad_owner*)this )->fn_00543671( param_1 );

	if( fn_005433e8() )
	{
		field_5c.SetPointer( &g_00c384b8 );
		field_138 = 0;
		field_13c = 0;
	}
	else
	{
		if( !g_00c384cc )
		{
			fn_005d481f()->GetValue( "Character/General/StartingPrestige", &g_00c384d0 );
			g_00c384cc = true;
		}

		field_5c.SetPointer( new std::vector< fn_00544725_elem > );
		field_48 = "";
		field_74 = "";
		field_84 = "";
		field_94 = 0;
		field_98 = tHexPoint( -1, -1 );
		field_138 = g_00c384d0;
		field_13c = g_00c384d0;
	}
}
