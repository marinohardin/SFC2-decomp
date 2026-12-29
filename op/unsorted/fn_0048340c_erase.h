//	unsorted/fn_0048340c_erase.h
//
//	The range erase of a vector of tPlayingTeamInfo (0x0048340c), shared by the units that call it.
//
#if !defined( fn_0048340c_erase_h )
#define fn_0048340c_erase_h

#include <vector>

#include "unsorted/tPlayingTeamInfo.h"

// MATCH-ONLY: the library's copy, reaching the element's implicit assignment
// (0x0045cf8a) by a name of its own: named as the class's, VC6 would emit a second copy here.
struct fn_0045cf8a_owner { fn_0045cf8a_owner& fn_0045cf8a( const tPlayingTeamInfo& other ); };

inline tPlayingTeamInfo* fn_0045cf8a_copy( tPlayingTeamInfo* _F, tPlayingTeamInfo* _L, tPlayingTeamInfo* _X )
{
	for( ; _F != _L; ++_X, ++_F )
		( (fn_0045cf8a_owner*)_X )->fn_0045cf8a( *_F );
	return _X;
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so that every unit that emits it emits the claimed copy.
// FUNCTION: STARFLEETOP 0x0048340c
template<>
std::vector< tPlayingTeamInfo >::iterator std::vector< tPlayingTeamInfo >::erase( iterator first, iterator last )
{
	tPlayingTeamInfo *s = fn_0045cf8a_copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

#endif
