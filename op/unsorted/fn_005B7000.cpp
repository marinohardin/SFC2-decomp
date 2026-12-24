// Unit:      unsorted/fn_005B7000.cpp
// Functions: 0x005b74b8 to 0x005b7c89, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/tMetaMapHex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tCampaignInfo.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// HYPOTHESIS: the owner is unknown; a tCampaignInfo behind a single-access wrapper at +0x5f4, guarded
// by the optex at +0x18, is assigned.
class fn_005b74b8_owner
{
public:
	void fn_005b74b8(const tCampaignInfo & a1);
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b752d();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad_18[0x5f4 - 0x18 - 0x14];
	tSingleAccessWrapper< std::vector< int > >	m_5f4;
};

// The exe folds the wrapper's Lock (0x0042c709) and the pointer's operator* (0x00604259); the calls
// name the instances those are claimed as.
// FUNCTION: STARFLEETOP 0x005b74b8
void fn_005b74b8_owner::fn_005b74b8(const tCampaignInfo & a1)
{
	tOptex::tGuard guard( &m_18 );
	(tCampaignInfo &)*(tAccessPointer< int, int > &)m_5f4.Lock() = a1;
}

// FUNCTION: STARFLEETOP 0x005b752d
tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b74b8_owner::fn_005b752d()
{
	return m_5f4.Lock();
}

#include "unsorted/fn_005b76c9_class.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_0054af61_owner.h"
#include "unsorted/tDataFactory.h"
#include <fstream>
#include <map>

// The library's range erase for the vector of map hexes, claimed in unsorted/fn_0054AD3E.cpp (0x0054af72).
template<> std::vector< tMetaMapHex >::iterator std::vector< tMetaMapHex >::erase( iterator first, iterator last );
// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// The two functions called on the same object are declared on fn_005b76c9_class.
// FUNCTION: STARFLEETOP 0x005b754a
void fn_005b776b_owner::fn_005b754a( std::string path )
{
	tOptex::tGuard guard( &m_18 );

	( (fn_005b76c9_class*)this )->fn_005b78d6( path );
	( (fn_005b76c9_class*)this )->fn_005b793a();
}

// FUNCTION: STARFLEETOP 0x005b75d2
void fn_005b76c9_class::fn_005b75d2( int32 a, int32 b )
{
	m_18.Enter();
	m_40 = a;
	m_44 = b;
	m_18.Leave();
}

// MATCH-ONLY: the push_back is called by the name of its out-of-line copy, 0x0054af61, and the
// map's value is read as the integer it is used as, not the float tMetaMapHex.h guesses.
// FUNCTION: STARFLEETOP 0x005b75fa
void fn_005b76c9_class::fn_005b75fa( const std::vector< tMetaMapHex >& hexes )
{
	tOptex::tGuard guard( &m_18 );

	m_30.erase( m_30.begin(), m_30.end() );

	for( int i = 0; i < 25; i++ )
	{
		m_58[i] = -1;
		m_68[i] = -1;
	}

	for( tMetaMapHex* hex = (tMetaMapHex*)hexes.begin(); hex != hexes.end(); hex++ )
	{
		( (fn_0054af61_owner*)&m_30 )->fn_0054af61( (int)hex );

		int32 first = *(int32*)&( *hex->fn_0053a2fc().find( 0 ) ).second;
		m_58[first] = first;
		int32 second = *(int32*)&( *hex->fn_0053a2fc().find( 1 ) ).second;
		m_68[second] = second;
	}
}

// FUNCTION: STARFLEETOP 0x005b76c9
void fn_005b76c9_class::fn_005b76c9()
{
	tOptex::tGuard guard( &m_18 );

	m_2c = true;
	m_a8->vfunction7();
	m_5ec->vfunction1( 1000, 1000, m_5f0, 0 );
}

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the bool at +0x2c.
class fn_005b7740_owner
{
public:
	bool fn_005b7740();

	char	pad00[0x18];
	tOptex	m_18;
	bool	m_2c;
};

// FUNCTION: STARFLEETOP 0x005b7740
bool fn_005b7740_owner::fn_005b7740()
{
	m_18.Enter();
	bool result = m_2c;
	m_18.Leave();
	return result;
}

