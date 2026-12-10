//	tMissionProfile.h
//
//	A mission profile and the mission entries it holds; the exe's RTTI names both classes.
//	HYPOTHESIS: both stream through the data store (their vfunction2 and vfunction3 sit where
//	tStreamable's StreamOut and StreamIn do); the members are not recovered yet.
//
#if !defined( tMissionProfile_h )
#define tMissionProfile_h

#pragma once

#include <string>

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: what 0x0053d60f is handed; its real type is not known. It reads the long at +0
// and the string at +0x14.
struct fn_0053d60f_arg
{
	long field_00;
	char field_04[0x10];
	std::string field_14;
};

class tMissionProfile : public nDataStore::tStreamable
{
public:
	class tMissionInfo : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: a member of this class by its address alone, between the constructor at
		// 0x0053d5ab and the StreamOut at 0x0053d638.
		void fn_0053d60f( const fn_0053d60f_arg& source );

		const fn_0053d60f_arg* field_0c;
		char field_10[0x10];
		std::string field_20;
		long field_30;
	};

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
};

#endif
