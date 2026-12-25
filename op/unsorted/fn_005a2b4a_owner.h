//	unsorted/fn_005a2b4a_owner.h
//
//	The function of this class is in unsorted/fn_005A2B23.cpp.

#if !defined( fn_005a2b4a_owner_h )
#define fn_005a2b4a_owner_h

#include <string>

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_005a2b4a_owner
{
public:
	int *fn_005a2b4a();
	// HYPOTHESIS: 0x0059ff99 calls it on the score relay; it returns a 16-byte object by value,
	// taken to be the text that belongs to the number.
	std::string fn_005a2b6d( int param_1 );

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0xc];
	int	m_d8;
};

#endif
