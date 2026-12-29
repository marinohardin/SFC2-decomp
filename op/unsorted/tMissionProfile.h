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
#include "unsorted/tStrength.h"
#include "unsorted/tCharacterScore.h"
#include "unsorted/tTeamSlot.h"

// HYPOTHESIS: what 0x0053d60f is handed; its real type is not known. It reads the value at +0
// (copied with a plain move into tMissionInfo's float at +0x30) and the string at +0x14.
// tMissionMatcherCtlrS keeps a vector of them, whose step gives the size (0x130).
struct fn_0053d60f_arg
{
	// HYPOTHESIS: the copy constructor (0x00529d55), as the vector's insertion (0x0058388e) calls
	// it with another element.
	fn_0053d60f_arg( const fn_0053d60f_arg& source );
	// body at 0x00529e92.
	~fn_0053d60f_arg();
	// body at 0x00529e49.
	fn_0053d60f_arg& operator=( const fn_0053d60f_arg& source );

	float field_00;
	std::string field_04;
	std::string field_14;
	std::string field_24;
	std::string field_34;
	// HYPOTHESIS: not laid out yet: a tMetaLocationSpec at +0x4c, two sets and two vectors, an
	// array of pointers at +0xd8 and its count at +0x128.
	char field_44[0x7c - 0x44];
	// HYPOTHESIS: a count: 0x00581813 compares it with a number of missions played.
	int field_7c;
	char field_80[0x130 - 0x80];
};

typedef char fn_0053d60f_arg_size_is_0x130[ sizeof( fn_0053d60f_arg ) == 0x130 ? 1 : -1 ];

// The element of tMissionInfo's vector (RTTI .?AVtTeamInfo@@, vtable 0x007b0a24: the scalar
// deleting destructor 0x0053dfc1, StreamOut 0x00540cc1, StreamIn 0x00540d38). The 0x9c size is
// the step of the vector's destructor (0x0053d6c6). The members are placed by the copy
// constructor 0x0053dec1, which copies each in order (the four words, then tStrength's copy
// 0x00529b9e, the vector's 0x0053e2ce, the string's assign and tTeamSlot's copy 0x0053dfdd), and
// by the destructor 0x0053d8ea, which destroys +0x60 (tTeamSlot, 0x0053d944), +0x50 (the
// string's _Tidy), +0x40 (0x0045275f) and +0x1c (tStrength, 0x00535701), then the base.
#ifdef TTEAMINFO_NOVTABLE	// MATCH-ONLY: for the unit that defines the destructor, which stores no vftable pointer
class __declspec( novtable ) tTeamInfo;
#endif
class tTeamInfo : public nDataStore::tStreamable
{
public:
	tTeamInfo();
	tTeamInfo( const tTeamInfo& source );
	// HYPOTHESIS: the original declares no destructor: the compiler's (0x0053d8ea) stores no vftable pointer.
	// MATCH-ONLY: declared, so that every unit calls the one body in unsorted/tTeamInfo_destructor.h.
	~tTeamInfo();

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	// StreamIn sets it from tInput's byte (0x0042a309) compared with 0; StreamOut writes a byte
	// first.
	bool field_0c;
	// HYPOTHESIS: the three words' types. StreamOut writes each through 0x00535919 and StreamIn
	// reads each through 0x00535998, the 4-byte operators. The constructor (0x00540bff) zeroes
	// +0x10 with fldz/fstp, so that one is a float.
	float field_10;
	int32u field_14;
	int32u field_18;
	tStrength field_1c;
	// The copy 0x0053e2ce constructs its 0x20-byte elements through 0x0053e53d, tCharacterScore's
	// copy constructor; StreamOut (0x00540da2) counts them by a shift of 5.
	std::vector< tCharacterScore > field_40;
	std::string field_50;
	tTeamSlot field_60;
};

typedef char tTeamInfo_size_is_0x9c[ sizeof( tTeamInfo ) == 0x9c ? 1 : -1 ];

class tMissionProfile : public nDataStore::tStreamable
{
public:
	class tMissionInfo : public nDataStore::tStreamable
	{
	public:
		tMissionInfo();
		tMissionInfo( const fn_0053d60f_arg& source );
		tMissionInfo( const tMissionInfo& source );
		tMissionInfo& operator=( const tMissionInfo& source );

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
	// 0x0054014a copies the base, then each member in order.
	tMissionProfile( const tMissionProfile& source );
	// HYPOTHESIS: the compiler's implicit one in the original (0x005400e7); declared so that it can
	// carry its address.
	tMissionProfile& operator=( const tMissionProfile& source );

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

#include "Common/DataStore/DataStoreInput.h"

namespace nDataStore
{
// Defined in unsorted/fn_0053D691.cpp (0x0053d754, 0x0053d847).
template<> tInput& operator>>( tInput& input, std::vector< tMissionProfile::tMissionInfo >& value );
template<> tInput& operator>>( tInput& input, std::vector< tTeamInfo >& value );
}

#endif
