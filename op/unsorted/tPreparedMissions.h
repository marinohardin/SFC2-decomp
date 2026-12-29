//	tPreparedMissions.h: tPreparedMissions, a character's prepared missions as the server's database holds them.

#if !defined( tPreparedMissions_h )
#define tPreparedMissions_h

#pragma once

#include "Common/Database/DatabaseObject.h"
#include "unsorted/fn_0042b0fd_owner.h"

#include <vector>

// The element classes are declared in unsorted/fn_0053F000.cpp.
class fn_0053f491_elem;
class fn_0054340c_owner;

namespace nDataStore
{
tOutput& operator<<( tOutput& output, const std::vector< fn_0053f491_elem >& value );
tOutput& operator<<( tOutput& output, const std::vector< fn_0054340c_owner >& value );
}

// 0x0053d6fe, unclaimed; declared as unsorted/fn_00543000.cpp calls it.
nDataStore::tOutput &fn_0053d6fe( nDataStore::tOutput &output, const fn_0042b0fd_owner &value );

// The class and its base are the exe's RTTI (tPreparedMissions, nDatabase::tQuery<tPreparedMissions>,
// nDatabase::tMemberEval<tPreparedMissions,nDatabase::tID,...>). 0x0056d9d3 steps a vector of them
// by 0x98 bytes.
class tPreparedMissions : public nDatabase::tDatabaseObject
{
public:
	// HYPOTHESIS: its allocator news 0x98 bytes and constructs it out of line.
	tPreparedMissions();
	// 0x0054f971 (RTTI names it a constructor); 0x0054f8fd calls it to copy its member at +0x18.
	tPreparedMissions( const tPreparedMissions& other );
#if !defined( TPREPAREDMISSIONS_IMPLICIT_DESTRUCTOR )
	// MATCH-ONLY: the original's is the compiler's own (0x0053ebd1 stores no vftable pointer), which
	// unsorted/tPreparedMissions.cpp emits; declared for the other units, which call it out of line
	// (0x00567270 does) and need not see the element types.
	virtual ~tPreparedMissions();
#endif
	// 0x0053edc7
	tPreparedMissions& operator=( const tPreparedMissions& other );
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
	virtual void SQLFillInsertStream( std::stringstream* SQL, bool lastOne = false );
	virtual void SQLFillUpdateStream( std::stringstream* SQL, bool lastOne = false );
	virtual const char* SQLTableName() const;
	virtual const char* SQLFieldNames() const;
	// The name is 0x00567270's assertion text; 0x0056d9d3 queries on it.
	nDatabase::tID GetCharacterID() const;
	// HYPOTHESIS: 0x0056d9d3 queries on an accessor that returns a tID, whose 5-byte body the exe
	// shares with tNewsStory's (0x00572b2b); the callers use that declaration.
	// HYPOTHESIS: the class's assignment, which the compiler wrote; 0x00577ab3 hands it the
	// missions in the database's response.
	tPreparedMissions& fn_0053edc7( const tPreparedMissions& other );

	// HYPOTHESIS: the member names follow SQLFieldNames' column names, in the order StreamOut
	// writes them.
	nDatabase::tID fCharacterID;
	std::vector< fn_0053f491_elem > fMissionProfiles;
	bool fHaveTriggeredMission;
	std::vector< fn_0054340c_owner > fNearbyCharacters;
	fn_0042b0fd_owner fNearbyHumanIDs;
	int32u fNumHumanPlayers;
	int32u fX;
	int32u fY;
};

#endif
