//	fn_00555541_owner.h: the object whose container of tIDs 0x00555541 and 0x00555575 set.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_00555541_owner_h
#define fn_00555541_owner_h 1

#include <vector>
#include "unsorted/fn_0042b0fd_owner.h"

// HYPOTHESIS: the owner is unknown; it holds a container of tIDs at +0x18.
class fn_00555541_owner
{
public:
	void fn_00555541( std::vector< nDatabase::tID > param_1 );
	void fn_00555575( const nDatabase::tID *first, const nDatabase::tID *last );

	char				pad00[0x18];
	fn_0042b0fd_owner	m_18;
};

#endif // fn_00555541_owner_h
