//	fn_004d16cf_owner.h: the owner of 0x004d16cf.

#ifndef fn_004d16cf_owner_h
#define fn_004d16cf_owner_h 1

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

#endif	// fn_004d16cf_owner_h
