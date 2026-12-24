//	unsorted/fn_005a5fb0_owner.h
//
//	The owner of 0x005a5fb0 and the object it builds. The function is in
//	unsorted/fn_005A5FB0.cpp; unsorted/tNewsRelayS.cpp binds a callback to it.

#if !defined( fn_005a5fb0_owner_h )
#define fn_005a5fb0_owner_h

#include "Common/Thread/Optex.h"

class fn_005a5fb0_owner;

// HYPOTHESIS: the 0x48-byte object built by fn_005a5fb0 is unnamed; its constructor takes the owner.
class fn_005a5fb0_object
{
public:
	fn_005a5fb0_object( fn_005a5fb0_owner *owner );

	char	m_pad[0x48];
};

// HYPOTHESIS: the owner is unknown; it holds an optex at +0xb8 and passes itself on.
class fn_005a5fb0_owner
{
public:
	void fn_005a5fb0( fn_005a5fb0_object **out );

	char	pad00[0xb8];
	tOptex	m_b8;
};

#endif
