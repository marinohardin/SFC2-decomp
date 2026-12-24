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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00549df6_owner
{
public:
	void fn_00549df6(int a1);

	char	pad00[0x13c];
	int	m_13c;
};

// FUNCTION: STARFLEETOP 0x00549df6
void fn_00549df6_owner::fn_00549df6(int a1)
{
	m_13c = a1;
}
