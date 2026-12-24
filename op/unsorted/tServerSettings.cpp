// Unit:      unsorted/tServerSettings.cpp
// Functions: 0x005d4889 to 0x005d48d7, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerSettings.h"

// FUNCTION: STARFLEETOP 0x005d4889
tServerSettings::tServerSettings()
	: tSettings( std::string( "ServerSettings.gf" ), false )
{
}

// FUNCTION: STARFLEETOP 0x005d48bb
// FUNCTION: STARFLEETOP 0x005d48d7
tServerSettings::~tServerSettings()
{
}