#include "unsorted/fn_005b776b_owner.h"
// The class is in the header above; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x005b776b
int *fn_005b776b_owner::fn_005b776b()
{
	tOptex::tGuard guard( &m_18 );

	return &m_d0;
}

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005b778b_owner
{
public:
	void fn_005b778b();

	char	pad00[0x18];
	tOptex	m_18;
};

// FUNCTION: STARFLEETOP 0x005b778b
void fn_005b778b_owner::fn_005b778b()
{
	tOptex::tGuard guard( &m_18 );
}

// HYPOTHESIS: the owner is unknown; a grid of tMetaMapHex in a vector at +0x30, rows of m_40 hexes, guarded by the optex at +0x18; returns the hex of a column and a row.
class fn_005b77ce_owner
{
public:
	tMetaMapHex fn_005b779f(const tHexPoint & point);
	tMetaMapHex fn_005b77ce(int col, int row);

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x4];
	std::vector< tMetaMapHex >	m_30;
	int	m_40;
};

// FUNCTION: STARFLEETOP 0x005b779f
tMetaMapHex fn_005b77ce_owner::fn_005b779f(const tHexPoint & point)
{
	return fn_005b77ce( point.fn_0055f269(), point.fn_005e8f21() );
}

// FUNCTION: STARFLEETOP 0x005b77ce
tMetaMapHex fn_005b77ce_owner::fn_005b77ce(int col, int row)
{
	tOptex::tGuard guard( &m_18 );

	int index = col + m_40 * row;
	int count = (int)m_30.size();
	tMetaMapHex hex( false );
	if( index > -1 && index < count )
		hex = m_30[ index ];
	else
		hex = *m_30.begin();
	return hex;
}

#include "unsorted/fn_005b789c_owner.h"











// FUNCTION: STARFLEETOP 0x005b789c
int fn_005b789c_owner::fn_005b789c()
{
	tOptex::tGuard guard( &m_18 );

	return m_40;
}

#include "unsorted/fn_005b78b9_owner.h"











// FUNCTION: STARFLEETOP 0x005b78b9
int fn_005b78b9_owner::fn_005b78b9()
{
	tOptex::tGuard guard( &m_18 );

	return m_44;
}

// FUNCTION: STARFLEETOP 0x005b78d6
bool fn_005b76c9_class::fn_005b78d6( std::string name )
{
	tOptex::tGuard guard( &m_18 );

	m_48 = name;
	return true;
}

// MATCH-ONLY: the stream goes through a cast because the claimed tDataFactory constructor declares
// its parameter as a const char*.
// FUNCTION: STARFLEETOP 0x005b793a
bool fn_005b76c9_class::fn_005b793a()
{
	tOptex::tGuard guard( &m_18 );

	std::ifstream file( m_48.c_str(), std::ios::in | std::ios::binary );
	tDataFactory data( (const char*)&file );

	fn_005b7a22( &data );
	fn_005b7ada( &data );
	fn_005b7c89( &data );
	fn_005b8060( &data );
	fn_005b8351( &data );
	fn_005b8538( &data );

	return true;
}

// FUNCTION: STARFLEETOP 0x005b7a22
bool fn_005b76c9_class::fn_005b7a22( tDataFactory* data )
{
	tOptex::tGuard guard( &m_18 );

	std::string value;
	tGFSection* section = data->FindSection( "Version" );
	section->GetEntry( "FileVersion", &value, NULL );

	return true;
}

#include <stdlib.h>
#include "Meta/Servers/Map/MapCtlrS.h"

