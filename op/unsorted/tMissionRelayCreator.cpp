// Unit:      unsorted/tMissionRelayCreator.cpp
// Functions: 0x005f086f to 0x005f08b6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientCreator.h"

#include "unsorted/tMissionRelayC.h"

// The name string of unsorted/fn_005F0823.cpp.
extern std::string g_00c395f0;

// The class is in unsorted/tMissionRelayCreator.h; empty lines keep the line numbers.
#include "unsorted/tMissionRelayCreator.h"











// FUNCTION: STARFLEETOP 0x005f086f
tMissionRelayCreator::tMissionRelayCreator( void* param_1 )
	: tMetaClientCreator( g_00c395f0 ), field_44( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x005f088f
// FUNCTION: STARFLEETOP 0x005f08ab
tMissionRelayCreator::~tMissionRelayCreator()
{
}

// FUNCTION: STARFLEETOP 0x005f08b6
tMissionRelayC* tMissionRelayCreator::fn_005f08b6()
{
	return new tMissionRelayC( field_44 );
}
