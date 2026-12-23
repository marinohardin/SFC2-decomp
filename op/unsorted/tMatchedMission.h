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

	// The members after tStreamable's, in the sizes StreamOut (0x0053c8b4) shows. Their classes are
	// held as bytes: the streamables' names are not recovered, and <string> and <vector> stay out of
	// this header.
	int8u field_0c[0x10];		// a streamable
	int8u field_1c[0x10];		// std::string
	int32u field_2c;
	int8u field_30[0x30];		// a streamable
	int8u field_60[0x14];		// a streamable
	int8u field_74[0x10];		// std::string
	int8u field_84[0x18];		// a streamable
	int8u field_9c[0x10];		// std::vector
	int32u field_ac;
	int32u field_b0;
	int8u field_b4[0x20];		// a streamable
	int8u field_d4[0x20];		// a streamable
	int32u field_f4;
	int32u field_f8;
	int8u field_fc[0x10];		// std::string
	int8u field_10c[0x10];		// std::string
	int8u field_11c[0x10];		// std::string
	int32u field_12c;
	int32u field_130;
};

// HYPOTHESIS: 0x134 from one use only: nStoredProcedureArguments::tPushMatchedMission streams a
// tStreamable member at +0x18 and has its next member at +0x14c (0x00551138).
typedef char tMatchedMission_size_is_0x134[ sizeof( tMatchedMission ) == 0x134 ? 1 : -1 ];

#endif	// tMatchedMission_h
