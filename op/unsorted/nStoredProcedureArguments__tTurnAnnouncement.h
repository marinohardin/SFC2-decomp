//	nStoredProcedureArguments__tTurnAnnouncement.h
//
//	Name from the exe's RTTI: the turn announcement (constructor 0x0054f40b, vftable 0x007b12b4).
//
#if !defined( nStoredProcedureArguments__tTurnAnnouncement_h )
#define nStoredProcedureArguments__tTurnAnnouncement_h

#pragma once

#include "Common/DataStore/Streamable.h"
#include "unsorted/tCurrentTime.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: the member at +0x0c is a tCurrentTime: 0x005a710e takes its address
	// (0x0055e60f) and calls 0x0055f269 on it; the constructor builds it there (0x005c7d70).
	class tTurnAnnouncement : public nDataStore::tStreamable
	{
	public:
		tTurnAnnouncement();
		// HYPOTHESIS: 0x0054f495 (ret 8): the time and the flag; parameter names not recovered.
		tTurnAnnouncement( const tCurrentTime& time, bool flag );

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		tCurrentTime field_0c;
		// HYPOTHESIS: a flag; the stream functions (0x0054f3ba to 0x0054f495) read and write a
		// byte at +0x3c.
		bool field_3c;
	};

};

// 0x40: the economy server's tTurnBreak (0xdc bytes, allocated by 0x005a7eb9) holds one at +0x9c
// as its last member.
typedef char nStoredProcedureArguments_tTurnAnnouncement_size_is_0x40[ sizeof( nStoredProcedureArguments::tTurnAnnouncement ) == 0x40 ? 1 : -1 ];

#endif
