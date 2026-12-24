//	fn_005bbcab_owner.h: the object whose optex 0x005bbcab and three more functions take.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_005bbcab_owner_h
#define fn_005bbcab_owner_h 1

#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/tAICharacterParameters.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005bbcab_owner
{
public:
	// HYPOTHESIS: 0x005bb7d9 is taken to be this class's: it locks the same optex at +0x18.
	int fn_005bb7d9( unsigned long mask );
	// HYPOTHESIS: taken to be this class's: same optex at +0x18, same member at +0x7e0.
	void fn_005bbc61( int value );
	// HYPOTHESIS: taken to be this class's: same optex at +0x18.
	void fn_005bb802( const std::vector<tAICharacterParameters>& parameters, bool replace );
	int *fn_005bbcab();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x5e8];
	std::vector<tAICharacterParameters>	m_614;
	char	pad624[0x1bc];
	int	m_7e0;
};

#endif // fn_005bbcab_owner_h
