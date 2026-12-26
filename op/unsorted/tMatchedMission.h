//	tMatchedMission.h: tMatchedMission, a streamable mission record.
// Evidence:  class (RTTI .?AVtMatchedMission@@; original file unknown). Base nDataStore::tStreamable
//            (RTTI class hierarchy). vftable 0x007981d4, three slots: the scalar deleting destructor
//            (0x00427382) and tStreamable's StreamOut (0x0053c8b4) and StreamIn (0x0053c9b2).
//            Constructor 0x0053c617, copy constructor 0x00427160, destructor 0x0053c7ae (RTTI rows).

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

class tMatchedMission : public nDataStore::tStreamable
{
public:
	// 0x0053c617
	tMatchedMission();
	// 0x00427160
	tMatchedMission( const tMatchedMission& other );
	// 0x0053c7ae
	virtual ~tMatchedMission();
	// 0x0045bd12
	tMatchedMission& operator=( const tMatchedMission& other );

	// 0x0053c8b4
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	// 0x0053c9b2
	virtual	void StreamIn( nDataStore::tInput& input );

	// 0x005ee5d4: tEntityMgr's entity removal (0x004237b0 and its sibling) passes it the entity
	// 0x004249c0 maps the removed one to, on the record 0x005edc3b returns.
	void fn_005ee5d4( tEntity *pEntity );
	// 0x005ede6f: tMetaClientMissionPanel's constructor calls it on the record 0x005edc3b returns.
	void fn_005ede6f();
	// HYPOTHESIS: deletes what fn_005ede6f made.
	void fn_005eded0();
	// 0x005edfc5: 0x006071da calls it on the record 0x005edc3b returns.
	void fn_005edfc5();

	// The members after tStreamable's, in the sizes StreamOut (0x0053c8b4) shows and with the
	// classes whose copy constructors the copy constructor (0x00427160) calls or inlines.
	tDateAndTime field_0c;
	std::string field_1c;
	int32u field_2c;
	tCurrentTime field_30;
	tHexPoint field_60;
	std::string field_74;
	tMetaLocationSpec field_84;
	// HYPOTHESIS: the element class; the vector's copy (0x004277e3) lies among the functions that
	// copy tPlayingTeamInfo (0x00427a8a, 0x00427ab7).
	std::vector< tPlayingTeamInfo > field_9c;
	int32u field_ac;
	int32u field_b0;
	tPoliticalTensionMatrix::tPoliticalTensionVector field_b4;
	tPoliticalTensionMatrix::tPoliticalTensionVector field_d4;
	int32u field_f4;
	int32u field_f8;
	std::string field_fc;
	std::string field_10c;
	std::string field_11c;
	int32u field_12c;
	int32u field_130;
};

// HYPOTHESIS: 0x134 from one use only: nStoredProcedureArguments::tPushMatchedMission streams a
// tStreamable member at +0x18 and has its next member at +0x14c (0x00551138).
typedef char tMatchedMission_size_is_0x134[ sizeof( tMatchedMission ) == 0x134 ? 1 : -1 ];

#endif	// tMatchedMission_h
