//	tCurrentTime.h: tCurrentTime, the meta campaign's clock position.

#if !defined( tCurrentTime_h )
#define tCurrentTime_h

#pragma once

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the eight constructor arguments are the turn, the turns per year, the
// milliseconds per turn, the base year and four starting dates read from the settings
// "Time/Clock/..." (0x0056c414); the argument names are not known.
class tCurrentTime : public nDataStore::tStreamable
{
public:
	// 0x005c7d70 (RTTI names it a constructor); 0x0054f0b9 builds its member at +0x10 with it.
	tCurrentTime();
	tCurrentTime( long turn, long turnsPerYear, long milliSecondsPerTurn, long baseYear, long startingDate0, long startingDate1, long startingDate2, long startingDate3 );
	// HYPOTHESIS: 0x0042739e is the compiler's memberwise copy, out of line: five scalars
	// copied one by one, then the 16 bytes at +0x20 copied as a block.
	// MATCH-ONLY: throw() only for the unit of 0x0058ea51, which otherwise gets an unwind frame.
#if defined( FN_0058EA51_NOTHROW_COPY )
	tCurrentTime( const tCurrentTime& source ) throw();
#else
	tCurrentTime( const tCurrentTime& source );
#endif

	// HYPOTHESIS: 0x0056c414 calls the assignment out of line (0x0045be62).
	tCurrentTime& operator=( const tCurrentTime& other );

	void StreamOut( nDataStore::tOutput& output ) const;
	void StreamIn( nDataStore::tInput& input );

	// 0x005c7eac, tested by 0x0056c414 before the clock is reset, is claimed as a free function
	// in unsorted/fn_005C7EAC.cpp.

	// HYPOTHESIS: an accessor 0x0056d2cd passes to tAuctionItem::fn_00545560; name not known.
	long fn_0055f269();

	// HYPOTHESIS: 0x005c7eb6 returns a date text; it takes the object in ecx and the text's address
	// on the stack, so it is a member. Its name is not known.
	std::string fn_005c7eb6();

	// HYPOTHESIS: the assignment 0x0045be62 copies 0x30 bytes: five longs from +0xc and four
	// more from +0x20 in a loop, likely the four starting dates. The members' names are not known.
	long fField0c;
	long fField10;
	long fField14;
	long fField18;
	long fField1c;
	// MATCH-ONLY: the four longs are wrapped so that the written-out copy constructor 0x0042739e
	// copies them as one block, as the implicit one does.
	struct
	{
		long	fWord[4];
	}		fField20;
};

#endif
