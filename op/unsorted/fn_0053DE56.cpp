// Unit:      unsorted/fn_0053DE56.cpp
// Functions: 0x0053de56 to 0x0053de56, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionProfile.h"
#include "unsorted/fn_0053de56_owner.h"

// HYPOTHESIS: the class is unknown; 0x0053e336 assigns the vector of tCharacterScores.
class fn_0053e336_owner
{
public:
	fn_0053e336_owner& fn_0053e336( const fn_0053e336_owner& other );
};

// HYPOTHESIS: the class is unknown; 0x0053df72 assigns the tTeamSlot.
class fn_0053df72_owner
{
public:
	fn_0053df72_owner& fn_0053df72( const fn_0053df72_owner& other );
};

// FUNCTION: STARFLEETOP 0x0053de56
fn_0053de56_owner& fn_0053de56_owner::fn_0053de56( const fn_0053de56_owner& other )
{
	tTeamInfo* to = (tTeamInfo*)this;
	const tTeamInfo* from = (const tTeamInfo*)&other;

	to->fObjectID = from->fObjectID;
	to->fObjectVersion = from->fObjectVersion;
	to->field_0c = from->field_0c;
	to->field_10 = from->field_10;
	to->field_14 = from->field_14;
	to->field_18 = from->field_18;
	to->field_1c = from->field_1c;
	( (fn_0053e336_owner*)&to->field_40 )->fn_0053e336( *(const fn_0053e336_owner*)&from->field_40 );
	to->field_50 = from->field_50;
	( (fn_0053df72_owner*)&to->field_60 )->fn_0053df72( *(const fn_0053df72_owner*)&from->field_60 );
	return *this;
}
