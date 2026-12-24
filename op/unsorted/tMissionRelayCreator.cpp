// Unit:      unsorted/tMissionRelayCreator.cpp
// Functions: 0x005f086f to 0x005f08b6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientCreator.h"

// Name from the exe's RTTI. HYPOTHESIS: derives from tMetaClientCreator, as its sibling
// tMessengerRelayCreator does; only the members the bytes need are declared.
class tMissionRelayCreator : public tMetaClientCreator
{
public:
	virtual ~tMissionRelayCreator();
	virtual void vfunction3();
};

// FUNCTION: STARFLEETOP 0x005f088f
// FUNCTION: STARFLEETOP 0x005f08ab
tMissionRelayCreator::~tMissionRelayCreator()
{
}
