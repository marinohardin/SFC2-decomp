//	tMatchedMission.h: tMatchedMission, a matched mission as the meta server hands it out.
// Evidence:  class (RTTI .?AVtMatchedMission@@, a tStreamable; vtable 0x007981d4 with three
//            slots: 0x00427382, 0x0053c8b4, 0x0053c9b2; original file unknown)

#ifndef tMatchedMission_h
#define tMatchedMission_h 1

#include <string>
#include <vector>

#include "Common/DataStore/Streamable.h"
#include "Common/DateAndTime.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaLocationSpec.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tPoliticalTensionMatrix.h"

class tEntity;

// The members, in order, from the default constructor (0x0053c617), the copy constructor
// (0x00427160) and the destructor (0x0053c7ae), which call each member's own constructor,
// copy and destructor. nStoredProcedureArguments::tPushMatchedMission holds one at +0x18 and
// its constructor 0x005510b5 takes one by value (ret 0x140 after two words: 0x134 bytes).
// HYPOTHESIS: the member names; none is known.
class tMatchedMission : public nDataStore::tStreamable
{
public:
	tMatchedMission();										// 0x0053c617
	tMatchedMission( const tMatchedMission& source );		// 0x00427160
	virtual ~tMatchedMission();								// 0x0053c7ae
	// HYPOTHESIS: slots 1 and 2 (0x0053c8b4, 0x0053c9b2) are tStreamable's stream functions.
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// HYPOTHESIS: 0x004237b0 tells the mission about the entity 0x004249c0 maps a removed one
	// to (the object 0x005edc3b returns).
	void fn_005ee5d4( tEntity *entity );

	tDateAndTime field_c;
	std::string field_1c;
	long field_2c;
	tCurrentTime field_30;
	tHexPoint field_60;									// built with ( -1, -1 )
	std::string field_74;
	tMetaLocationSpec field_84;
	// 0x0042784e destroys it (elements of 0x58 bytes through slot 0) and 0x004277e3 copies it
	// with tPlayingTeamInfo's copy constructor (0x00427ab7).
	std::vector< tPlayingTeamInfo > field_9c;
	long field_ac;											// -2
	long field_b0;											// -2
	tPoliticalTensionMatrix::tPoliticalTensionVector field_b4;
	tPoliticalTensionMatrix::tPoliticalTensionVector field_d4;
	long field_f4;
	long field_f8;
	std::string field_fc;
	std::string field_10c;
	std::string field_11c;
	long field_12c;											// 5
	long field_130;
};
typedef char tMatchedMission_size_is_0x134[ sizeof( tMatchedMission ) == 0x134 ? 1 : -1 ];

#endif // tMatchedMission_h
