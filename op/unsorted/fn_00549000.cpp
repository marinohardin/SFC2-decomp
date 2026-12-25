// Unit:      unsorted/fn_00549000.cpp
// Functions: 0x00549d90 to 0x00549f51, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "Common/GenericFile.h"

// The entry's name, a global of the original's.
extern const char g_0085ca58[];

// HYPOTHESIS: the owner is unknown; it reads one entry of a generic file into its string at +0x58.
class fn_00549d90_owner
{
public:
	void fn_00549d90( std::istream* stream );

	char		pad00[0x58];
	std::string	m_58;
};

// FUNCTION: STARFLEETOP 0x00549d90
void fn_00549d90_owner::fn_00549d90( std::istream* stream )
{
	tGFSection section;
	section.ReadStream( stream );
	section.GetEntry( g_0085ca58, &m_58, 0 );
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_00549df6_owner.h"








// FUNCTION: STARFLEETOP 0x00549df6
void fn_00549df6_owner::fn_00549df6(int a1)
{
	m_13c = a1;
}

#include "unsorted/tCampaignInfo.h"

// Defined in unsorted/fn_0042D000.cpp (0x0042d2ac).
template<> std::string::size_type std::string::find_first_of( const char* _S, size_type _P, size_type _N ) const;

// Splits the server's "mapname" text at its spaces into the three texts at +0x68, +0x78 and +0x88.
// FUNCTION: STARFLEETOP 0x00549e1a
void tCampaignInfo::fn_00549e1a(const std::string &text)
{
	std::string::size_type first = text.find_first_of( " " );
	if( first == std::string::npos )
		throw;
	m_68 = text.substr( 0, first );

	std::string::size_type second = text.find_first_of( " ", first );
	if( second == std::string::npos )
		throw;
	m_78 = text.substr( first + 1, second + 1 );

	m_88 = text.substr( m_78.size() + second + 1 );
}
