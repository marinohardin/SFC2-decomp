// Unit:      unsorted/fn_005B8000.cpp
// Functions: 0x005b8060 to 0x005b8bb0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005b76c9_class.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: as in unsorted/fn_005B7000.cpp, the SDK's inline Leave with throw(): the original sets
// no unwind state before the guard's release.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

#include <stdlib.h>
#include "unsorted/tDataFactory.h"

#include "unsorted/fn_0040503b.h"

// FUNCTION: STARFLEETOP 0x005b8060
bool fn_005b76c9_class::fn_005b8060( tDataFactory* data )
{
	tOptex::tGuard guard( &m_18 );

	std::string value;
	char digits[10];
	int found;
	int i;

	tGFSection* section = data->FindSection( "Classes" );

	tGFSection* planets = section->FindSection( "Planets" );
	i = 0;
	do
	{
		_itoa( i, digits, 10 );
		found = planets->GetEntry( digits, &value, NULL );
		if( found )
		{
			if( fn_0040503b( value, "(none)" ) )
			{
				m_88[i] = 0;
			}
			else if( fn_0040503b( value, "Homeworld 1" ) )
			{
				m_88[i] = 1;
			}
			else if( fn_0040503b( value, "Homeworld 2" ) )
			{
				m_88[i] = 2;
			}
			else if( fn_0040503b( value, "Homeworld 3" ) )
			{
				m_88[i] = 4;
			}
			else if( fn_0040503b( value, "Core World 1" ) )
			{
				m_88[i] = 8;
			}
			else if( fn_0040503b( value, "Core World 2" ) )
			{
				m_88[i] = 0x10;
			}
			else if( fn_0040503b( value, "Core World 3" ) )
			{
				m_88[i] = 0x20;
			}
			else if( fn_0040503b( value, "Colony 1" ) )
			{
				m_88[i] = 0x40;
			}
			else if( fn_0040503b( value, "Colony 2" ) )
			{
				m_88[i] = 0x80;
			}
			else if( fn_0040503b( value, "Colony 3" ) )
			{
				m_88[i] = 0x100;
			}
			else if( fn_0040503b( value, "Asteroid Base 1" ) )
			{
				m_88[i] = 0x200;
			}
			else if( fn_0040503b( value, "Asteroid Base 2" ) )
			{
				m_88[i] = 0x400;
			}
			else if( fn_0040503b( value, "Asteroid Base 3" ) )
			{
				m_88[i] = 0x800;
			}
		}
		i++;
	} while( found );

	return true;
}

// FUNCTION: STARFLEETOP 0x005b8351
bool fn_005b76c9_class::fn_005b8351( tDataFactory* data )
{
	tOptex::tGuard guard( &m_18 );

	std::string value;
	char digits[10];
	int found;
	int i;

	tGFSection* section = data->FindSection( "Classes" );

	tGFSection* bases = section->FindSection( "Bases" );
	i = 0;
	do
	{
		_itoa( i, digits, 10 );
		found = bases->GetEntry( digits, &value, NULL );
		if( found )
		{
			if( fn_0040503b( value, "(none)" ) )
			{
				m_98[i] = 0;
			}
			else if( fn_0040503b( value, "Starbase" ) )
			{
				m_98[i] = 1;
			}
			else if( fn_0040503b( value, "Battle Station" ) )
			{
				m_98[i] = 2;
			}
			else if( fn_0040503b( value, "Base Station" ) )
			{
				m_98[i] = 4;
			}
			else if( fn_0040503b( value, "Weapons Platform" ) )
			{
				m_98[i] = 8;
			}
			else if( fn_0040503b( value, "Listening Post" ) )
			{
				m_98[i] = 0x10;
			}
		}
		i++;
	} while( found );

	return true;
}

#include "unsorted/fn_0054af61_owner.h"
#include "unsorted/fn_005b56d5_owner.h"

// Reads the map's size and its hexes from the map file.
// HYPOTHESIS: the cast: 0x005b5a32 is claimed on fn_005b56d5_owner, and this calls it on the
// tDataFactory.
// MATCH-ONLY: the push_back is called by the name of its out-of-line copy, 0x0054af61.
// FUNCTION: STARFLEETOP 0x005b8538
bool fn_005b76c9_class::fn_005b8538( tDataFactory* data )
{
	tOptex::tGuard guard( &m_18 );

	std::string value;
	tGFSection* entry;
	int i;

	tGFSection* section = ( (fn_005b56d5_owner*)data )->fn_005b5a32( "Galaxy" );

	section->GetEntry( "Width", &value, NULL );
	m_40 = atoi( value.c_str() );
	section->GetEntry( "Height", &value, NULL );
	m_44 = atoi( value.c_str() );

	tGFSection* cells = section->FindSection( "Cells" );
	i = 0;
	do
	{
		char digits[12];
		_itoa( i, digits, 10 );
		entry = cells->FindSection( digits );
		if( entry )
		{
			entry->GetEntry( "Economic", &value, NULL );
			int economic = atoi( value.c_str() );
			entry->GetEntry( "Strength", &value, NULL );
			int strength = atoi( value.c_str() );
			entry->GetEntry( "Impedence", &value, NULL );
			double impedence = atof( value.c_str() );
			entry->GetEntry( "Region", &value, NULL );
			int region = atoi( value.c_str() );
			entry->GetEntry( "CartelRegion", &value, NULL );
			int cartelRegion = atoi( value.c_str() );
			entry->GetEntry( "Terrain", &value, NULL );
			int terrain = atoi( value.c_str() );
			entry->GetEntry( "Planet", &value, NULL );
			int planet = atoi( value.c_str() );
			entry->GetEntry( "Base", &value, NULL );
			int base = atoi( value.c_str() );

			tMetaMapHex hex( true );
			hex.fn_0053a56a( economic );
			hex.fn_0053a58e( economic );
			hex.fn_0053a5b2( strength, 0 );
			hex.fn_0053a5b2( strength, 1 );
			hex.fn_0053a602( strength, 0 );
			hex.fn_0053a602( strength, 1 );
			hex.fn_0053a655( impedence );
			hex.fn_0053a67c( impedence );
			hex.fn_0053a4ae( 0, m_58[region] );
			hex.fn_0053a4ae( 1, m_68[cartelRegion] );
			hex.fn_0053a4fe( m_78[terrain] );
			hex.fn_0053a522( m_88[planet] );
			hex.fn_0053a546( m_98[base] );
			int x = i % m_40;
			int y = i / m_40;
			hex.fn_0053a49c( tHexPoint( x, y ) );
			( (fn_0054af61_owner*)&m_30 )->fn_0054af61( (int)&hex );
		}
		i++;
	} while( entry );

	return true;
}

