// Unit:      unsorted/tMissionRelayCreator.cpp
// Functions: 0x005f086f to 0x005f08b6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientCreator.h"

// The name string of unsorted/fn_005F0823.cpp.
extern std::string g_00c395f0;

// Name from the exe's RTTI. HYPOTHESIS: derives from tMetaClientCreator, as its sibling
// tMessengerRelayCreator does; only the members the bytes need are declared.
class tMissionRelayCreator : public tMetaClientCreator
{
public:
	// HYPOTHESIS: the argument's type and the member at +0x44.
	tMissionRelayCreator( void* param_1 );
	virtual ~tMissionRelayCreator();
	virtual void vfunction3();

	void* field_44;
};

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
