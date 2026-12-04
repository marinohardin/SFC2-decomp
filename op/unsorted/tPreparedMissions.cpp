//	tPreparedMissions.cpp

#include "unsorted/tPreparedMissions.h"

// HYPOTHESIS: a nameless pair of a 4-byte value and a flag, both passed by value. It lies between
// tPreparedMissions' destructor and its stream functions, and the symbol table gives it no class.
// The member types are guesses from the access widths.
struct fn_0053ec2d_Object
{
	fn_0053ec2d_Object( unsigned long a, bool b );

	unsigned long m00;
	bool m04;
};

// FUNCTION: STARFLEETOP 0x0053ec2d
fn_0053ec2d_Object::fn_0053ec2d_Object( unsigned long a, bool b )
	: m00( a )
	, m04( b )
{
}

// FUNCTION: STARFLEETOP 0x0053f223
const char* tPreparedMissions::SQLTableName() const
{
	return "PreparedMissions";
}

// FUNCTION: STARFLEETOP 0x0053f229
const char* tPreparedMissions::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, CharacterID, MissionProfilesSize, MissionProfiles, HaveTriggeredMission, NearbyCharactersSize, NearbyCharacters, NearbyHumanIDsSize, NearbyHumanIDs, NumHumanPlayers, X, Y ) ";
}