// FUNCTION: STARFLEETOP 0x005b89d8
void fn_005b76c9_class::fn_005b89d8( nDatabase::tID id, int32 x, int32 y )
{
	tOptex::tGuard guard( &m_18 );

	fn_005bbd62_value& value = m_ac.fn_005bbd62( id );
	value.m_10.fn_005b6b62( x, y );
}

#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/tServCharacter.h"

// HYPOTHESIS: the casts: this object is the tMapCtlrS that 0x005b8e01 is claimed on (same optex at
// +0x18), and the character is the tServCharacter that 0x0054340c is claimed on.
// FUNCTION: STARFLEETOP 0x005b8a41
void fn_005b76c9_class::fn_005b8a41( fn_005430ad_owner& character, bool param_2 )
{
	tOptex::tGuard guard( &m_18 );

	nDatabase::tID id = character.GetID();
	fn_005bbd62_value& value = m_ac.fn_005bbd62( id );
	value.m_00 = id;
	value.m_24 = 0;
	value.m_28 = 2;

	if( ( (const tServCharacter&)character ).fn_0054340c() )
	{
		if( !( param_2 || character.fn_005434b1().fn_005b69e9( tHexPoint( -1, -1 ) ) ) )
		{
			( (tMapCtlrS*)this )->fn_005b8e01( character );
		}
		else
		{
			tHexPoint point = fn_005b8bb0( character.fn_005434a3() );
			character.fn_00543a20( point );
			character.fn_00543b40( point );
		}
	}

	value.m_10 = character.fn_005434b1();
}

#include "unsorted/fn_0052e000_tree.h"

// Picks a hex for the number: for 16 and 17 the best of five random ones, for the others the last
// that has the number and a value from 1 to 4, then what 0x005b8f68 finds, then the last that has
// the number at all.
// HYPOTHESIS: the map's value is an integer word, as in 0x005b8e01.
// MATCH-ONLY: the iterator's increment is claimed on fn_0052e144_Iterator (0x0052e144).
// HYPOTHESIS: every instruction is the original's; only stack slots differ. The original's frame has
// one more, unused word (at -0x1c), and the random loop's counter, not its best value, takes the
// parameter's slot. The local that explains the word is not known. Tried: a reference to the hex in
// each block, with one counter or one for each loop (both the same as now); the best hex used without
// a local (the best index leaves edi, three bytes longer); a return after each stage (ten longer).
// Also a counter of its own in while( tries-- ), the count of five in a local, a copy of the iterator
// before each increment as the postfix form keeps, and hex set in the random loop too (all the same
// as now); bestValue declared before best (one instruction moves as well).
// FUNCTION: STARFLEETOP 0x005b8bb0
tHexPoint fn_005b76c9_class::fn_005b8bb0( int param_1 )
{
	tOptex::tGuard guard( &m_18 );

	bool found = false;
	int count = m_40 * m_44;
	tHexPoint point( 0, 0 );
	tMetaMapHex* hex;
	int i;

	if( param_1 >= 16 && param_1 <= 17 )
	{
		int best = 0;
		int32 bestValue = 0;
		for( i = 0; i < 5; i++ )
		{
			int index = rand() % count;
			int32 value = m_30[index].fn_0053a39c();
			if( value > bestValue )
			{
				best = index;
				bestValue = value;
			}
		}
		hex = &m_30[best];
		point = hex->fn_00539f9c();
	}
	else
	{
		for( i = 0; i < count; i++ )
		{
			hex = &m_30[i];
			for( std::map< int32, float >::iterator it = hex->fn_0053a2fc().begin(); it != hex->fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
			{
				if( *(const int32*)&it->second == param_1 && hex->fn_0053a33c() >= 1 && hex->fn_0053a33c() <= 4 )
				{
					point = hex->fn_00539f9c();
					found = true;
				}
			}
		}

		if( !found )
		{
			found = ( (tMapCtlrS*)this )->fn_005b8f68( param_1, point );
		}

		if( !found )
		{
			for( i = 0; i < count; i++ )
			{
				hex = &m_30[i];
				for( std::map< int32, float >::iterator it = hex->fn_0053a2fc().begin(); it != hex->fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
				{
					if( *(const int32*)&it->second == param_1 )
					{
						point = hex->fn_00539f9c();
						found = true;
					}
				}
			}
		}

		if( !found )
		{
			return point;
		}
	}

	return point;
}
