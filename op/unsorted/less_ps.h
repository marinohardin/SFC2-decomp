//	less_ps.h: the comparator of the map at 0x00c69280 and that map's _Lbound.
//	Moved from unsorted/tCastMgr.cpp so unsorted/fn_0067BD90.cpp can define the _Lbound.

#ifndef less_ps_h
#define less_ps_h 1

#include <functional>
#include <map>
#include "Tiger/tstring.h"

// HYPOTHESIS: the SDK's Tiger/tstring.h declares this comparator next to less_ss; op/Tiger is
// outside this lane, so it is declared here until it moves there.
class less_ps : public std::binary_function<const tString*, const tString*, bool>
{	public:
	bool operator () (const tString* x, const tString* y)
		const 	{	return ( (*x).mStrCmp( (*y) ) < 0); }
};

typedef std::map< const tString*, int, less_ps > fn_00675ec0_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_00675ec0_map::_Imp::_Nodeptr fn_00675ec0_map::_Imp::_Lbound( const tString* const& _Kv ) const;

#endif	// less_ps_h
