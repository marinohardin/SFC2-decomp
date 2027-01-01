// Unit:      unsorted/fn_0058B394.cpp
// Functions: 0x0058b394 to 0x0058b75f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/fn_0058b434_owner.h"

// HYPOTHESIS: the class of 0x0058b394 is not known. It takes six words and stores five.
class fn_0058b394_owner
{
public:
	void fn_0058b394( long param_1, long param_2, long param_3, long param_4, long param_5, long param_6 );

	char	pad00[0x0c];
	long	field_0c;
	long	field_10;
	long	field_14;
	long	field_18;
	long	field_1c;
	long	field_20;
};

// FUNCTION: STARFLEETOP 0x0058b394
void fn_0058b394_owner::fn_0058b394( long param_1, long param_2, long param_3, long param_4, long param_5, long param_6 )
{
	field_0c = param_1;
	field_10 = param_2;
	field_14 = param_3;
	field_18 = param_4;
	field_20 = param_5;
}

// FUNCTION: STARFLEETOP 0x0058b3b9
fn_0058b434_owner::fn_0058b434_owner()
{
	field_274 = '\n';
	field_275 = '\t';
	field_276 = '0';
	field_50.fn_0058ac34();
}

#include "unsorted/fn_0058b4b8_owner.h"
// The class is in the header above; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x0058b434
fn_0058b434_owner::~fn_0058b434_owner()
{
}

// HYPOTHESIS: the setter of the same position; the table names no class for it.
// FUNCTION: STARFLEETOP 0x0058b484
void fn_0058b4b8_owner::fn_0058b484( tCurrentTime value )
{
	m_20 = value;
}

// FUNCTION: STARFLEETOP 0x0058b4b8
tCurrentTime fn_0058b4b8_owner::fn_0058b4b8()
{
	return m_20;
}

// FUNCTION: STARFLEETOP 0x0058b4d3
void fn_0058b434_owner::fn_0058b4d3( std::string& text )
{
	text.reserve( text.capacity() * 2 );

	std::string::iterator i = text.begin();
	bool repeated = false;

	while( i != text.end() )
	{
		if( *i == field_275 )
		{
			if( repeated )
			{
				text.insert( i, field_276 );
				i++;
				if( i == text.end() )
					break;
			}
			else
				repeated = true;
		}
		else
			repeated = false;

		i++;
	}
}

#include "unsorted/fn_00404230_open.h"	// MATCH-ONLY: the file buffer's open as the game has it (0x00404230)
#include "Common/Log/LogStream.h"
#include "unsorted/fn_00402bb6_Istream.h"
#include "unsorted/fn_0058c9d1_elem.h"
#include "unsorted/fn_0058cabd_elem.h"
namespace std { template<> locale _Addfac( locale, codecvt<char, char, int>* ); }	// MATCH-ONLY: called (0x00406419), never emitted here
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// HYPOTHESIS: the text logged before the name of a file that does not open; its content is not recovered.
extern char g_00869664[];

// The vector members below are claimed in unsorted/fn_0058C000.cpp under elements of their own.
class fn_0058caac_elem;
class fn_0058cb98_elem;
#include "unsorted/fn_0058cba9_vector.h"
#include "unsorted/fn_0058ce20_vector.h"
// MATCH-ONLY: declared so that this unit emits no copy of the two _Construct bodies.
namespace std { template<> void _Construct( fn_0058c9d1_elem* _P, const fn_0058c9d1_elem& _V ); }
namespace std { template<> void _Construct( fn_0058cabd_elem* _P, const fn_0058cabd_elem& _V ); }
template<> void std::vector< fn_0058c9d1_elem >::reserve( size_type _N );
template<> void std::vector< fn_0058cabd_elem >::reserve( size_type _N );

// Reads the ship entries: two heading lines, then one entry per line. False when the file does not open.
// MATCH-ONLY: the casts name getline and the vector's members as they are claimed.
// FUNCTION: STARFLEETOP 0x0058b568
bool fn_0058b434_owner::fn_0058b568( const std::string& fileName )
{
	char buffer[16000];
	std::string line;
	std::ifstream file( fileName.c_str(), std::ios::in );

	( (std::vector< fn_0058c9d1_elem >&)field_00 ).reserve( 800 );
	if( !file.good() )
	{
		fn_00404e8a( nLog::error << g_00869664, fileName ) << nLog::report;
		return false;
	}

	( (fn_00402bb6_Istream&)file ).fn_00402bb6( buffer, sizeof( buffer ), field_274 );
	( (fn_00402bb6_Istream&)file ).fn_00402bb6( buffer, sizeof( buffer ), field_274 );
	while( !file.eof() )
	{
		line = "";
		( (fn_00402bb6_Istream&)file ).fn_00402bb6( buffer, sizeof( buffer ), field_274 );
		line = buffer;
		if( line[0] != 0 )
		{
			tSpecEntry entry;
			fn_0058b4d3( line );
			if( entry.fn_00590a34( line ) )
				( (std::vector< fn_0058caac_elem * >&)field_00 ).push_back( (fn_0058caac_elem * const&)entry );
		}
	}
	return true;
}

// The same for the fighter entries.
// MATCH-ONLY: the casts, as above.
// FUNCTION: STARFLEETOP 0x0058b75f
bool fn_0058b434_owner::fn_0058b75f( const std::string& fileName )
{
	char buffer[16000];
	std::string line;
	std::ifstream file( fileName.c_str(), std::ios::in );

	( (std::vector< fn_0058cabd_elem >&)field_10 ).reserve( 100 );
	if( !file.good() )
	{
		fn_00404e8a( nLog::error << g_00869664, fileName ) << nLog::report;
		return false;
	}

	( (fn_00402bb6_Istream&)file ).fn_00402bb6( buffer, sizeof( buffer ), field_274 );
	( (fn_00402bb6_Istream&)file ).fn_00402bb6( buffer, sizeof( buffer ), field_274 );
	while( !file.eof() )
	{
		line = "";
		( (fn_00402bb6_Istream&)file ).fn_00402bb6( buffer, sizeof( buffer ), field_274 );
		line = buffer;
		if( line[0] != 0 )
		{
			tFighterSpecEntry entry( 0 );
			fn_0058b4d3( line );
			if( entry.fn_0058a589( line ) )
				( (std::vector< fn_0058cb98_elem * >&)field_10 ).push_back( (fn_0058cb98_elem * const&)entry );
		}
	}
	return true;
}
