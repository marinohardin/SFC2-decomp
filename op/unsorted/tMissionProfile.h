//	tMissionProfile.h
//
//	A mission profile and the mission entries it holds; the exe's RTTI names both classes.
//	HYPOTHESIS: both stream through the data store (their vfunction2 and vfunction3 sit where
//	tStreamable's StreamOut and StreamIn do); the member types come from the constructor alone.
//
#if !defined( tMissionProfile_h )
#define tMissionProfile_h

#pragma once

#include <string>
#include <vector>

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DateAndTime.h"

// HYPOTHESIS: what 0x0053d60f is handed; its real type is not known. It reads the value at +0
// (copied with a plain move into tMissionInfo's float at +0x30) and the string at +0x14.
struct fn_0053d60f_arg
{
	float field_00;
	char field_04[0x10];
	std::string field_14;
};

// HYPOTHESIS: the element of tMissionInfo's vector. Its destructor (0x0053d8ea) follows the
// vector's stream operators; the 0x9c size is the step of the vector's destructor (0x0053d6c6).
class tTeamInfo : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	char field_0c[0x90];
};

class tMissionProfile : public nDataStore::tStreamable
{
public:
	class tMissionInfo : public nDataStore::tStreamable
	{
	public:
		tMissionInfo();

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: a member of this class by its address alone, between the constructor at
		// 0x0053d5ab and the StreamOut at 0x0053d638.
		void fn_0053d60f( const fn_0053d60f_arg& source );

		const fn_0053d60f_arg* field_0c;
		std::vector< tTeamInfo > field_10;
		std::string field_20;
		// A float: StreamOut (0x0053d638) pushes it with fld and fstp, no conversion.
		float field_30;
	};

	tMissionProfile();

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	tMissionInfo field_0c;
	tDateAndTime field_40;
	int32u field_50;
	// HYPOTHESIS: the element type; only the vector's shape shows here.
	std::vector< nDatabase::tID > field_54;
	int32u field_64;
	int32u field_68;
	int32u field_6c;
	int32u field_70;
};

#endif
