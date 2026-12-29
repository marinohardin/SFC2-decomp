//	tTaskAssignTeams.h
//
//	Name from the exe's RTTI. Its functions are in unsorted/tTaskAssignTeams.cpp,
//	unsorted/tTaskAssignTeams_0057EA5B.cpp and unsorted/fn_0057F000.cpp.
//
#if !defined( tTaskAssignTeams_h )
#define tTaskAssignTeams_h

#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"

#include <vector>

class tServCharacter;
class tTeamInfo;
class tCharacterScore;

// HYPOTHESIS: the base is not recovered; the members are the constructor's four stores, their
// types and meanings unknown.
class tTaskAssignTeams
{
public:
	tTaskAssignTeams( int32 param_1, int32 param_2, int32 param_3, int32 param_4 );
	virtual ~tTaskAssignTeams();

	// HYPOTHESIS: 0x0057ea5b and the two other members it calls on this object; the signatures
	// are from its calls.
	void fn_0057ea5b();
	void fn_0057eab3();
	void fn_0057ecda( std::vector< nDatabase::tID >& ids );
	// HYPOTHESIS: a member of this class by its place after the destructor and by its use of the
	// members at +0x04, +0x08 and +0x0c.
	void fn_0057eb36( std::vector< nDatabase::tID >& ids );
	// HYPOTHESIS: the signature, from the call in 0x0057eb36.
	void fn_0057eec5( tServCharacter* character, tTeamInfo* team, std::vector< tTeamInfo >& teams );

	// HYPOTHESIS: a member of this class by its place among these; it reads none of the members.
	// Whether the score's character is in the list; the parameter types are from the offsets.
	bool fn_0057eca4( const tCharacterScore& score, const std::vector< nDatabase::tID >& ids );

	// HYPOTHESIS: the signature, from the call in 0x0057f4e3, which passes the team's two masks
	// and the character's race; the result is tAICharacterParameters' first value.
	long fn_0057efe0( int32u param_1, int32u param_2, int race );
	// HYPOTHESIS: a member of this class: it calls 0x0057efe0 on its own this and reads the four
	// members as the others do.
	bool fn_0057f4e3();

	int32 field_04;
	int32 field_08;
	int32 field_0c;
	int32 field_10;
};

#endif