// HYPOTHESIS: this object is the tMapCtlrS whose 0x005baa25 is called on it (same optex at +0x18 and
// vectors at +0x58 and +0x68); the cast stays until the two declarations are joined.
// FUNCTION: STARFLEETOP 0x005b7ada
bool fn_005b76c9_class::fn_005b7ada( tDataFactory* data )
{
	tOptex::tGuard guard( &m_18 );

	std::string value;
	char digits[10];
	int found;
	int i;

	tGFSection* section = data->FindSection( "Classes" );

	tGFSection* regions = section->FindSection( "Regions" );
	i = 0;
	do
	{
		_itoa( i, digits, 10 );
		found = regions->GetEntry( digits, &value, NULL );
		if( found )
		{
			m_58[i] = ( (tMapCtlrS*)this )->fn_005baa25( value );
		}
		i++;
	} while( found );

	regions = section->FindSection( "CartelRegions" );
	i = 0;
	do
	{
		_itoa( i, digits, 10 );
		found = regions->GetEntry( digits, &value, NULL );
		if( found )
		{
			m_68[i] = ( (tMapCtlrS*)this )->fn_005baa25( value );
		}
		i++;
	} while( found );

	return true;
}

#include "unsorted/fn_004067db_String.h"

char fn_0040503b( const std::string& param_1, char* param_2 );

// MATCH-ONLY: the first test calls the out-of-line copy of the string's compare (0x005bd3b9) through
// the stand-in class; the compiler expands the library's own here.
// FUNCTION: STARFLEETOP 0x005b7c89
bool fn_005b76c9_class::fn_005b7c89( tDataFactory* data )
{
	tOptex::tGuard guard( &m_18 );

	std::string value;
	char digits[10];
	int found;
	int i;

	tGFSection* section = data->FindSection( "Classes" );

	tGFSection* terrain = section->FindSection( "Terrain" );
	i = 0;
	do
	{
		_itoa( i, digits, 10 );
		found = terrain->GetEntry( digits, &value, NULL );
		if( found )
		{
			if( ( (const fn_004067db_String*)&value )->fn_005bd3b9( "(none)" ) == 0 )
			{
				m_78[i] = 0x4000000;
			}
			else if( fn_0040503b( value, "Black Hole" ) )
			{
				m_78[i] = 0x40000;
			}
			else if( fn_0040503b( value, "Blackhole1" ) )
			{
				m_78[i] = 0x40000;
			}
			else if( fn_0040503b( value, "Blackhole2" ) )
			{
				m_78[i] = 0x80000;
			}
			else if( fn_0040503b( value, "Blackhole3" ) )
			{
				m_78[i] = 0x100000;
			}
			else if( fn_0040503b( value, "Blackhole4" ) )
			{
				m_78[i] = 0x200000;
			}
			else if( fn_0040503b( value, "Blackhole5" ) )
			{
				m_78[i] = 0x400000;
			}
			else if( fn_0040503b( value, "Blackhole6" ) )
			{
				m_78[i] = 0x800000;
			}
			else if( fn_0040503b( value, "Asteroid 1" ) )
			{
				m_78[i] = 0x40;
			}
			else if( fn_0040503b( value, "Asteroid 2" ) )
			{
				m_78[i] = 0x80;
			}
			else if( fn_0040503b( value, "Asteroid 3" ) )
			{
				m_78[i] = 0x100;
			}
			else if( fn_0040503b( value, "Asteroid 4" ) )
			{
				m_78[i] = 0x200;
			}
			else if( fn_0040503b( value, "Asteroid 5" ) )
			{
				m_78[i] = 0x400;
			}
			else if( fn_0040503b( value, "Asteroid 6" ) )
			{
				m_78[i] = 0x800;
			}
			else if( fn_0040503b( value, "Nebula 1" ) )
			{
				m_78[i] = 0x1000;
			}
			else if( fn_0040503b( value, "Nebula 2" ) )
			{
				m_78[i] = 0x2000;
			}
			else if( fn_0040503b( value, "Nebula 3" ) )
			{
				m_78[i] = 0x4000;
			}
			else if( fn_0040503b( value, "Nebula 4" ) )
			{
				m_78[i] = 0x8000;
			}
			else if( fn_0040503b( value, "Nebula 5" ) )
			{
				m_78[i] = 0x10000;
			}
			else if( fn_0040503b( value, "Nebula 6" ) )
			{
				m_78[i] = 0x20000;
			}
			else if( fn_0040503b( value, "Shipping Lane" ) )
			{
				m_78[i] = 0x2000000;
			}
		}
		i++;
	} while( found );

	return true;
}
