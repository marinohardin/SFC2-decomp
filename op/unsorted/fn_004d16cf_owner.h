//	fn_004d16cf_owner.h: the object 0x004d16cf locks a member of, shared with the unit that calls it.
// Evidence:  calls (original name and file unknown)

#if !defined( fn_004d16cf_owner_h )
#define fn_004d16cf_owner_h

#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"

// HYPOTHESIS: the owner is unknown; a second single-access wrapper at +0x85bc, whose element type is
// not recovered (its Lock is 0x0042c709).
class fn_004d16cf_owner
{
public:
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_004d16cf();

	char	pad00[0x85bc];
	tSingleAccessWrapper< std::vector< int > >	m_85bc;
};

#endif
