//	fn_007074e0_iterator.h: how the library compares two iterators over the database's locks.
// Evidence:  library (STL); the sort at 0x007074e0 and its partition step (0x00707c60) expand it

#ifndef fn_007074e0_iterator_h
#define fn_007074e0_iterator_h 1

#include "Common/Database/Database.h"

// HYPOTHESIS: the library compares the iterators' indices as signed numbers: the sort (0x007074e0)
// tests them with jge, where unsorted/std_deque.h's unsigned comparison gives jae.
// MATCH-ONLY: a specialization, since that header is shared widely; for the two units that use the operator.
template<> inline bool std::deque<nDatabase::tDatabase::tLockInfo>::iterator::operator<( const std::deque<nDatabase::tDatabase::tLockInfo>::iterator& _X ) const
{
	return ( (ptrdiff_t)_Idx < (ptrdiff_t)_X._Idx );
}

#endif	// fn_007074e0_iterator_h
