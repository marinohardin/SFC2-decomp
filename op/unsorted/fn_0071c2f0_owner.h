#if !defined( fn_0071c2f0_owner_h )
#define fn_0071c2f0_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c2f0_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c2f0_owner
{
public:
	~fn_0071c2f0_owner();

	tOptex fOptex;
	int f14;
	fn_0071c2f0_node* f18;
};

#endif
