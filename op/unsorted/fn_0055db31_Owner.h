//	unsorted/fn_0055db31_Owner.h
//
//	The function of this class is in unsorted/fn_0055DAC5.cpp.

#if !defined( fn_0055db31_Owner_h )
#define fn_0055db31_Owner_h

#include "unsorted/nChat__tServerInfo.h"

// HYPOTHESIS: the owner is tRequestChatServerInfo::tRequestChatServerInfoResponse (its
// nChat::tServerInfo at +0x10) and the argument a const nChat::tServerInfo&; the recorded
// symbol keeps this name and signature until the rename lands.
class fn_0055db31_Owner
{
public:
	void fn_0055db31( int param_1 );

protected:
	char f00[0x10];
	nChat::tServerInfo f10;
};

#endif
