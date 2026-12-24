#if !defined( fn_0058eab0_owner_h )
#define fn_0058eab0_owner_h

#include "Common/Thread/Optex.h"
#include "unsorted/fn_0058b4b8_owner.h"

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_0058eab0_owner
{
public:
	int fn_0058eab0();
	void fn_0058ea89( int value );
	void fn_0058e9e7( const tCurrentTime& time );
	tCurrentTime fn_0058ea51();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[4];
	fn_0058b4b8_owner *	m_d0;
	char	padd4[0x14];
	tCurrentTime	m_e8;
	int	m_118;
};

#endif
