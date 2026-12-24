#ifndef FN_004645C6_OWNER_H
#define FN_004645C6_OWNER_H

#include "unsorted/fn_00464ae0_record.h"

// HYPOTHESIS: the library's vector of fn_00464ae0_record; 0x004645c6 is its push_back, whose int
// argument is the record's address.
class fn_004645c6_owner
{
public:
	int fn_004645c6(int a1);
	// MATCH-ONLY: names the library's insert (0x004645d7) for the call in 0x004645c6. The insert
	// returns nothing; the cast gives it the int that 0x004645c6 passes on. The position is a
	// reference so that m_8 is pushed from memory, as a direct call pushes it.
	int fn_004645d7(const int& position, int count, int value)
	{
		typedef std::vector< fn_00464ae0_record > tRecords;
		typedef void (tRecords::*tInsert)( tRecords::iterator, tRecords::size_type, const fn_00464ae0_record& );
		typedef int (fn_004645c6_owner::*tCall)( int, int, int );
		return (this->*(tCall)(tInsert)&tRecords::insert)( position, count, value );
	}

	char	pad00[0x8];
	int	m_8;
};

#endif
