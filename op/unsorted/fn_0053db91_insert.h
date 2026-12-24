//	fn_0053db91_insert.h: std::vector<tTeamInfo>::insert.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0053db91_insert_h
#define fn_0053db91_insert_h 1

#include <vector>
#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: 0x0053de56 is tTeamInfo's copy assignment; its own body is not claimed.
class fn_0053de56_owner
{
public:
	fn_0053de56_owner& fn_0053de56( const fn_0053de56_owner& other );
};

namespace std { template<> void _Construct( tTeamInfo* _P, const tTeamInfo& _V ); }

inline void fn_00571e33_construct( tTeamInfo* p, const tTeamInfo& v )
{
	std::_Construct( p, v );
}

inline void fn_00571e33_assign( tTeamInfo* p, const tTeamInfo& v )
{
	( (fn_0053de56_owner*)p )->fn_0053de56( *(const fn_0053de56_owner*)&v );
}

#include "unsorted/fn_00571e33_insert.h"

// FUNCTION: STARFLEETOP 0x0053db91
template<> inline void std::vector< tTeamInfo >::insert( iterator _P, size_type _M, const tTeamInfo& _X )
{
	FN_00571E33_INSERT_BODY( tTeamInfo, _First, _Last, _End, size(), _P, _M, _X )
}

#endif // fn_0053db91_insert_h
