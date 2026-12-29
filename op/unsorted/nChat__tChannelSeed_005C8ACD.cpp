// Unit:      unsorted/nChat__tChannelSeed_005C8ACD.cpp
// Functions: 0x005c8acd to 0x005c8b61, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/nChat__tChannelSeed.h"

// The exe's operator+( const char *, const string & ) is the plain function fn_0057A000.cpp
// defines at 0x0057aa2e; declared here so this unit calls it instead of the library's template.
namespace std {
string operator+( const char* _L, const string& _R );
}

// HYPOTHESIS: the callee takes two strings and returns one; its owner is not known.
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 );

// FUNCTION: STARFLEETOP 0x005c8acd
std::string nChat::tChannelSeed::fn_005c8acd(const std::string& name)
{
    return fn_005c8b61( fn_005c8caf( name, std::string( " " ) ) );
}

// FUNCTION: STARFLEETOP 0x005c8b61
std::string nChat::tChannelSeed::fn_005c8b61(const std::string& name)
{
    return std::string( "#" + name );
}
