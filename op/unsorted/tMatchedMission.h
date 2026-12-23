//	tMatchedMission.h: tMatchedMission, a streamable mission record.
// Evidence:  class (RTTI .?AVtMatchedMission@@; original file unknown). Base nDataStore::tStreamable
//            (RTTI class hierarchy). vftable 0x007981d4, three slots: the scalar deleting destructor
//            (0x00427382) and tStreamable's StreamOut (0x0053c8b4) and StreamIn (0x0053c9b2).
//            Constructor 0x0053c617, copy constructor 0x00427160, destructor 0x0053c7ae (RTTI rows).

#ifndef tMatchedMission_h
#define tMatchedMission_h 1

#include "Common/DataStore/Streamable.h"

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

	// 0x0053c8b4
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	// 0x0053c9b2
	virtual	void StreamIn( nDataStore::tInput& input );

	// 0x005ee5d4: tEntityMgr's entity removal (0x004237b0 and its sibling) passes it the entity
	// 0x004249c0 maps the removed one to, on the record 0x005edc3b returns.
	void fn_005ee5d4( tEntity *pEntity );
	// 0x005ede6f: tMetaClientMissionPanel's constructor calls it on the record 0x005edc3b returns.
	void fn_005ede6f();

	// HYPOTHESIS: the members after tStreamable's are not recovered yet.
	int8u field_0c[0x134 - 0x0c];
};

// HYPOTHESIS: 0x134 from one use only: nStoredProcedureArguments::tPushMatchedMission streams a
// tStreamable member at +0x18 and has its next member at +0x14c (0x00551138).
typedef char tMatchedMission_size_is_0x134[ sizeof( tMatchedMission ) == 0x134 ? 1 : -1 ];

#endif	// tMatchedMission_h
