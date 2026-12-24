//	tTaskAssignTeams.h
//
//	Name from the exe's RTTI. Its functions are in unsorted/tTaskAssignTeams.cpp and
//	unsorted/fn_0057EA5B.cpp.
//
#if !defined( tTaskAssignTeams_h )
#define tTaskAssignTeams_h

#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"

#include <vector>

class tServCharacter;
class tTeamInfo;

// HYPOTHESIS: the base is not recovered; the members are the constructor's four stores, their
// types and meanings unknown.
class tTaskAssignTeams
{
public:
	tTaskAssignTeams( int32 param_1, int32 param_2, int32 param_3, int32 param_4 );
	virtual ~tTaskAssignTeams();

	// HYPOTHESIS: a member of this class by its place after the destructor and by its use of the
	// members at +0x04, +0x08 and +0x0c.
	void fn_0057eb36( std::vector< nDatabase::tID >& ids );
	// HYPOTHESIS: the signature, from the call in 0x0057eb36.
	void fn_0057eec5( tServCharacter* character, tTeamInfo* team, std::vector< tTeamInfo >& teams );

	int32 field_04;
	int32 field_08;
	int32 field_0c;
	int32 field_10;
};

#endif
